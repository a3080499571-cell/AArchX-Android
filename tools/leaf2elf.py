#!/usr/bin/env python3
"""Convert src/leaf.s (Mach-O assembler syntax) to ELF syntax for the Android build.

- drops the leading underscore from ocerz_* symbols
- turns @PAGE / @PAGEOFF relocations into plain / :lo12: (adrp + ldr/str)
- marks the leaf entry points hidden (they are called from jit.c blocks, not
  from other shared objects)
"""
import re, sys

def convert(text: str) -> str:
    t = re.sub(r'(?<![\w])_ocerz_', 'ocerz_', text)
    # PAGEOFF before PAGE: the latter is a prefix of the former
    t = t.replace('ocerz_leaf_declined@PAGEOFF', ':lo12:ocerz_leaf_declined')
    t = t.replace('ocerz_leaf_declined@PAGE', 'ocerz_leaf_declined')
    names = ['ocerz_leaf_lo', 'ocerz_leaf_hi', 'ocerz_leaf_strlen', 'ocerz_leaf_strnlen',
             'ocerz_leaf_strcmp', 'ocerz_leaf_strncmp', 'ocerz_leaf_memcmp', 'ocerz_leaf_strchr',
             'ocerz_leaf_memchr', 'ocerz_leaf_memmove', 'ocerz_leaf_memset', 'ocerz_leaf_call',
             'ocerz_leaf_declined']
    for n in names:
        t = t.replace(f'.globl {n}\n', f'.globl {n}\n.hidden {n}\n')
    return t

if __name__ == '__main__':
    src, dst = sys.argv[1], sys.argv[2]
    open(dst, 'w').write(convert(open(src).read()))
