# -*- coding: utf-8 -*-
"""抽取 wardrobe.inc 中的物品名 / 分类名 / 人物标签，输出待译清单（TSV）。"""
import os
import re
import json

SRC = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'source', 'src')
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'zh')

LIT = re.compile(r'"((?:[^"\\]|\\.)*)"')


def block(text, start_marker, end_marker):
    i = text.index(start_marker)
    j = text.index(end_marker, i)
    return text[i + len(start_marker):j], i, j


def main():
    os.makedirs(OUT, exist_ok=True)
    w = open(os.path.join(SRC, 'wardrobe.inc'), encoding='utf-8').read()

    cat_block, _, _ = block(w, 'constexpr Cat CATS[43] = {', '\n};')
    ent = re.findall(r'\{"((?:[^"\\]|\\.)*)",\s*(\d)\}', cat_block)
    cat_names = [a for a, _ in ent]
    cat_groups = [b for _, b in ent]

    str_block, _, _ = block(w, 'constexpr const char* STR[4112] = {', '\n};')
    names = [m.group(1) for m in LIT.finditer(str_block)]

    print('分类 %d 条, 物品名 %d 条' % (len(cat_names), len(names)))

    with open(os.path.join(OUT, 'wardrobe_cat.tsv'), 'w', encoding='utf-8') as f:
        for i, (n, g) in enumerate(zip(cat_names, cat_groups)):
            f.write('%d\t%s\t%s\n' % (i, n, g))

    uniq = []
    seen = set()
    for n in names:
        if n and n not in seen:
            seen.add(n)
            uniq.append(n)
    with open(os.path.join(OUT, 'wardrobe_str.tsv'), 'w', encoding='utf-8') as f:
        f.write('# 唯一物品名 %d / 总数 %d\n' % (len(uniq), len(names)))
        for n in sorted(uniq):
            f.write('%s\t\n' % n)
    print('唯一物品名 %d 条 -> wardrobe_str.tsv' % len(uniq))


if __name__ == '__main__':
    main()
