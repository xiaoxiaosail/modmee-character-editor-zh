# -*- coding: utf-8 -*-
"""把 creator.inc 里剩余的英文提示语按“整条字符串字面量”替换成中文。
只改双引号内的文本，不碰任何标识符、键名与比较用的英文值。
"""
import io
import os
import sys

SRC = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'source', 'src', 'creator.inc')

M = {
    "Put a person's look on Lucia first: the head goes onto that body.": "请先给露西亚套用某个人的外观：头是装在那具身体上的。",
    "That person cannot be edited: adults only.": "这个人物无法编辑：仅限成年人。",
    "That person cannot be edited (adults only, and they must have been read once).": "这个人物无法编辑（仅限成年人，且必须已读取过一次）。",
    "That is Lucia or Jason: use their own button.": "这是露西亚或杰森：请用他们各自的按钮。",
    "Nobody of that name.": "没有叫这个名字的人。",
    "Still putting the last look on: try again in a moment.": "上一次的外观还在套用中：请稍后再试。",
    "Still busy with the last choice: try in a moment.": "上一项还在处理中：请稍后再试。",
    "That saved character is gone.": "那个已保存的角色已不存在。",
    "That look did not load: pick it again.": "该外观没有加载成功：请重新选择。",
    "The game refused that look on ": "游戏拒绝了把该外观套用到 ",
    "The game had no room for that look just now: pick it again.": "游戏暂时没有空间处理该外观：请重新选择。",
    "Lucia's own look.": "露西亚自己的外观。",
    "The other person's head is off: this body has its own head again.": "已卸下他人的头：这具身体恢复了原本的头。",
    "Another person's look goes onto Lucia and Jason only.": "套用他人外观仅适用于露西亚和杰森。",
    " Their skin type differs from the body's, so the neck may show a line.": " 他们的肤色类型与身体不同，颈部可能会出现色差线。",
    "That is the person whose body is on already.": "这已经是当前使用的身体了。",
    "Now pick the person whose head goes on. This body's skin type is not known: pick someone of a similar skin tone.": "现在选择要换上谁的头。这具身体的肤色类型未知：请选肤色相近的人。",
    "Now pick the person whose head goes on. The list shows people of the same skin type (": "现在选择要换上谁的头。列表只显示相同肤色类型的人物（",
    "), so that head and neck match.": "），这样头和颈部的肤色才一致。",
    "All 40 places are taken: remove one first (select it, press Delete).": "全部 40 个位置已占满：请先删除一个（选中后按 Delete）。",
    "Saved as character ": "已保存为角色 ",
    "Character ": "角色 ",
    " is on.": " 已启用。",
    " removed (a copy is kept in modmee_saved\\removed).": " 已移除（副本保留在 modmee_saved\\removed 中）。",
    " could not be removed.": " 无法移除。",
    "Still reading ": "仍在读取 ",
    "'s body: save again in a moment.": " 的身体：请稍后再保存一次。",
    "'s body: try again in a moment.": " 的身体：请稍后再试。",
    "Saved: ": "已保存：",
    " is as the game made them again.": " 已恢复为游戏原本的样子。",
    "Could not write the file for ": "无法为 ",
    ": nothing saved.": " 写入文件：没有保存任何内容。",
    " in the world gets this": " 都会应用这项改动",
    " - the look of ": " - 外观来自 ",
    " and the body.": "，并连同身体。",
    " body.": " 的身体。",
    " is back as the game made them here. Press Save to keep it that way for everyone of them.": " 已恢复为游戏原本的样子。点保存可让所有同类人物都保持这样。",
    "'s own look again. Press Save to keep it for everyone of them.": " 已恢复为自己的外观。点保存可让所有同类人物都保持这样。",
    "That look cannot go on ": "无法把该外观套用到 ",
    "'s look is not known yet (adults only; everyone is read once with 'Read everyone' on Jason's 'Saved characters' page).": " 的外观还未知（仅限成年人；在杰森的「已保存角色」页点一次「读取所有人物」即可全部读取）。",
    "The look of ": "外观来自 ",
    " goes on ": " 将套用到 ",
    ". Press Save: every ": "。点保存：世界中每一个 ",
    " in the world gets it.": " 都会应用。",
    "That character has a ": "该角色的身体是",
    "woman's": "女性",
    "man's": "男性",
    " body: it does not go on ": "身体：无法套用到 ",
    " is not on the list of people a look can come from: no character can be made of them.": " 不在可作为外观来源的人物列表中：无法为他们创建角色。",
    " has all 40 saved characters taken: remove one first.": " 的 40 个已保存角色名额已满：请先删除一个。",
    " is saved as ": " 已保存为 ",
    "'s character ": " 的角色 ",
    ": put it on ": "：可在 ",
    " on their 'Saved characters' page.": " 的「已保存角色」页上套用它。",
    "Nothing to save yet: pick clothes on the Clothes page first.": "还没有可保存的内容：请先在「服装」页挑选衣物。",
    "All 60 outfit places are taken: remove one first (select it, press Delete).": "全部 60 个套装位置已占满：请先删除一个（选中后按 Delete）。",
    "The outfit could not be saved (modmee_saved is not writable).": "套装保存失败（modmee_saved 不可写入）。",
    "Saved as outfit ": "已保存为套装 ",
    ": ": "：",
    "Outfit ": "套装 ",
    " was made for a ": " 是为",
    " body, so it does not go on this one.": "身体制作的，因此无法套用到这具身体。",
    " removed (a copy is kept in modmee_saved\\removed).": " 已移除（副本保留在 modmee_saved\\removed 中）。",
    " could not be removed.": " 无法移除。",
    "Makeup and nails do not show on a man's body, so nothing was changed.": "妆容和指甲在男性身体上不会显示，因此没有做任何改动。",
    "No top or bottom for this body was found, so the clothes were left as they are.": "没有找到适合这具身体的上下装，衣物保持原样。",
    "For a person of the world, use 'Surprise me' on each page.": "对于世界中的人物，请在各页分别使用「随机生成」。",
    "Surprise: the look did not come in 25 s, so the clothes were left as they are.": "随机生成：外观 25 秒内没有加载完成，衣物保持原样。",
    "Everything is back at the base look (Undo brings it back).": "全部已恢复为初始外观（撤销可还原）。",
    "A random body (again for another; Undo goes back).": "随机身体（再按一次可换一个；撤销可还原）。",
    "The body is back at the base look (Undo brings it back).": "身体已恢复为初始外观（撤销可还原）。",
    "A random face shape (again for another; Undo goes back).": "随机脸型（再按一次可换一个；撤销可还原）。",
    "The face shape is back at the game's own (Undo brings it back).": "脸型已恢复为游戏原本的样子（撤销可还原）。",
    "Taking the look of the nearest person (nobody within 4 m: nothing happens).": "正在套用最近那个人的外观（4 米内没人则不会发生任何事）。",
    "Head picking cancelled.": "已取消选择头部。",
    "The sunglasses are off.": "墨镜已关闭。",
    "The sunglasses are on.": "墨镜已开启。",
    "Another character: this one has their own settings.": "另一个角色：它有自己独立的设置。",
    "Body dots are on: grab a dot and drag. Hold Shift for a dot's other controls. Right-click resets a dot.": "身体节点已开启：抓住节点拖动。按住 Shift 可使用节点的其他控制。右键可重置节点。",
    "That person cannot be edited: adults only.": "这个人物无法编辑：仅限成年人。",
    "Nobody near you can be edited (adults only). Stand next to the person, then press this again.": "你附近没有人可编辑（仅限成年人）。请站到那个人旁边再按一次。",
    "Nobody close to you: stand next to the person, then press this again.": "你附近没有人：请站到那个人旁边再按一次。",
    ": what you change here stays on them in the world.": "：你在这里的改动会保留在世界中的他们身上。",
    "Pick anyone from the list: they come into the editor, and what you change stays on them in the world.": "从列表中选择任意一个人：他们会进入编辑器，你的改动会保留在世界中的他们身上。",
    "Lucia, the one you play.": "露西亚，你正在扮演的角色。",
    "Jason, the one you play.": "杰森，你正在扮演的角色。",
    "Lucia: what you choose here is hers. You stay Jason.": "露西亚：你在这里的选择都属于她。你仍在扮演杰森。",
    "Jason: what you choose here is his. You stay Lucia.": "杰森：你在这里的选择都属于他。你仍在扮演露西亚。",
    "Lucia is on the screen.": "露西亚已在画面中。",
    "Jason is on the screen.": "杰森已在画面中。",
    "Cannot switch: ": "无法切换：",
    ": any colour is on - the sliders choose it.": "：已启用任意颜色 - 由滑条决定。",
    ": the colour of the list again.": "：已恢复列表中的颜色。",
    ": the tips have a colour of their own.": "：指尖有独立的颜色。",
    ": one colour from root to tip.": "：从发根到发梢同一种颜色。",
    "Press again to remove ": "再按一次即可移除 ",
    ". A copy is kept in modmee_saved\\removed.": "。副本保留在 modmee_saved\\removed 中。",
    ": done": "：已执行",
    "Trying on ": "试穿中 ",
    ": kept": "：已保留",
    " (": " （",
    " off to show it)": " 已脱下以显示）",
    "Press again to ": "再按一次即可",
    ". Undo also brings it back.": "。撤销同样可还原。",
    "The character's own body takes over first; the editor opens in a moment.": "角色自身的身体会先接管，编辑器稍后打开。",
}

ALLOW_MULTI = True


def main():
    s = io.open(SRC, encoding='utf-8', newline='').read()
    hit = 0
    miss = []
    for en, zh in M.items():
        needle = '"%s"' % en.replace('"', '\\"')
        c = s.count(needle)
        if c == 0:
            miss.append(en)
            continue
        s = s.replace(needle, '"%s"' % zh.replace('"', '\\"'))
        hit += c
    io.open(SRC, 'w', encoding='utf-8', newline='').write(s)
    print('替换 %d 处，未命中 %d 条' % (hit, len(miss)))
    for m in miss:
        print('  未命中: %s' % m)


if __name__ == '__main__':
    main()
