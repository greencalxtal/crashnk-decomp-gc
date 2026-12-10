#!/usr/bin/env python3
"""List the port stubs that the retail boot path actually reaches.

The port stubs every symbol the linked decompiled units do not define
(`gen_stubs.py`); most of the 1700+ function stubs are cold game code. This
tool walks the retail call graph (the split assembly of `main.dol` and
`main.rel`) breadth-first from a root and prints only the reached functions
that are still stubs, in call order, with their retail size.

    python3 port/tools/boot_stubs.py                    # from fn_1_8 (REL boot)
    python3 port/tools/boot_stubs.py --root fn_1_760    # the boot step only
    python3 port/tools/boot_stubs.py --root fn_1_4030   # the "initIGMemPools" path
    python3 port/tools/boot_stubs.py --stubs build/port-dev/stubs.txt

It needs the retail split assembly under `build/<version>/`, i.e. a checkout
where the GameCube build has run at least once.
"""
import argparse
import glob
import os
import re

FN = re.compile(r'^\.fn\s+([A-Za-z_]\w*),')
BL = re.compile(r'\bbl\s+([A-Za-z_]\w*)')
SYM = re.compile(r'^([A-Za-z_]\w*)\s*=\s*\S+;\s*//.*size:(0x[0-9A-Fa-f]+)')


def parse_asm(paths):
    """caller -> set of directly called functions, from `bl` in the asm."""
    graph = {}
    for path in paths:
        current = None
        with open(path, errors='replace') as f:
            for line in f:
                m = FN.match(line)
                if m:
                    current = m.group(1)
                    graph.setdefault(current, set())
                    continue
                if line.startswith('.endfn'):
                    current = None
                    continue
                if current is None:
                    continue
                m = BL.search(line)
                if m:
                    graph[current].add(m.group(1))
    return graph


def read_sections(path, wanted):
    """Lines of the `## <wanted>` section of a stubs/symbols file."""
    out = set()
    section = None
    if not os.path.exists(path):
        return out
    with open(path) as f:
        for line in f:
            line = line.strip()
            if line.startswith('## '):
                section = line[3:]
                continue
            if not line or line.startswith('#'):
                continue
            if section == wanted:
                out.add(line)
    return out


def read_sizes(paths):
    sizes = {}
    for path in paths:
        if not os.path.exists(path):
            continue
        with open(path) as f:
            for line in f:
                m = SYM.match(line.strip())
                if m and m.group(1) not in sizes:
                    sizes[m.group(1)] = int(m.group(2), 16)
    return sizes


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--version', default='GCNE7D')
    ap.add_argument('--stubs', default='build/port-vita/stubs.txt')
    ap.add_argument('--root', action='append', default=None,
                    help='boot-path root (default fn_1_8), repeatable')
    ap.add_argument('--all', action='store_true',
                    help='list every reached function, not only stubs')
    args = ap.parse_args()

    build = os.path.join('build', args.version)
    paths = sorted(glob.glob(os.path.join(build, 'asm', '**', '*.s'), recursive=True))
    paths += sorted(glob.glob(os.path.join(build, 'main_rel', 'asm', '**', '*.s'),
                              recursive=True))
    if not paths:
        raise SystemExit('no retail assembly under build/%s: run `ninja` once'
                         % args.version)
    graph = parse_asm(paths)
    stubs = read_sections(args.stubs, 'functions')
    sizes = read_sizes([os.path.join('config', args.version, 'symbols.txt'),
                        os.path.join('config', args.version, 'symbols_rel.txt')])

    roots = args.root or ['fn_1_8']
    order = []
    seen = set()
    queue = list(roots)
    while queue:
        name = queue.pop(0)
        if name in seen:
            continue
        seen.add(name)
        order.append(name)
        for callee in sorted(graph.get(name, ())):
            if callee not in seen:
                queue.append(callee)

    stub_hits = [n for n in order if n in stubs]
    print('boot path from %s: %d functions reached, %d still stubs'
          % (' '.join(roots), len(order), len(stub_hits)))
    print()
    index = 0
    for name in order:
        if not (args.all or name in stubs):
            continue
        size = sizes.get(name)
        print('%4d  %-24s %s' % (index, name,
                                '0x%X' % size if size else '?'))
        index += 1


if __name__ == '__main__':
    main()
