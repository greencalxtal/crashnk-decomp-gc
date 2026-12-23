"""Self-check of the registration script: `python3 tools/factory/test_unit.py`."""
import automerge
import unit


def splits(*units):
    return automerge.format_splits("Sections:\n\t.text       type:code", dict(units))


auto = automerge.auto_block
own = lambda a, z: ("rel/rel_1100.cpp", auto(a, z)[1])


def refused(fn, *args):
    try:
        fn(*args)
    except SystemExit:
        return True
    return False


assert unit.carve(splits(auto(0x1000, 0x1400)), "rel/rel_1100.cpp", 0x1100, 0x1200) == splits(
    auto(0x1000, 0x1100), own(0x1100, 0x1200), auto(0x1200, 0x1400))
assert unit.carve(splits(auto(0x1100, 0x1200)), "rel/rel_1100.cpp", 0x1100, 0x1200) == splits(own(0x1100, 0x1200))
assert refused(unit.carve, splits(auto(0x1000, 0x1180)), "rel/rel_1100.cpp", 0x1100, 0x1200)

dol = "Sections:\n\t.text  type:code\n\ncri/a.cpp:\n\t.text       start:0x00001000 end:0x00001100\n\n" \
      "cri/c.cpp:\n\t.text       start:0x00001200 end:0x00001300\n"
assert unit.insert(dol, "cri/b.cpp", 0x1100, 0x1200).index("cri/b") < unit.insert(dol, "cri/b.cpp", 0x1100, 0x1200).index("cri/c")
assert refused(unit.insert, dol, "cri/b.cpp", 0x10F0, 0x1200)

conf = 'x = [\n    Equivalent("cri/a.cpp"),\n    Object(Matching, "rel/z.cpp"),\n]'
new = unit.register(conf, "cri/b.cpp")
assert new.split("\n")[2] == '    Equivalent("cri/b.cpp"),' and unit.register(new, "cri/b.cpp") == new
assert 'Object(Matching, "cri/b.cpp")' in unit.set_matching(new, "cri/b.cpp", True)
assert unit.set_matching(unit.set_matching(new, "cri/b.cpp", True), "cri/b.cpp", False) == new

table = "| Unit |\n| `rel/a.cpp` | `f` | 8 | 1.0 | old |\n| `rel/a.cpp` | `g` | 8 | 2.0 | old |\n"
assert unit.rows(table, "rel/a.cpp", [("f", 8, 50.0), ("g", 8, 100.0), ("h", 4, 9.0)], {"f": "new", "h": r"a \1"}) == (
    "| Unit |\n| `rel/a.cpp` | `f` | 8 | 50.0 | new |\n| `rel/a.cpp` | `h` | 4 | 9.0 | a \\1 |\n")
print("ok")
