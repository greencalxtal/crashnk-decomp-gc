#!/usr/bin/env python3
"""Extract the decompilation inputs from the Crash Nitro Kart (GCNE7D) image.

The source image is an NKit-scrubbed GameCube ISO whose game files are intact.
Its file table uses the usual big-endian GameCube FST layout with 12-byte
entries, interpreted here as described in PLAN.md section 1.1:

    word0 = name_offset | (is_dir << 24)
    word1 = absolute offset in the image   (files only)
    word2 = size                          (files)
          | index one past the last entry (directories)

Entry 0 is the root directory; its word2 is the total number of entries.

Outputs (under --out, default orig/GCNE7D):
    sys/main.dol   boot DOL taken from the image header (not present in the FST)
    sys/main.rel   main.rel taken from the FST
    files.txt      every FST entry, one per line

Everything is validated against the known SHA-1 hashes, so the script fails
loudly on a different image. It is idempotent: files that already match are
left untouched. Standard library only, no network access.
"""

from __future__ import annotations

import argparse
import hashlib
import os
import struct
import sys
import tempfile

GAME_ID = b"GCNE7D"

EXPECTED = {
    "sys/main.dol": "0b2b8165a8cbc8770a47bf3d7c732072a61233ef",
    "sys/main.rel": "4a1c8e528035f18103d27bf77ce25026c8748e25",
}

DEFAULT_ISO = "/mnt/linux_games/roms/gamecube/Crash Nitro Kart (USA)/Crash Nitro Kart (USA).nkit.iso"


def sha1_file(path: str) -> str:
    h = hashlib.sha1()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def read_exact(f, offset: int, size: int) -> bytes:
    f.seek(offset)
    data = f.read(size)
    if len(data) != size:
        raise ValueError(f"short read at 0x{offset:X}: wanted {size}, got {len(data)}")
    return data


def dol_size(dol: bytes) -> int:
    """Total DOL size from its own header: max(section offset + section size)."""
    if len(dol) < 0x100:
        raise ValueError("DOL smaller than its 0x100-byte header")
    text_off = struct.unpack(">7I", dol[0x00:0x1C])
    data_off = struct.unpack(">11I", dol[0x1C:0x48])
    text_sz = struct.unpack(">7I", dol[0x90:0xAC])
    data_sz = struct.unpack(">11I", dol[0xAC:0xD8])
    ends = [o + s for o, s in zip(text_off + data_off, text_sz + data_sz) if s]
    if not ends:
        raise ValueError("DOL has no sections")
    return max(ends)


def parse_fst(fst: bytes, strings: bytes, count: int):
    """Yield (path, is_dir, offset, size) for every entry except the root."""

    def name_at(off: int) -> str:
        end = strings.find(b"\0", off)
        if end < 0:
            raise ValueError(f"unterminated name at string offset 0x{off:X}")
        return strings[off:end].decode("latin-1")

    entries = []

    def walk(idx: int, end: int, prefix: str, seen: set) -> None:
        if not 0 <= idx <= end <= count:
            raise ValueError(f"bad directory range [{idx}, {end}) for {prefix!r}")
        i = idx
        while i < end:
            if i in seen:
                raise ValueError(f"FST cycle at entry {i} ({prefix})")
            seen.add(i)
            w0, w1, w2 = struct.unpack(">III", fst[i * 12:(i + 1) * 12])
            name = name_at(w0 & 0xFFFFFF)
            is_dir = (w0 >> 24) & 0xFF
            path = prefix + name
            if is_dir:
                entries.append((path + "/", True, 0, 0))
                walk(i + 1, w2, path + "/", seen)
                i = w2
            else:
                entries.append((path, False, w1, w2))
                i += 1

    root_w0, _, root_end = struct.unpack(">III", fst[0:12])
    if root_end != count:
        raise ValueError(f"root entry says {root_end} entries, expected {count}")
    if not (root_w0 >> 24) & 0xFF:
        raise ValueError("root entry is not marked as a directory")
    walk(1, root_end, "", set())
    return entries


def write_if_different(path: str, data: bytes) -> bool:
    """Atomically write data unless the file already holds it. Returns True if written."""
    if os.path.exists(path):
        with open(path, "rb") as f:
            if f.read() == data:
                return False
    os.makedirs(os.path.dirname(path) or ".", exist_ok=True)
    fd, tmp = tempfile.mkstemp(dir=os.path.dirname(path) or ".", prefix=".tmp-")
    try:
        with os.fdopen(fd, "wb") as f:
            f.write(data)
        os.chmod(tmp, 0o644)
        os.replace(tmp, path)
    except BaseException:
        os.unlink(tmp)
        raise
    return True


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("iso", nargs="?", default=os.environ.get("CNK_ISO", DEFAULT_ISO),
                    help="path to the NKit ISO image (default: $CNK_ISO or the known local copy)")
    ap.add_argument("--out", default="orig/GCNE7D", help="output directory (default: orig/GCNE7D)")
    args = ap.parse_args()

    if not os.path.isfile(args.iso):
        print(f"error: ISO not found: {args.iso}", file=sys.stderr)
        return 2

    with open(args.iso, "rb") as f:
        header = read_exact(f, 0, 0x440)
        game_id = header[0:6]
        dol_off, fst_off, fst_size = struct.unpack(">III", header[0x420:0x42C])
        if game_id != GAME_ID:
            print(f"error: unexpected game id {game_id!r} (want {GAME_ID!r})", file=sys.stderr)
            return 1
        if not (dol_off and fst_off and fst_size):
            print("error: image header has empty DOL/FST fields", file=sys.stderr)
            return 1

        dol_header = read_exact(f, dol_off, 0x100)
        dol = read_exact(f, dol_off, dol_size(dol_header))
        fst = read_exact(f, fst_off, fst_size)

        # The string table follows the entry array; the FST size covers both.
        count = struct.unpack(">III", fst[0:12])[2]
        entries_size = count * 12
        if entries_size > fst_size:
            print("error: FST too small for its entry count", file=sys.stderr)
            return 1
        strings = fst[entries_size:fst_size]
        entries = parse_fst(fst, strings, count)

        wanted = {"main.rel": None, "main.str": None}
        for path, is_dir, off, size in entries:
            if not is_dir and path in wanted:
                if wanted[path] is not None:
                    print(f"error: duplicate {path} in FST", file=sys.stderr)
                    return 1
                wanted[path] = (off, size)
        if wanted["main.rel"] is None:
            print("error: main.rel not found in FST", file=sys.stderr)
            return 1
        rel_off, rel_size = wanted["main.rel"]
        rel = read_exact(f, rel_off, rel_size)

    outputs = {
        "sys/main.dol": dol,
        "sys/main.rel": rel,
    }

    ok = True
    for rel_path, data in outputs.items():
        got = hashlib.sha1(data).hexdigest()
        exp = EXPECTED[rel_path]
        status = "ok" if got == exp else "MISMATCH"
        if got != exp:
            ok = False
        print(f"{rel_path}: sha1 {got} ({status}, {len(data):#x} bytes)")
        if got == exp:
            write_if_different(os.path.join(args.out, rel_path), data)

    lines = [f"# Crash Nitro Kart (USA) GCNE7D file table", f"# root entries: {count}"]
    for path, is_dir, off, size in entries:
        if is_dir:
            lines.append(f"d\t{path}")
        else:
            lines.append(f"f\t{path}\t0x{off:08X}\t0x{size:08X}")
    write_if_different(os.path.join(args.out, "files.txt"),
                       ("\n".join(lines) + "\n").encode("latin-1"))
    print(f"files.txt: {len(entries)} entries")

    if not ok:
        print("error: hash mismatch, nothing extracted for the failing file", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
