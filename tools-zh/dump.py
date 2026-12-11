# -*- coding: utf-8 -*-
"""列出各源码文件中「可能显示给玩家」的字符串行（排除 logf 日志行），用于人工翻译。"""
import os
import re
import sys

SRC = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'source', 'src')
LIT = re.compile(r'"((?:[^"\\]|\\.)*)"')

SKIP_CALLS = ('logf(', 'LOG(', 'OutputDebugString')


def candidates(path):
    out = []
    with open(path, encoding='utf-8') as f:
        for no, line in enumerate(f, 1):
            s = line.strip()
            if not s or s.startswith('//') or s.startswith('#'):
                continue
            if any(k in line for k in SKIP_CALLS):
                continue
            lits = LIT.findall(line)
            if not lits:
                continue
            if not any(re.search(r'[A-Za-z]', x) for x in lits):
                continue
            out.append((no, s))
    return out


def main():
    names = sorted(f for f in os.listdir(SRC) if f.endswith(('.inc', '.cpp', '.h', '.hpp')))
    if len(sys.argv) > 1:
        names = [n for n in names if n in sys.argv[1:]]
    tot = 0
    for n in names:
        c = candidates(os.path.join(SRC, n))
        tot += len(c)
        print('%5d  %s' % (len(c), n))
    print('%5d  TOTAL' % tot)


if __name__ == '__main__':
    main()
