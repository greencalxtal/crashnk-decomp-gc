"""Self-check of gc_assets.py on synthetic data: run `python3 port/tools/test_gc_assets.py`."""

import struct
import sys
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gc_assets as g  # noqa: E402


def make_archive(files):
    blocks, adlers, entries, names, gob = [], [], b"", b"", b""
    for path, data in files:
        entries += struct.pack(">3I", zlib.crc32(path), len(data), len(blocks))
        names += path.ljust(64, b"\0") + struct.pack(">2I", zlib.crc32(data), 1000)
        chunks = [data[i:i + g.CHUNK] for i in range(0, len(data), g.CHUNK)]
        for i, chunk in enumerate(chunks):
            packed = zlib.compress(chunk)
            body = b"z" + packed if len(packed) < len(chunk) else b"0" + chunk
            frame = b"STBL" + body + b"ENBL"
            following = g.END_OF_CHAIN if i == len(chunks) - 1 else len(blocks) + 1
            blocks.append(struct.pack(">3I", len(frame), len(gob), following))
            adlers.append(struct.pack(">I", zlib.adler32(frame)))
            gob += frame + bytes(-len(frame) % g.SECTOR)
    header = struct.pack(">4I", g.GFC_MAGIC, len(gob), len(blocks), len(files))
    return header + b"".join(blocks + adlers) + entries + names, gob


def make_igb():
    """One igThing {string, short, memory ref} pointing at a 5-byte block."""
    def table(names):
        return b"".join(n + b"\0" + b"\xcd" * ((len(n) + 1) % 2) for n in names)

    def length(n):
        return len(table([n]))

    type_names = [b"igStringMetaField", b"igShortMetaField", b"igMemoryRefMetaField"]
    types = b"".join(struct.pack("<3I", length(n), 1, 0) for n in type_names) + table(type_names)
    pools = struct.pack("<4I", 16 + length(b"Image"), 1, 1, length(b"Image")) + table([b"Image"])
    structs = (struct.pack("<6I", length(b"igThing"), 1, 0, 3, g.NO_REF, 0) + table([b"igThing"])
               + struct.pack("<9H", 0, 2, 4, 1, 3, 2, 2, 4, 4))
    refs = struct.pack("<4I", 3, 16, 0, 0) + struct.pack("<7I", 4, 28, 0, 5, 1, 1, 0)
    body = struct.pack("<I", 3) + b"ab\0\xcd" + struct.pack("<hH", -2, 0xCDCD) + struct.pack("<I", 1)
    objects = struct.pack("<2I", 0, 8 + len(body)) + body
    data = b"hello\xcd\xcd\xcd"
    header = struct.pack("<12I", len(refs), 2, len(structs), 1, len(objects), 1, len(data), 1,
                         len(types), 3, g.IGB_MAGIC, g.IGB_VERSION)
    return header + types + pools + structs + refs + struct.pack("<I", 0) + objects + data


def fails(function, *args):
    try:
        function(*args)
    except g.AssetError:
        return True
    return False


def flip(data, at):
    return data[:at] + bytes([data[at] ^ 1]) + data[at + 1:]


def main():
    noise = bytes(range(256))  # zlib cannot shrink it, so it is stored
    files = [(b".\\a\\big.bin", b"x" * (g.CHUNK + 10)), (b".\\noise.dat", noise)]
    gfc, gob = make_archive(files)
    assert gob.count(b"STBLz") == 1 and gob.count(b"STBL0") == 2

    def read(*archive):
        return list(g.read_archive(*archive))

    assert read(gfc, gob) == [("a/big.bin", files[0][1], 1000), ("noise.dat", noise, 1000)]
    assert fails(read, gfc, gob[:-1])
    assert fails(read, gfc[:-1], gob)
    assert fails(read, gfc, flip(gob, 6))
    names_at = len(gfc) - 2 * g.NAME_RECORD
    # magic, frame size, offset, next block, adler32, path crc, size, first block, path, contents crc
    for at in (3, 19, 23, 27, 55, names_at - 21, names_at - 17, names_at - 13, names_at + 2, names_at + 64):
        assert fails(read, flip(gfc, at), gob), at
    for path in (b".\\..\\up", b"abs", b".\\c:x"):
        assert fails(read, *make_archive([(path, b"data")])), path
    assert fails(read, *make_archive([(b".\\a", b"1"), (b".\\A", b"2")]))

    igb = make_igb()
    parsed = g.parse_igb(igb)
    assert parsed["structs"][0][0] == "igThing" and parsed["pools"] == ["Image"]
    assert parsed["objects"] == [(0, {2: b"ab\0", 3: b"\xfe\xff", 4: b"\1\0\0\0"})]
    assert parsed["blocks"] == {1: (1, 0, b"hello")}
    assert all(fails(g.parse_igb, igb[:n]) for n in range(len(igb)))
    assert fails(g.parse_igb, igb + b"\0")
    assert fails(g.parse_igb, struct.pack(">12I", *struct.unpack("<12I", igb[:48])) + igb[48:])
    print("gc_assets self-check: ok")


if __name__ == "__main__":
    main()
