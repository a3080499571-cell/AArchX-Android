#!/usr/bin/env python3
"""List the instruction boundaries of a PE file from llvm-objdump.

Output: one line per instruction, "<addr> <hexbytes> <mnemonic>".
Standalone prefix lines (lock / rep / rex ...) are merged with the instruction
they prefix.  Lines objdump could not decode ("<unknown>") are dropped: they are
data bytes a linear sweep walked into, not instructions of the program.

Streams: objdump is read line by line and the output written as it goes, so a
PE with tens of millions of instructions does not need a multi-GB buffer (the
OrcV2/LLJIT tests are 12-17M instructions each).
"""
import sys, subprocess, re, os

PREFIX_MNEM = {
    'lock', 'rep', 'repz', 'repnz', 'repne', 'data16', 'data32', 'bnd', 'notrack',
    'addr32', 'rex', 'rex.w', 'rex.wb', 'rex.r', 'rex.rx', 'rex.rxb', 'rex.x',
    'rex.xb', 'rex.b', 'rex64', 'rex64x', 'xacquire', 'xrelease', 'cs', 'ds', 'es', 'fs', 'gs', 'ss',
}

LINE = re.compile(r'\s*([0-9a-f]+):\s+((?:[0-9a-f]{2}\s)+)\s*(.*)$')

def main():
    if len(sys.argv) < 3:
        sys.exit('usage: bt_insnlist.py <pe.exe> <out.txt>')
    exe, out = sys.argv[1], sys.argv[2]
    cand = [os.environ.get('OBJDUMP')] if os.environ.get('OBJDUMP') else []
    cand += ['/opt/tools/llvm-18/bin/llvm-objdump', 'llvm-objdump', 'llvm-objdump-18',
             '/usr/lib/llvm-18/bin/llvm-objdump', '/usr/bin/llvm-objdump']
    objdump = next((c for c in cand if c and os.path.exists(c)), None) or next((c for c in cand if c), 'llvm-objdump')
    proc = subprocess.Popen([objdump, '-d', exe], stdout=subprocess.PIPE,
                            stderr=subprocess.DEVNULL, text=True, bufsize=1 << 20)
    n = 0
    pend = None
    with open(out, 'w') as f:
        for line in proc.stdout:
            m = LINE.match(line)
            if not m:
                continue
            addr = int(m.group(1), 16)
            bs = m.group(2).replace(' ', '')
            mnem = (m.group(3) or '').strip()
            word = mnem.split()[0].lower() if mnem else ''
            if '<unknown>' in mnem:
                pend = None
                continue
            # a standalone prefix line: the mnemonic is just the prefix token
            # (no following instruction on the line).  REX+lock shows up as
            # e.g. "47 f0   lock" -- more than one byte, so test the token
            # count, not the byte length.
            if word in PREFIX_MNEM and len(mnem.split()) == 1:
                if pend is None:
                    pend = [addr, bs]
                else:
                    pend[1] += bs
                continue
            if pend is not None:
                f.write('%x %s %s\n' % (pend[0], pend[1] + bs, mnem.split()[0] if mnem else ''))
                pend = None
            else:
                f.write('%x %s %s\n' % (addr, bs, mnem.split()[0] if mnem else ''))
            n += 1
        if pend is not None:
            f.write('%x %s \n' % (pend[0], pend[1]))
    rc = proc.wait()
    if rc != 0:
        sys.exit('llvm-objdump failed rc=%d' % rc)
    print('rows %d -> %s' % (n, out))

if __name__ == '__main__':
    main()
