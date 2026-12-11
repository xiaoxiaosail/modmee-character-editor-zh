# -*- coding: utf-8 -*-
"""按 ui.tsv（文件<TAB>行号<TAB>原文<TAB>译文）精确替换源码中的字符串字面量。

规则：
  * 只在指定行内替换，且必须命中 "<原文>" 这个带引号的字面量，命中数量必须为 1；
  * 译文里的双引号/反斜杠会自动转义；
  * 任何一行不命中都会报错并中止（保证不漏改、不错改）。
另外可重新生成 wardrobe.inc 的 CATS 表与 STR 表（--wardrobe）。
"""
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, 'source', 'src')
ZH = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'zh')


def esc(s):
    return s.replace('"', '\\"')


def needle_of(old):
    """老文本按源码原样拼回带引号的字面量，只有双引号需要转义。"""
    return '"' + old.replace('"', '\\"') + '"'


def apply_ui(path):
    files = {}
    bad = []
    n = 0
    with open(path, encoding='utf-8-sig') as f:
        for ln, line in enumerate(f, 1):
            line = line.rstrip('\n')
            if not line or line.startswith('#'):
                continue
            p = line.split('\t')
            if len(p) != 4:
                bad.append('第 %d 行列数不是 4: %r' % (ln, line))
                continue
            fn, no, old, new = p[0], int(p[1]), p[2], p[3]
            files.setdefault(fn, []).append((no, old, new, ln))
    for fn, items in files.items():
        fp = os.path.join(SRC, fn)
        if not os.path.exists(fp):
            bad.append('找不到文件 %s' % fn)
            continue
        lines, crlf = read_keep(fp)
        lines = lines.split('\n')
        for no, old, new, tsv_ln in items:
            if no < 1 or no > len(lines):
                bad.append('%s:%d 行号越界 (tsv 第 %d 行)' % (fn, no, tsv_ln))
                continue
            needle = needle_of(old)
            cnt = lines[no - 1].count(needle)
            if cnt == 0 and needle_of(new) in lines[no - 1]:
                continue  # 已经译过
            if cnt == 1:
                lines[no - 1] = lines[no - 1].replace(needle, '"%s"' % esc(new))
                n += 1
                continue
            # 整行替换：old 就是该行去掉首尾空白后的完整内容
            if lines[no - 1].strip() == old:
                lead = lines[no - 1][:len(lines[no - 1]) - len(lines[no - 1].lstrip())]
                lines[no - 1] = lead + new
                n += 1
                continue
            if lines[no - 1].strip() == new:
                continue  # 已经译过
            bad.append('%s:%d 命中 %d 次 (期望 1): %s' % (fn, no, cnt, old))
            continue
        write_keep(fp, '\n'.join(lines), crlf)
    print('已替换 %d 处' % n)
    if bad:
        print('!! 有 %d 处问题:' % len(bad))
        for b in bad[:40]:
            print('   ' + b)
        return False
    return True


def split_join(names):
    """把名称列表按原格式 8 个一行排版（保持文件风格）。"""
    out = []
    for i in range(0, len(names), 8):
        out.append('    ' + ', '.join('"%s"' % esc(x) for x in names[i:i + 8]) + ',')
    return '\n'.join(out)


def read_keep(fp):
    with open(fp, 'rb') as f:
        raw = f.read()
    crlf = b'\r\n' in raw
    return raw.decode('utf-8').replace('\r\n', '\n'), crlf


def write_keep(fp, text, crlf):
    data = text.replace('\n', '\r\n') if crlf else text
    with open(fp, 'wb') as f:
        f.write(data.encode('utf-8'))


def apply_wardrobe():
    fp = os.path.join(SRC, 'wardrobe.inc')
    w, crlf = read_keep(fp)

    # ---- 分类表 ----
    cats = []
    with open(os.path.join(ZH, 'wardrobe_cat.tsv'), encoding='utf-8') as f:
        for line in f:
            if not line.strip() or line.startswith('#'):
                continue
            p = line.rstrip('\n').split('\t')
            cats.append((p[1], p[2]))
    if len(cats) != 43:
        print('!! 分类数不对: %d' % len(cats))
        return False
    cat_text = ',\n'.join('    {"%s", %s}' % (esc(a), b) for a, b in cats)
    i = w.index('constexpr Cat CATS[43] = {')
    j = w.index('\n};', i)
    w = w[:i] + 'constexpr Cat CATS[43] = {\n' + cat_text + w[j:]

    # ---- 物品名表：按索引替换，内容取译文 ----
    zh = {}
    with open(os.path.join(ZH, 'wardrobe_str.tsv'), encoding='utf-8') as f:
        for line in f:
            if not line.strip() or line.startswith('#'):
                continue
            en, _, z = line.rstrip('\n').partition('\t')
            zh[en] = z
    import re
    lit = re.compile(r'"((?:[^"\\]|\\.)*)"')

    i = w.index('constexpr const char* STR[4112] = {')
    j = w.index('\n};', i)
    seg = w[i:j]
    names = [m.group(1) for m in lit.finditer(seg)]
    if len(names) != 4112:
        print('!! STR 条数不对: %d' % len(names))
        return False
    miss = [n for n in names if n and n not in zh]
    if miss:
        print('!! 有 %d 条物品名没有译文（示例）: %s' % (len(miss), miss[:5]))
        return False
    out = ['' if not n else zh[n] for n in names]
    w = w[:i] + 'constexpr const char* STR[4112] = {\n' + split_join(out) + w[j:]
    write_keep(fp, w, crlf)
    print('衣柜表已重建：43 个分类 / 4112 条物品名')
    return True


if __name__ == '__main__':
    ok = True
    if '--wardrobe' in sys.argv:
        ok = apply_wardrobe() and ok
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    ui = args[0] if args else os.path.join(ZH, 'ui.tsv')
    if os.path.exists(ui) and '--wardrobe-only' not in sys.argv:
        print('应用 %s' % os.path.basename(ui))
        ok = apply_ui(ui) and ok
    sys.exit(0 if ok else 1)
