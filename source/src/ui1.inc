// ui1.inc (12-11) - the editor's Character page and its loading curtain (the game side of shopui.inc's ui1 parts).
// Included by creator.inc after wear_ui.inc, before cc_build. Game thread only.
//
// The Character page: who is in the editor, one click (or Enter) on a card switches - Lucia, Jason, any person of the
// world (the People list), the nearest person, and the saved characters of the one in the editor. It only calls what the
// who buttons and the Saved page already do (cc_who_ask, cc_slot_load, pe_put_saved): nothing new is asked of the game.
//
// The loading curtain: while a character comes into the editor its copy is made, dressed and its look put on. The
// panel covers the picture with these steps until the copy is calm. Every step is read from the copy's own state
// (g_doll, the wardrobe's put-on, the look machines) - never a timer. A 20 s cap lifts it anyway (logged), so a copy
// that never settles cannot hide the picture for good.

// ---- loading: the step the copy is at
// 0 nothing is loading; 1 the copy is being made; 2 it is being dressed; 3 its look is going on; 4 ready
int su_load_step()
{
    const CcDoll& d = g_doll;
    if (d.st == CcDoll::Off || d.st == CcDoll::Gone)
        return d.want && g_cc.open ? 1 : 0;
    if (d.st == CcDoll::Ask || d.st == CcDoll::Wait || d.st == CcDoll::Setup)
        return 1;
    // On: the copy stands there. Dressed: its own pieces mirrored, the wardrobe's put-on through (the gen it last put on
    // is the one picked now)
    if (d.mir == 1 || d.mir == 2)
        return 2;
    if (!d.ptr)
        return 2;
    if (wd_copy_asking() || g_wd_copy_gen != g_wd_gen)
        return 2;
    // its look: a copy kept unseen until it wears the look, the look machines at work on it, a person's look going on
    if (d.veiled || g_ol_kick || ol_busy())
        return 3;
    if (g_pe.on && (g_pe.look_apply != 0 || !g_pe.base_ok))
        return 3;
    if (!g_pe.on && d.who == PERSCHAR_JASON && !d.model && g_ol.who == d.who && g_ol.st == OlState::On && g_ol.settled.size() == 1 && g_ol.settled[0].h == 1u)
        return 3;  // his look machine put the look on and has not yet seen what he shows after it
    return 4;
}
struct SuLoad {
    bool on = false;
    int step = 0, slot = 0;
    double t0 = 0, ready_at = 0;
    std::string who, how;
} g_sul;
// fills the view's loading fields (cc_publish); the steps only go forward while one character loads
void su_load_fill(CcView& v)
{
    SuLoad& L = g_sul;
    const int st = su_load_step();
    if (!g_cc.open || st == 0) {
        if (L.on)
            logf("ui1: loading %s ended at step %d after %.1f s (%s)", L.who.c_str(), L.step, g_now - L.t0, g_cc.open ? "the copy is gone" : "the editor closed");
        L = SuLoad{};
        return;
    }
    if (!L.on) {
        if (st != 1)
            return;  // only a copy seen from its start: an editor opened on a calm copy shows no curtain
        L.on = true, L.step = 1, L.t0 = g_now, L.ready_at = 0;
        const CcDoll& d = g_doll;
        const uint32_t who = d.want_who ? d.want_who : d.who;
        if (d.model || g_pe.on) {
            L.slot = 3;
            L.who = g_npc.label.empty() ? std::string("这个人物") : g_npc.label;
            L.how = "世界中的某个人物 - 你的修改会保留在他们身上";
        } else if (who == PERSCHAR_JASON) {
            L.slot = 2, L.who = "杰森";
            L.how = "剧情角色，穿着游戏中他原本的衣服";
        } else {
            L.slot = 1, L.who = "露西亚";
            L.how = "剧情角色，穿着游戏中她原本的衣服";
        }
        logf("ui1: loading %s into the editor", L.who.c_str());
    }
    if (st > L.step)
        logf("ui1: loading %s - step %d at %.2f s", L.who.c_str(), st, g_now - L.t0);
    L.step = std::max(L.step, st);
    if (st >= 4) {
        if (!L.ready_at)
            L.ready_at = g_now;
        if (g_now - L.ready_at >= 0.35) {  // calm for a moment: the curtain lifts
            logf("ui1: %s is ready in the editor after %.1f s", L.who.c_str(), g_now - L.t0);
            L = SuLoad{};
            return;
        }
    } else
        L.ready_at = 0;
    if (g_now - L.t0 > 20.0) {
        logf("ui1: loading %s still at step %d (now %d) after 20 s - the curtain lifts anyway", L.who.c_str(), L.step, st);
        L = SuLoad{};
        return;
    }
    v.load = L.step;
    v.load_slot = L.slot;
    v.load_ms = static_cast<int>((g_now - L.t0) * 1000.0);
    v.load_who = L.who;
    v.load_how = L.how;
}

// ---- the Character page
// the one in the editor: 1 Lucia, 2 Jason, 3 a person of the world (or the list of them), 0 not known
int su_who_editing()
{
    if (g_pe.on || g_npc_browse)
        return 3;
    return g_cc_who == PERSCHAR_JASON ? 2 : 1;
}
void su_who_card(CcView& v, int pic, const std::string& name, const std::string& sub, int act, int arg, bool on, bool rest = false)
{
    cc_row(v, 8, name, act, arg, sub, on);
    v.rows.back().pic = pic;
    v.rows.back().rest = rest;
    if (g_sul.on && act == A_WHO_CARD && g_sul.slot == (arg == 4 ? 3 : arg))
        v.rows.back().frac = 1.f;  // its card shows that it is loading
}
void su_who_build(CcView& v)
{
    v.keys = "输入即搜索   上/下 选择   回车：切换   PgUp/PgDn 翻页   Esc 或 F5 关闭";
    const std::string q = wd_lower(g_cc.search);
    auto hit = [&](const std::string& t) { return q.empty() || wd_lower(t).find(q) != std::string::npos; };
    cc_row(v, 3, g_cc.search, A_SEARCH, 0, "搜索人物 - 直接输入即可");
    const int ed = su_who_editing();
    const int look = cc_look_now();
    const std::string own = look == -1 ? "自己的外观" : look >= 0 ? "外观来自 " + g_people[static_cast<size_t>(look)].second : "某人的外观";
    const bool can = cc_who_state() != 0;
    size_t shown = 0;
    if (hit("露西亚") || hit("杰森")) {
        cc_row(v, 2, "剧情角色");
        if (hit("露西亚"))
            su_who_card(v, 0, "露西亚", ed == 1 ? "正在编辑器中 - " + own : "剧情角色", A_WHO_CARD, 1, ed == 1, ed != 1 && !can), ++shown;
        if (hit("杰森"))
            su_who_card(v, 1, "杰森", ed == 2 ? "正在编辑器中 - " + own : "剧情角色", A_WHO_CARD, 2, ed == 2, ed != 2 && !can), ++shown;
    }
    const std::string anyone = "任意人物";
    if (g_pe.on || hit(anyone) || hit("人物") || hit("最近")) {
        cc_row(v, 2, "世界中的人物");
        if (g_pe.on)
            su_who_card(v, 4, g_pe.label, "正在编辑器中 - 世界中的人物" + std::string(g_pe.dirty ? "，尚未保存" : g_pe.saved ? "，已保存" : ""),
                        A_WHO_CARD, 3, true), ++shown;
        if (hit(anyone) || hit("人物")) {
            if (g_people.empty())
                people_load();
            su_who_card(v, 2, anyone, g_pe.on ? "从列表中选择其他人物" : "从 " + std::to_string(g_people.size()) + " 个世界人物中选择", A_WHO_CARD, 3,
                        !g_pe.on && g_npc_browse), ++shown;
        }
        if (hit("最近的人物") || hit("最近"))
            su_who_card(v, 5, "最近的人物", "站到他们 4 米以内", A_WHO_CARD, 4, false), ++shown;
    }
    // saved characters of the one in the editor (a person: the saved characters that can go on them)
    char b[96];
    if (g_pe.on) {
        if (g_now - g_pe_slots_at > 3.0)
            pe_slots_scan();
        size_t n = 0;
        for (const PeSlot& ps : g_pe_slots)
            n += hit(ps.label) ? 1 : 0;
        if (n) {
            snprintf(b, sizeof b, "已保存角色  %zu", n);
            cc_row(v, 2, b);
            for (size_t i = 0; i < g_pe_slots.size(); ++i) {
                const PeSlot& ps = g_pe_slots[i];
                if (!hit(ps.label))
                    continue;
                snprintf(b, sizeof b, "已应用到 %s - %d 项改动", g_pe.label.c_str(), ps.changes);
                su_who_card(v, 3, ps.label, b, A_PE_SLOT, static_cast<int>(i), false), ++shown;
            }
        }
    } else if (!g_npc_browse) {
        if (g_now - g_cc_slots_at > 3.0)
            cc_slots_scan();
        const std::string who = ed == 2 ? "杰森" : "露西亚";
        size_t n = 0;
        for (const CcSlot& s : g_cc_slots)
            n += hit("角色 " + std::to_string(s.n) + " " + s.label) ? 1 : 0;
        if (n) {
            snprintf(b, sizeof b, "已保存角色  %zu", n);
            cc_row(v, 2, b);
            for (const CcSlot& s : g_cc_slots) {
                if (!hit("角色 " + std::to_string(s.n) + " " + s.label))
                    continue;
                if (s.changes && s.picks)
                    snprintf(b, sizeof b, "%s - %s，%d 项滑条改动，%d 件物品改动", who.c_str(), s.label.c_str(), s.changes, s.picks);
                else
                    snprintf(b, sizeof b, "%s - %s", who.c_str(), s.label.c_str());
                su_who_card(v, 3, "角色 " + std::to_string(s.n), b, A_SLOT, s.n, false), ++shown;
            }
        }
    }
    if (!shown)
        cc_row(v, 4, "没有匹配 '" + g_cc.search + "' 的人物。请清空搜索框，或打开「任意人物」搜索全部人物。");
    else
        cc_row(v, 4, "单击或按回车即可切换。你在编辑器中改动过的人物会保留这些改动。");
}
// a card of the Character page pressed
void su_who_pick(int a)
{
    const int ed = su_who_editing();
    if ((a == 1 || a == 2) && ed == a) {
        g_cc_note = std::string(a == 1 ? "露西亚" : "杰森") + " 正在编辑器中。";
        return;
    }
    if (a == 3 && g_pe.on) {  // the person in the editor: their page; "Any person": the list
        cc_who_ask(3);
        return;
    }
    logf("ui1: Character page - %s chosen", a == 1 ? "Lucia" : a == 2 ? "Jason" : a == 3 ? "any person" : "the nearest person");
    cc_who_ask(a);
}
// any colour's presets (the swatch row): one press sets the colour, strength and brightness, any colour on
void su_hc_recent_push(int t, int h, int s, int v);  // (below)
void su_hc_preset(int t, int chip)
{
    if (t < 0 || t >= HC_N || g_pe.on || chip < 0 || chip >= SU_HC_NPRESET)
        return;
    cc_mark(A_HC_PRESET * 4096 + t + 1);
    HcCol& x = g_cc_hair.t[t];
    const SuHcPreset& p = SU_HC_PRESETS[chip];
    x.on = true, x.h = p.h, x.s = p.s, x.v = p.v;
    cc_touch();
    su_hc_recent_push(t, p.h, p.s, p.v);
    g_cc_note = std::string(t ? "胡须与眉毛" : "头发") + ": " + p.name + "（撤销可还原）。";
    logf("creator: any colour - %s preset %s", t ? "beard and eyebrows" : "hair", p.name);
}
// which preset the colour is now (-1: none)
int su_hc_preset_now(const HcCol& c)
{
    for (int i = 0; i < SU_HC_NPRESET; ++i)
        if (c.h == SU_HC_PRESETS[i].h && c.s == SU_HC_PRESETS[i].s && c.v == SU_HC_PRESETS[i].v)
            return i;
    return -1;
}
// a wardrobe page's kinds strip: the pieces of each kind that the list offers (counted once per body and filter)
void su_kind_counts(CcView& v, const std::vector<int>& kinds, int sex)
{
    static std::map<int, int> cache;
    static int cache_key = -1;
    const int key = sex * 4 + (wd_kits_ready() ? 1 : 0) + (static_cast<int>(g_wd_extra.size()) << 3);
    if (key != cache_key)
        cache.clear(), cache_key = key;
    for (int k : kinds) {
        auto it = cache.find(k);
        if (it == cache.end()) {
            int n = 0;
            for (uint16_t i : wd_kind_list(k))
                n += wd_fits(wd::PIECES[i], sex) && wd_usable(wd::PIECES[i]) ? 1 : 0;
            if (static_cast<size_t>(k) < g_wd_extra_kind.size())
                for (uint32_t xi : g_wd_extra_kind[static_cast<size_t>(k)])
                    n += wd_fits_sex(g_wd_extra[xi].sex, sex) ? 1 : 0;
            it = cache.emplace(k, n).first;
        }
        v.kind_count.push_back(it->second);
    }
}

// ---- ui1 snap 2 (12-11, owner: "Really need item preview cards, hair color wheel if possible, and more polish too") ----

// The tattoos' body area of a catalog piece: from the appearance pages of its parts (Z-ROX: Face, Chest, Back,
// Stomach); nullptr when none of its parts is on those pages (then the place's number names it)
const char* su_tattoo_area(uint16_t i)
{
    if (i >= g_wd_kits.size())
        return nullptr;
    for (uint32_t x : g_wd_kits[i].items) {
        const int sp = appear_sub(x);
        if (sp >= 20 && sp <= 23)
            return zt::APPEAR_SUB_NAME[sp];
    }
    return nullptr;
}
// ui2: the tattoo places' own names. The game's place ids are joaat("tattoo" + part + side + position), lowercase, no
// separators (e.g. 399a9c28 = "tattoostomach", 256a3a62 = "tattooankleltout"); 83 of the 109 places the log lists were
// found offline by trying body words. A place not in the table keeps "<area> <number>" (and is logged once).
struct SuTatPlace {
    uint32_t h;
    const char* n;
};
const SuTatPlace SU_TAT_PLACES[] = {
    {0x012a53de, "右腿整面"},  // tattoolegsleevert
    {0x082cae2b, "右耳（下）"},  // tattoofaceearrtlwr
    {0x089b9d09, "右臂整面"},  // tattooarmsleevert
    {0x0c401bc2, "后腰"},  // tattoobacklwr
    {0x0d1f1b4d, "整个背部"},  // tattoobackfull
    {0x0d9b4bc4, "背部"},  // tattoobackctr
    {0x12926679, "颈前"},  // tattooneckctr
    {0x13090c0c, "上背"},  // tattoobackupr
    {0x1509eaff, "左手"},  // tattoohandlt
    {0x16af092e, "左胸"},  // tattoochestlt
    {0x17c09418, "右上臂后侧"},  // tattooarmuprrtbck
    {0x17cafac2, "右胯"},  // tattoohiprt
    {0x1f5890a9, "左胯"},  // tattoohiplt
    {0x256a3a62, "左外踝"},  // tattooankleltout
    {0x25c3fbe2, "后腰中央"},  // tattoobacklwrctr
    {0x28286d14, "胸口中央"},  // tattoochestctr
    {0x2b32474f, "背中"},  // tattoobackmid
    {0x2e3ff261, "左臂整面"},  // tattooarmsleevelt
    {0x2efc9cdc, "左上背"},  // tattoobackuprlt
    {0x302a6ad5, "右肋"},  // tattooribsrt
    {0x375cd11a, "左耳（下）"},  // tattoofaceearltlwr
    {0x399a9c28, "腹部"},  // tattoostomach
    {0x399fb475, "颈右"},  // tattooneckrt
    {0x3a344dd0, "左腕后侧"},  // tattoowristltbck
    {0x3e31b83c, "锁骨中央"},  // tattoocollarctr
    {0x40520ccd, "右膝后侧"},  // tattoolegkneertbck
    {0x413da039, "左小腿"},  // tattooleglwrlt
    {0x42266c96, "整个锁骨"},  // tattoocollarfull
    {0x44eb5200, "颈左"},  // tattoonecklt
    {0x4a151301, "右小臂后侧"},  // tattooarmlwrrtbck
    {0x4c328051, "右上臂外侧"},  // tattooarmuprrtout
    {0x509345d4, "右小腿"},  // tattooleglwrrt
    {0x50c96f0a, "右肘后侧"},  // tattooarmelbowrtbck
    {0x5939ffe0, "右小腿外侧"},  // tattooleglwrrtout
    {0x5cfb929b, "腹部中央"},  // tattoostomachctr
    {0x63e686b7, "左大腿前侧"},  // tattooleguprltfrt
    {0x6594d21d, "左小腿后侧"},  // tattooleglwrltbck
    {0x65cdc12b, "右腕后侧"},  // tattoowristrtbck
    {0x67c224c3, "左小腿前侧"},  // tattooleglwrltfrt
    {0x68a2bd50, "右胸"},  // tattoochestrt
    {0x69dabb8b, "整个胸部"},  // tattoochestfull
    {0x7054a1bb, "右上背"},  // tattoobackuprrt
    {0x70c99fc5, "左腕前侧"},  // tattoowristltfrt
    {0x75eb5122, "左腿整面"},  // tattoolegsleevelt
    {0x764d8a26, "左上臂后侧"},  // tattooarmuprltbck
    {0x7bb43cd5, "右侧太阳穴"},  // tattoofacetemplert
    {0x7fea21f5, "右小臂"},  // tattooarmlwrrt
    {0x8111acbd, "左手手指"},  // tattoohandfingerslt
    {0x822a4d8c, "左肩"},  // tattooarmshoulderlt
    {0x86cc072b, "右小臂外侧"},  // tattooarmlwrrtout
    {0x8cf610fc, "右耳（前）"},  // tattoofaceearrtfrt
    {0x9410e79c, "右大腿外侧"},  // tattooleguprrtout
    {0x97d58b97, "左腕"},  // tattoowristlt
    {0x980c20e1, "上背中央"},  // tattoobackuprctr
    {0x99ad9136, "左大腿外侧"},  // tattooleguprltout
    {0xa87a2e0f, "左肋"},  // tattooribslt
    {0xaa6996b4, "右大腿后侧"},  // tattooleguprrtbck
    {0xab86a011, "左小腿外侧"},  // tattooleglwrltout
    {0xad666f11, "左上臂前侧"},  // tattooarmuprltfrt
    {0xb0ea2a38, "右大腿前侧"},  // tattooleguprrtfrt
    {0xb249c93b, "右肩"},  // tattooarmshoulderrt
    {0xb28d1f1a, "右手"},  // tattoohandrt
    {0xb3024c9f, "右腕"},  // tattoowristrt
    {0xb9339a05, "左上臂外侧"},  // tattooarmuprltout
    {0xbba335b4, "左小臂外侧"},  // tattooarmlwrltout
    {0xbef4a1e0, "右小腿后侧"},  // tattooleglwrrtbck
    {0xc671acaf, "右外踝"},  // tattooanklertout
    {0xcdd20c03, "躯干前侧"},  // tattootorsofrt
    {0xd069da5a, "右手拇指"},  // tattoohandthumbrt
    {0xd24982fd, "颈后"},  // tattooneckbck
    {0xd37f7931, "躯干中央"},  // tattootorsoctr
    {0xd5b7625f, "左膝"},  // tattoolegkneelt
    {0xd5cf893b, "躯干右侧"},  // tattootorsort
    {0xd75a045f, "右手手指"},  // tattoohandfingersrt
    {0xd775abe6, "左肘后侧"},  // tattooarmelbowltbck
    {0xdbd8d6c2, "左踝后侧"},  // tattooankleltbck
    {0xe1251173, "左小臂后侧"},  // tattooarmlwrltbck
    {0xeb636bb7, "左大腿后侧"},  // tattooleguprltbck
    {0xec45046e, "左眉"},  // tattoofacebrowlt
    {0xf13cc158, "左脚"},  // tattoofeetlt
    {0xf4a6aca1, "右膝"},  // tattoolegkneert
    {0xfcc0c531, "左耳（后）"},  // tattoofaceearltbck
    {0xfd866d63, "左腕外侧"},  // tattoowristltout
};
const char* su_tattoo_place_name(uint32_t h)
{
    for (const SuTatPlace& p : SU_TAT_PLACES)
        if (p.h == h)
            return p.n;
    return nullptr;
}
// the name of a worn piece, as the lists call it
std::string su_worn_name(uint32_t h)
{
    if (const wd::Piece* p = wd_piece_of_item(h))
        return wd_label(*p);
    if (const WdExtra* x = wd_extra(h))
        return x->label;
    return "一件物品";
}
// A wardrobe list as picture cards. A card is one piece, its styles or colours ("Light Pink") a row of swatches in
// it: each style keeps a line of the list of its own (Up/Down and the pad go through them as before, the card shows
// the chosen one) - the card's first line is drawn as the card (pic 50), the others as its swatches (pic 51, no
// height). Tattoos are cards by design (Outline / Shaded / Colored are its styles) and, once the game's places are
// read, stand under the body place they take: one place holds one tattoo, and a card whose place holds another says
// "replaces <name>" (owner 12-11: "some tattoos override others, if we can't stack them we should group them").
void su_wd_cards(CcView& v, int k, const std::vector<uint16_t>& rows, const std::vector<uint32_t>& xrows, size_t xn, const std::vector<Item>* picked)
{
    const bool tat = k == 38;
    const bool placed = tat && g_wd_slots_done && wd_kits_ready() && static_cast<size_t>(k) < g_wd_kind_slots.size();
    // what is worn in each place of this kind (several-at-once kinds: one per place)
    std::unordered_map<uint32_t, std::string> worn_at;
    std::unordered_map<uint32_t, uint32_t> worn_h;
    if (wd_stack(k) && g_wd_slots_done) {
        auto note = [&](uint32_t h) {
            const std::string nm = su_worn_name(h);
            for (uint32_t sl : wd_places(h))
                worn_at.emplace(sl, nm), worn_h.emplace(sl, h);
        };
        if (picked)
            for (const Item& x : *picked)
                note(x.h);
        else
            for (const Item& x : g_wd_seen)
                if (wd_kind_of(x.h) == k)
                    note(x.h);
    }
    auto on_now = [&](uint32_t h) { return picked ? wd_item_in(*picked, h) : contains(g_wd_seen, h); };
    auto replaces = [&](uint32_t h, bool on) -> std::string {
        if (on || worn_at.empty())
            return {};
        for (uint32_t sl : wd_places(h)) {
            const auto it = worn_at.find(sl);
            if (it != worn_at.end() && worn_h[sl] != h)
                return "替换 " + it->second;
        }
        return {};
    };
    struct Ent {
        int arg;
        uint32_t key, place;
        std::string base, chip;
        bool on;
    };
    std::vector<Ent> es;
    es.reserve(rows.size());
    std::unordered_map<uint32_t, int> place_rank;
    for (uint16_t i : rows) {
        const wd::Piece& p = wd::PIECES[i];
        const char* nm = p.name < std::size(wd::STR) ? wd::STR[p.name] : "";
        const char* vr = p.var && p.var < std::size(wd::STR) ? wd::STR[p.var] : "";
        Ent e{static_cast<int>(i), p.h, 0, {}, {}, on_now(p.h)};
        if (tat && vr && *vr)  // a tattoo: the design is its name, Outline / Shaded / Colored its styles
            e.base = vr, e.chip = nm ? nm : "";
        else if (nm && *nm)
            e.base = nm, e.chip = vr ? vr : "";
        else
            e.base = wd_label(p);
        if (placed) {
            const auto pl = wd_places(p.h);
            e.place = pl.empty() ? 0 : pl.front();
            place_rank.emplace(e.place, static_cast<int>(place_rank.size()));
        }
        es.push_back(std::move(e));
    }
    if (tat)  // the styles of one design (and, placed, the designs of one place) side by side
        std::stable_sort(es.begin(), es.end(), [&](const Ent& a, const Ent& b) {
            if (placed && a.place != b.place) {
                // the places in the order their first piece comes in the list; a place nobody knows last
                const int ra = a.place ? place_rank[a.place] : 1 << 20, rb = b.place ? place_rank[b.place] : 1 << 20;
                return ra < rb;
            }
            return a.base < b.base;
        });
    // the places as headings: "CHEST - PLACE 3 - 12 DESIGNS - WEARING ROSE"
    uint32_t cur_place = ~0u;
    int place_no = 0;
    int col = std::clamp(g_su_col0, 0, SU_GRID_COLS - 1);  // ui1 snap 2b: the cards stand in a grid of SU_GRID_COLS; the first of a line carries the line's height (ui2: after the None / Default cards)
    for (size_t a = 0; a < es.size();) {
        size_t b = a;
        while (b + 1 < es.size() && es[b + 1].base == es[a].base && es[b + 1].place == es[a].place && b + 1 - a < 24)
            ++b;
        if (placed && es[a].place != cur_place) {
            cur_place = es[a].place;
            ++place_no;
            size_t designs = 0, pieces = 0;
            for (size_t q = a; q < es.size() && es[q].place == cur_place; ++q, ++pieces)
                designs += q == a || es[q].base != es[q - 1].base;
            // fewer words (owner 05:38 "much better ui"): "CHEST 2 · 12 · WEARING ROSE" - the area, which of its places, how many
            std::string head;
            const char* pname = cur_place ? su_tattoo_place_name(cur_place) : nullptr;  // ui2: the place's own name
            if (!cur_place)
                head = "其他部位";
            else if (pname)
                head = pname;
            else {
                const char* area = su_tattoo_area(static_cast<uint16_t>(es[a].arg));
                head = std::string(area ? area : "身体") + " " + std::to_string(place_no);
                static std::unordered_set<uint32_t> said;
                if (said.insert(cur_place).second)
                    logf("ui2: tattoo place %08x has no name in the table - shown as '%s'", cur_place, head.c_str());
            }
            head += "  \xC2\xB7  " + std::to_string(designs);
            const auto wit = cur_place ? worn_at.find(cur_place) : worn_at.end();
            if (wit != worn_at.end())
                head += "  \xC2\xB7  正在穿戴 " + wit->second;
            cc_row(v, 2, cc_upper(head));
            col = 0;  // a new place starts a new line of cards
        }
        for (size_t q = a; q <= b; ++q) {
            const Ent& e = es[q];
            cc_row(v, 6, e.base, A_WD_PIECE, e.arg, e.on ? "已穿戴" : "", e.on);
            CcRow& r = v.rows.back();
            r.pic = q == a ? (col == 0 ? 50 : 52) : 51;
            r.gx = q == a ? col : -1;
            r.key = e.key, r.wk = k;
            r.var = !e.chip.empty() ? e.chip : b > a ? "款式 " + std::to_string(q - a + 1) : std::string();
            r.sub = replaces(e.key, e.on);
        }
        col = (col + 1) % SU_GRID_COLS;
        a = b + 1;
    }
    col = 0;
    if (!xrows.empty())
        cc_row(v, 4, "游戏中人物身上的穿戴（" + std::to_string(xn) + " 项）：回车即可穿上。首次可能需要几秒钟才会显示。");
    for (uint32_t xi : xrows) {
        const WdExtra& x = g_wd_extra[xi];
        const bool on = on_now(x.h);
        cc_row(v, 6, x.label, A_WD_PIECE, WD_XARG + static_cast<int>(xi), on ? "已穿戴" : "", on);
        CcRow& r = v.rows.back();
        r.pic = col == 0 ? 50 : 52, r.gx = col, r.key = x.h, r.wk = k;
        r.sub = replaces(x.h, on);
        col = (col + 1) % SU_GRID_COLS;
    }
}

// The any-colour wheel (hc_rows): a hue ring, a strength / brightness square, the colour now and the last ones used.
// The panel sends a colour at most every 100 ms while the mouse drags and once more when it lets go (ev 29); the hair
// is painted through the same path as the sliders (haircol.inc: a new colour is written to the game's tables when it
// changes, nothing on a timer). Undo: one drag is one step.
std::vector<std::array<int, 3>> g_su_hc_recent[HC_N];
void su_hc_recent_push(int t, int h, int s, int v)
{
    if (t < 0 || t >= HC_N)
        return;
    auto& r = g_su_hc_recent[t];
    const std::array<int, 3> c{h, s, v};
    r.erase(std::remove(r.begin(), r.end(), c), r.end());
    r.insert(r.begin(), c);
    if (r.size() > 8)
        r.resize(8);
}
std::string su_hc_recent_text(int t)
{
    std::string o;
    if (t < 0 || t >= HC_N)
        return o;
    for (const auto& c : g_su_hc_recent[t]) {
        char b[32];
        snprintf(b, sizeof b, "%s%d,%d,%d", o.empty() ? "" : ";", c[0], c[1], c[2]);
        o += b;
    }
    return o;
}
// ev 29: a = track << 24 | hue << 14 | strength << 7 | brightness; fin: the mouse let go (or a swatch was clicked)
void su_hc_wheel(int a, bool fin)
{
    const int t = (a >> 24) & 0xff, h = (a >> 14) & 0x3ff, sv = (a >> 7) & 0x7f, vv = a & 0x7f;
    if (t >= HC_N || g_pe.on || h > 359 || sv > 100 || vv > 100)
        return;
    HcCol& x = g_cc_hair.t[t];
    if (x.on && x.h == h && x.s == sv && x.v == vv && !fin)
        return;
    cc_mark(A_HC * 4096 + t * 16 + 7);  // (one drag: one Undo step - the marks of one key a second apart merge)
    x.on = true, x.h = h, x.s = sv, x.v = vv;
    cc_touch();
    if (fin) {
        su_hc_recent_push(t, h, sv, vv);
        g_cc_note = std::string(t ? "胡须与眉毛" : "头发") + ": " + hc_words(h, sv, vv) + "（撤销可还原）。";
        logf("ui1: colour wheel - %s %d %d %d", t ? "beard and eyebrows" : "hair", h, sv, vv);
    }
}
