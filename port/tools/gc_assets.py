#!/usr/bin/env python3
"""List and extract assets.gfc/assets.gob of the GCNE7D image, checking every entry.

Usage: gc_assets.py [ISO] [--out build/assets] [--list]

assets.gfc is big-endian:
    u32 magic 0x8008, gob size, block count, file count
    blocks x {u32 frame size, u32 gob offset, u32 next block | 0x7FFF at the end}
    blocks x  u32 adler32 of the whole frame
    files  x {u32 crc32 of the path, u32 size, u32 first block}
    files  x  72 bytes: NUL-terminated path (+ stale bytes), u32 crc32 of the
              contents at +64, u32 Unix time at +68
A gob frame is "STBL", 'z' (zlib) or '0' (stored), the payload, "ENBL"; frames
start on 0x800 boundaries and each holds up to 64 KiB of a file.

The .igb files inside are little-endian, see parse_igb. Every one is parsed.
Any inconsistency is an error. Standard library only.
"""

import argparse
import os
import struct
import sys
import zlib
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "scripts"))
from extract_iso import DEFAULT_ISO, GAME_ID, parse_fst, read_exact, write_if_different  # noqa: E402

GFC_MAGIC = 0x8008
END_OF_CHAIN = 0x7FFF
CHUNK = 0x10000
SECTOR = 0x800
NAME_RECORD = 72
IGB_MAGIC = 0xFADA
IGB_VERSION = 0x80000005
NO_REF = 0xFFFFFFFF


class AssetError(ValueError):
    pass


def check(ok, message):
    if not ok:
        raise AssetError(message)


def read_iso_files(iso, names):
    """Contents of the named files of the disc image, in order."""
    with open(iso, "rb") as f:
        header = read_exact(f, 0, 0x440)
        check(header[:6] == GAME_ID, f"unexpected game id {header[:6]!r}")
        fst_off, fst_size = struct.unpack_from(">2I", header, 0x424)
        fst = read_exact(f, fst_off, fst_size)
        count = struct.unpack_from(">I", fst, 8)[0]
        where = {path: (off, size) for path, is_dir, off, size
                 in parse_fst(fst, fst[count * 12:], count) if not is_dir}
        return [read_exact(f, *where[name]) for name in names]


def read_frame(gob, index, size, offset, adler):
    check(offset % SECTOR == 0 and size >= 9 and offset + size <= len(gob),
          f"block {index}: bad range 0x{offset:X}+0x{size:X}")
    frame = gob[offset:offset + size]
    check(frame[:4] == b"STBL" and frame[-4:] == b"ENBL", f"block {index}: bad frame markers")
    check(zlib.adler32(frame) == adler, f"block {index}: adler32 mismatch")
    kind, payload = frame[4:5], frame[5:-4]
    if kind == b"z":
        inflate = zlib.decompressobj()
        try:
            payload = inflate.decompress(payload, CHUNK + 1)
        except zlib.error as e:
            raise AssetError(f"block {index}: {e}") from e
        check(inflate.eof and not inflate.unused_data, f"block {index}: bad zlib stream length")
    else:
        check(kind == b"0", f"block {index}: unknown compression {kind!r}")
    check(len(payload) <= CHUNK, f"block {index}: more than 64 KiB")
    return payload


def read_archive(gfc, gob):
    """Yield (path, contents, timestamp) for every file, all checks applied."""
    check(len(gfc) >= 16, "gfc: truncated header")
    magic, gob_size, n_blocks, n_files = struct.unpack_from(">4I", gfc)
    check(magic == GFC_MAGIC, f"gfc: bad magic 0x{magic:X}")
    check(gob_size == len(gob), f"gfc: gob size 0x{gob_size:X}, file has 0x{len(gob):X}")
    check(len(gfc) == 16 + n_blocks * 16 + n_files * (12 + NAME_RECORD), "gfc: size does not fit its counts")
    adlers_at = 16 + n_blocks * 12
    files_at = adlers_at + n_blocks * 4
    names_at = files_at + n_files * 12
    blocks = list(struct.iter_unpack(">3I", gfc[16:adlers_at]))
    adlers = struct.unpack(f">{n_blocks}I", gfc[adlers_at:files_at])

    end = 0
    for offset, size in sorted((offset, size) for size, offset, _ in blocks):
        check(offset == end, f"gob: gap or overlap at 0x{end:X}")
        end = (offset + size + SECTOR - 1) // SECTOR * SECTOR
    check(end == len(gob), "gob: data after the last block")

    used, paths = set(), set()
    for i, (path_crc, size, block) in enumerate(struct.iter_unpack(">3I", gfc[files_at:names_at])):
        record = gfc[names_at + i * NAME_RECORD:names_at + (i + 1) * NAME_RECORD]
        raw, nul, _ = record[:64].partition(b"\0")
        data_crc, timestamp = struct.unpack_from(">2I", record, 64)
        check(nul and zlib.crc32(raw) == path_crc, f"file {i}: path crc32 mismatch")
        path = raw.decode("ascii").replace("\\", "/")
        check(path.startswith("./") and ":" not in path
              and not {"", ".", ".."} & set(path[2:].split("/")), f"file {i}: unsafe path {path!r}")
        path = path[2:]
        check(path.lower() not in paths, f"{path}: duplicate path")
        paths.add(path.lower())
        chunks = []
        while block != END_OF_CHAIN:
            check(block < n_blocks and block not in used, f"{path}: bad block chain at {block}")
            check(not chunks or len(chunks[-1]) == CHUNK, f"{path}: short chunk inside the chain")
            used.add(block)
            frame_size, offset, following = blocks[block]
            chunks.append(read_frame(gob, block, frame_size, offset, adlers[block]))
            block = following
        data = b"".join(chunks)
        check(len(data) == size, f"{path}: {len(data)} bytes, expected {size}")
        check(zlib.crc32(data) == data_crc, f"{path}: contents crc32 mismatch")
        yield path, data, timestamp
    check(len(used) == n_blocks, f"gfc: {n_blocks - len(used)} blocks belong to no file")


def align4(n):
    return (n + 3) & ~3


def parse_igb(data):
    """Parse one IGB file completely; AssetError unless every byte is accounted for.

    Little-endian throughout. Layout after ig_igb.h (PS2, YacaloX-Studios/cnk-decomp):
        5 x {size, count}: refs, structs, objects, static data, types; magic; version
        types, memory pool names, structs, refs, top ref, objects, static data
    Returns {types, pools, structs, refs, top, objects, blocks}: structs are
    (name, parent, [(type, slot, size)]), objects (struct, {slot: bytes}), blocks
    {ref: (type, pool index or -1, bytes)}.
    """
    pos = 0

    def take(size):
        nonlocal pos
        check(pos + size <= len(data), f"truncated at 0x{pos:X}")
        pos += size
        return data[pos - size:pos]

    def words(n, code="I"):
        fmt = f"<{n}{code}"
        return struct.unpack(fmt, take(struct.calcsize(fmt)))

    def name(length):
        # padded to an even length; the pad byte is 0xCD fill
        text, nul, rest = take(length).partition(b"\0")
        check(nul and len(rest) <= 1, f"bad name before 0x{pos:X}")
        return text.decode("ascii")

    def section(label, start, size):
        check(pos - start == size, f"{label}: used {pos - start} of {size} bytes")

    header = words(12)
    check(header[10:] == (IGB_MAGIC, IGB_VERSION), "bad magic or version")
    (refs_size, n_refs, structs_size, n_structs, objects_size, n_objects,
     data_size, n_data, types_size, n_types) = header[:10]

    start = pos
    lengths = [words(3)[0] for _ in range(n_types)]
    types = [name(n) for n in lengths]
    section("types", start, types_size)

    start = pos
    pools_size, _, n_pools = words(3)
    lengths = words(n_pools)
    pools = [name(n) for n in lengths]
    section("pools", start, pools_size)

    start = pos
    heads = [words(6) for _ in range(n_structs)]
    structs = []
    for length, _, _, n_fields, parent, _ in heads:
        struct_name = name(length)
        fields = [words(3, "H") for _ in range(n_fields)]
        check(all(f[0] < n_types for f in fields), f"{struct_name}: bad field type")
        check(parent < n_structs or parent == NO_REF, f"{struct_name}: bad parent")
        structs.append((struct_name, parent, fields))
    section("structs", start, structs_size)

    start = pos
    refs = []
    for i in range(n_refs):
        kind, size, _ = words(3)
        check((kind, size) in ((3, 16), (4, 28)), f"ref {i}: bad kind {kind} or size {size}")
        refs.append((kind, words((size - 12) // 4)))
    section("refs", start, refs_size)
    object_refs = [r[0] for kind, r in refs if kind == 3]
    check(len(object_refs) == n_objects and n_refs - n_objects == n_data, "ref counts do not add up")
    top = words(1)[0]

    def check_ref(value, kind):
        check(value == NO_REF or value < n_refs and refs[value][0] == kind, f"dangling ref {value}")

    check_ref(top, 3)

    start = pos
    objects = []
    for i in range(n_objects):
        struct_id, size = words(2)
        check(struct_id == object_refs[i] and struct_id < n_structs and size >= 8, f"object {i}: bad header")
        body, at, values = take(size - 8), 0, {}
        for type_id, slot, field_size in structs[struct_id][2]:
            if types[type_id] == "igStringMetaField":
                check(at + 4 <= len(body), f"object {i}: truncated string")
                field_size = struct.unpack_from("<I", body, at)[0]
                at += 4
            value = values[slot] = body[at:at + field_size]
            check(len(value) == field_size, f"object {i}: truncated field")
            at += align4(field_size)
            if types[type_id] == "igObjectRefMetaField":
                check_ref(struct.unpack("<I", value)[0], 3)
            elif types[type_id] == "igMemoryRefMetaField":
                check_ref(struct.unpack("<I", value)[0], 4)
        check(at == len(body), f"object {i}: fields use {at} of {len(body)} bytes")
        objects.append((struct_id, values))
    section("objects", start, objects_size)

    start = pos
    blocks = {}
    for i, (kind, ref) in enumerate(refs):
        if kind == 4:
            size, type_id, _, pool = ref
            check(type_id < n_types and (pool < n_pools or pool == NO_REF), f"ref {i}: bad type or pool")
            blocks[i] = (type_id, -1 if pool == NO_REF else pool, take(align4(size))[:size])
    section("static data", start, data_size)
    check(pos == len(data), f"{len(data) - pos} bytes after the static data")
    return dict(types=types, pools=pools, structs=structs, refs=refs, top=top, objects=objects, blocks=blocks)


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("iso", nargs="?", default=os.environ.get("CNK_ISO", DEFAULT_ISO),
                    help="disc image (default: $CNK_ISO or the known local copy)")
    ap.add_argument("--out", type=Path, default=ROOT / "build/assets", help="default: build/assets")
    ap.add_argument("--list", action="store_true", help="list and check, write nothing")
    args = ap.parse_args()

    gfc, gob = read_iso_files(args.iso, ("assets.gfc", "assets.gob"))
    if not args.list:   # the game itself reads the two archives
        write_if_different(str(args.out / "assets.gfc"), gfc)
        write_if_different(str(args.out / "assets.gob"), gob)
    kinds, size, bad_igb = Counter(), 0, []
    for path, data, timestamp in read_archive(gfc, gob):
        if args.list:
            print(f"{len(data):9} {timestamp:10} {path}")
        else:
            write_if_different(str(args.out / path), data)
        ext = path.rsplit(".", 1)[-1].lower()
        kinds[ext] += 1
        size += len(data)
        if ext == "igb":
            try:
                parse_igb(data)
            except AssetError as e:
                bad_igb.append(f"{path}: {e}")
    print(f"{sum(kinds.values())} files, {size} bytes, all checks passed: "
          + ", ".join(f"{n} {ext}" for ext, n in kinds.most_common()))
    print(f"igb: {kinds['igb'] - len(bad_igb)} of {kinds['igb']} parse completely")
    for line in bad_igb:
        print(f"error: {line}", file=sys.stderr)
    return 1 if bad_igb else 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (AssetError, OSError) as e:
        sys.exit(f"error: {e}")
