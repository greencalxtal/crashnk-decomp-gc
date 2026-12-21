#!/usr/bin/env python3
"""Two-level (chunked) Metrowerks link.

mwldeppc link time grows with the square of the input object count (measured
2026-12-18 with GC/2.7 under wibo: 500 objects 1.8 s, 1000 7 s, 2000 25 s,
the 7,250-object REL ~6 min per link).  This tool partial-links runs of input
objects into chunk objects (`-r`), caches each chunk by the content of its
members, and runs the requested link over the chunks instead.

The output is byte-identical to a flat link as long as no chunk changes the
padding between input sections.  A partial-linked chunk's section gets the
largest alignment of its members, so the final link places it at the next
multiple of that alignment; a flat link places the chunk's first member at
the next multiple of the member's own alignment.  The chunk planner simulates
the flat layout (input sections concatenated per name, in input order) and
cuts a chunk before any member whose alignment the chunk's start offset in
some section would not satisfy.  The build's hash check stays the arbiter.

Usage (from a ninja rule):
  chunk_link.py --cmd "WRAPPER LINKER" --chunk-flags "..." --flags "..."
                --cache DIR [--keep NAME]... -o OUT RSP
"""
import argparse
import hashlib
import os
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

TARGET = 300  # objects per chunk; a 300-object partial link takes ~0.6 s
SHF_ALLOC = 2
SHT_NOBITS = 8


def alloc_sections(data):
    """{name: (size, align)} of the SHF_ALLOC sections of an ELF32 object."""
    if data[:4] != b"\x7fELF" or data[4] != 1:
        return None
    end = ">" if data[5] == 2 else "<"
    shoff, = struct.unpack_from(end + "I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(end + "HHH", data, 0x2E)
    hdrs = [struct.unpack_from(end + "IIIIIIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    stroff = hdrs[shstrndx][4]
    out = {}
    for name, typ, flags, _addr, _off, size, _link, _info, align, _es in hdrs:
        if not flags & SHF_ALLOC:
            continue
        nend = data.index(b"\0", stroff + name)
        sname = data[stroff + name:nend].decode("latin-1")
        sz, al = out.get(sname, (0, 1))
        a = max(align, 1)
        out[sname] = ((sz + a - 1) // a * a + size, max(al, a))
    return out


def plan(objs, infos, keep):
    """Split objs into groups: lists (chunks) or single kept paths."""
    groups, cur, start = [], [], {}
    off = {}
    for idx, (path, secs) in enumerate(zip(objs, infos)):
        kept = os.path.basename(path) in keep or secs is None
        placed = {}
        for name, (size, align) in (secs or {}).items():
            c = off.get(name, 0)
            placed[name] = ((c + align - 1) // align * align, align, size)
        cut = kept or (idx % TARGET == 0)
        if not cut:
            for name, (p, align, _s) in placed.items():
                if name in start:
                    first, m = start[name]
                    if first % max(m, align):
                        cut = True
                        break
        if cut and cur:
            groups.append(cur)
            cur, start = [], {}
        for name, (p, align, size) in placed.items():
            if name in start:
                start[name] = (start[name][0], max(start[name][1], align))
            else:
                start[name] = (p, align)
            off[name] = p + size
        if kept:
            groups.append(path)
            start = {}
        else:
            cur.append(path)
    if cur:
        groups.append(cur)
    return groups


CHUNK_TIMEOUT = 180  # a chunk links in a few seconds; see build() below


def run(cmd, flags, out, inputs, timeout=None):
    fd, rsp = tempfile.mkstemp(prefix="cl_", suffix=".rsp",
                               dir=os.path.dirname(out) or ".")
    with os.fdopen(fd, "w") as f:
        f.write("\n".join(inputs) + "\n")
    try:
        p = subprocess.run([*shlex.split(cmd), *shlex.split(flags), "-o", out, "@" + rsp],
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
                           timeout=timeout)
    except subprocess.TimeoutExpired as e:
        return -1, f"timed out after {timeout} s\n{e.output or ''}"
    finally:
        os.unlink(rsp)
    return p.returncode, p.stdout


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--cmd", required=True)
    ap.add_argument("--chunk-flags", required=True)
    ap.add_argument("--flags", required=True)
    ap.add_argument("--cache", required=True)
    ap.add_argument("--keep", action="append", default=[])
    ap.add_argument("-o", dest="out", required=True)
    ap.add_argument("rsp")
    a = ap.parse_args()

    objs = [l.strip() for l in open(a.rsp) if l.strip()]
    datas = [open(p, "rb").read() for p in objs]
    infos = [alloc_sections(d) for d in datas]
    hashes = {p: hashlib.sha1(d).hexdigest() for p, d in zip(objs, datas)}
    del datas
    os.makedirs(a.cache, exist_ok=True)

    entries, todo, used = [], [], set()
    for g in plan(objs, infos, set(a.keep)):
        if isinstance(g, str):
            entries.append(g)
            continue
        h = hashlib.sha1((a.cmd + "\0" + a.chunk_flags + "\0").encode())
        for p in g:
            h.update(f"{p}\0{hashes[p]}\n".encode())
        path = os.path.join(a.cache, f"c_{h.hexdigest()[:16]}.o")
        used.add(os.path.basename(path))
        used.add(os.path.basename(path)[:-2] + ".bad")
        entries.append((path, g))
        if not os.path.exists(path) and not os.path.exists(path[:-2] + ".bad"):
            todo.append((path, g))

    def build(item):
        path, g = item
        # mwld 1.3.2 truncates output file names to 31 characters: link under
        # the final name in a private directory per chunk, then move it
        tmpdir = os.path.join(a.cache, f"tmp{os.getpid()}_{os.path.basename(path)[2:-2]}")
        os.makedirs(tmpdir, exist_ok=True)
        tmp = os.path.join(tmpdir, os.path.basename(path))
        code, log = run(a.cmd, a.chunk_flags, tmp, g, timeout=CHUNK_TIMEOUT)
        if code or not os.path.exists(tmp):
            # mwld 1.3.2 crashes (SIGSEGV) on -r of some object sets that it
            # links fine flat (seen 2026-12-18 on auto_03_80152748_text.o,
            # t_80154b30.o, auto_03_80154B50_text.o): remember the chunk as
            # bad and link its members directly, which keeps the flat layout.
            # It can also spin forever on -r (2026-12-18: 20 min at 100 % CPU
            # in the integration gate), hence the timeout.
            with open(path[:-2] + ".bad", "w") as f:
                f.write(f"exit {code}\n{log}")
        else:
            os.replace(tmp, path)
        shutil.rmtree(tmpdir, ignore_errors=True)

    jobs = max(1, min(len(todo), (os.cpu_count() or 2) // 2))
    with ThreadPoolExecutor(jobs) as ex:
        list(ex.map(build, todo))

    final = []
    for e in entries:
        if isinstance(e, str):
            final.append(e)
        elif os.path.exists(e[0]):
            final.append(e[0])
        else:
            final.extend(e[1])

    for f in os.listdir(a.cache):
        if f.startswith("c_") and f.endswith((".o", ".bad")) and f not in used:
            try:
                os.unlink(os.path.join(a.cache, f))
            except OSError:
                pass

    code, log = run(a.cmd, a.flags, a.out, final)
    sys.stdout.write(log)
    return code


if __name__ == "__main__":
    sys.exit(main())
