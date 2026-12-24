"""Self-check of the registration script: `python3 tools/factory/test_unit.py`."""
import sys
import tempfile
from pathlib import Path
from types import SimpleNamespace

import automerge
import unit

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import ai_instr_align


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

name = "auto/tu_001100.cpp"
carved = splits(auto(0x1100, 0x1200))
assert unit.carve(carved, name, 0x1100, 0x1200) == carved
assert unit.carve(carved, name, 0x1100, 0x1180) == splits(auto(0x1100, 0x1180), auto(0x1180, 0x1200))
assert refused(unit.carve, carved, name, 0x1100, 0x1300)
new = unit.register('    Equivalent("auto/a.cpp", src_dir="src/rel"),', name)
assert unit.source_of(new, name) == "src/rel/" + name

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
conf = 'Equivalent("auto/a.cpp", src_dir="src/rel", cflags=x),\nObject(Matching, "auto/b.cpp"),'
assert unit.source_of(conf, "auto/a.cpp") == "src/rel/auto/a.cpp"
assert unit.source_of(conf, "auto/b.cpp") == "src/auto/b.cpp"
assert unit.unit_name("src/rel/auto/a.cpp") == unit.unit_name("rel/auto/a.cpp") == "auto/a.cpp"
assert unit.unit_name("src/rel/a.cpp") == "rel/a.cpp"
paths = unit.commit_paths("src/rel/rel_1100.cpp")
assert paths[0] == "src/rel/rel_1100.cpp" and "configure.py" in paths and "src/rel" not in paths
assert not any(p.startswith("src/rel/rel_") and p != "src/rel/rel_1100.cpp" for p in paths)
assert unit.set_matching(conf, "auto/a.cpp", True).startswith('Object(Matching, "auto/a.cpp", src_dir="src/rel", cflags=x)')

# a lost extern "C" leaves a mangled free function: refused; a mangled member is fine
symbols = {"a": [], "fn_1__Fv": [], "get__3FooFv": []}
funcs = [(n, 8, pct) for n, pct in (("a", 0), ("Foo::get", 0), ("fn_1", 100), ("gone", 0), ("sinit", 100))]
assert unit.not_in_object(funcs, symbols) == ["fn_1", "gone"]
real = unit.run, unit.ROOT
calls = []
unit.build = lambda *flags: True
unit.measure = lambda source: ([("fn_1", 8, 0.0)], 100.0)
unit.audit_equiv.parse_obj = lambda path: symbols
unit.run = lambda cmd, tail=30: calls.append(cmd)
before = unit.CONFIGURE.read_text(), unit.EQUIVALENT.read_text()
assert refused(unit.done, SimpleNamespace(unit="rel/a.cpp", reason=["fn_1=x"], trailer=[]))
assert not calls and before == (unit.CONFIGURE.read_text(), unit.EQUIVALENT.read_text())

with tempfile.TemporaryDirectory() as tmp:
    ai_instr_align.ROOT = Path(tmp)
    build = Path(tmp) / "build/V"
    for p in ("src/auto/a.o", "main_rel/obj/auto/a.o"):
        (build / p).parent.mkdir(parents=True, exist_ok=True)
        (build / p).touch()
    for name in ("auto/a.cpp", "rel/auto/a.cpp", "src/rel/auto/a.cpp", "a"):
        assert ai_instr_align.find_objects(name, "V") == (build / "src/auto/a.o", build / "main_rel/obj/auto/a.o")
def message(fn, *args):
    try:
        fn(*args)
    except SystemExit as e:
        return str(e.code)
    return ""


# two units added, one done: the commit holds only its entry and its carve
unit.run, unit.ROOT = real
with tempfile.TemporaryDirectory() as tmp:
    unit.ROOT = Path(tmp)
    rel_splits = "config/GCNE7D/splits_rel.txt"

    def put(path, text):
        (unit.ROOT / path).parent.mkdir(parents=True, exist_ok=True)
        (unit.ROOT / path).write_text(text)

    base = splits(auto(0x1000, 0x1400))
    conf = 'x = [\n    Equivalent("rel/z.cpp"),\n]\n'
    put("configure.py", conf)
    put(rel_splits, base)
    unit.git("init", "-q")
    unit.git("config", "user.name", "t")
    unit.git("config", "user.email", "t@t")
    unit.git("add", ".")
    unit.git("commit", "-q", "-m", "base")
    a, b = "rel/rel_1100.cpp", "rel/rel_1200.cpp"
    both = unit.carve(unit.carve(base, a, 0x1100, 0x1200), b, 0x1200, 0x1300)
    put(rel_splits, both)
    put("configure.py", unit.register(unit.register(conf, a), b))
    put("src/" + a, "a\n")
    put("src/" + b, "b\n")
    assert unit.commit(a, "src/" + a, "a", [])
    assert unit.git("show", "HEAD:" + rel_splits) == unit.carve(base, a, 0x1100, 0x1200)
    assert unit.git("show", "HEAD:configure.py") == unit.register(conf, a)
    assert unit.git("ls-files", "src").split() == ["src/" + a]
    assert (unit.ROOT / rel_splits).read_text() == both
    assert unit.commit(b, "src/" + b, "b", [])
    assert unit.git("status", "--porcelain") == ""
    assert unit.git("show", "HEAD:" + rel_splits) == both

dol_a = unit.insert(dol, "cri/b.cpp", 0x1100, 0x1200)
dol_ab = unit.insert(dol_a, "cri/d.cpp", 0x1300, 0x1400)
assert unit.own_splits(dol, dol_ab, "cri/b.cpp", False) == dol_a

free = splits(auto(0x1000, 0x1100), auto(0x1200, 0x1400))
assert "free but has no auto/ block" in message(unit.carve, free, "auto/tu_001100.cpp", 0x1100, 0x1200)
assert "overlaps" in message(unit.carve, splits(own(0x1100, 0x1200)), "auto/tu_001150.cpp", 0x1150, 0x1250)
assert "rel_1100.cpp's .text" in message(unit.carve, splits(own(0x1100, 0x1200)), "auto/tu_001150.cpp", 0x1150, 0x1250)
print("ok")
