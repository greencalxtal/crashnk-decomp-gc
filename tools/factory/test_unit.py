"""Self-check of the registration script: `python3 tools/factory/test_unit.py`."""
import contextlib
import io
import json
import subprocess
import sys
import tempfile
from pathlib import Path
from types import SimpleNamespace

import automerge
import unit

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import ai_instr_align
import carve_rel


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
conf2 = "\n".join(f'    Equivalent("cri/cri_{a}.cpp"),' for a in ("100", "300", "200"))
assert [l[-10:-6] for l in unit.register(conf2, "cri/cri_250.cpp").split("\n")] == ["100.", "300.", "200.", "250."]
assert [l[-10:-6] for l in unit.register(conf2, "cri/cri_150.cpp").split("\n")] == ["100.", "150.", "300.", "200."]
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
real_diffcheck, real_reason = unit.diffcheck, unit.measured_reason
unit.show = lambda cmd, tail=40: None  # the temporary roots below have no tools/audit_equiv.py
calls = []
unit.build = lambda *flags: True
unit.measure = lambda source: ([("fn_1", 8, 0.0)], 100.0)
unit.audit_equiv.parse_obj = lambda path: symbols
unit.run = lambda cmd, tail=30: calls.append(cmd)
before = unit.CONFIGURE.read_text(), unit.EQUIVALENT.read_text()
assert refused(unit.done, SimpleNamespace(units=["rel/a.cpp"], reason=["fn_1=x"], diff_ok=[], trailer=[]))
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

# add takes several ranges and writes nothing if one is bad; done takes several units:
# the bad ones are refused, the others committed, and only a unit that breaks the link loses Matching
with tempfile.TemporaryDirectory() as tmp:
    unit.ROOT = Path(tmp)
    unit.CONFIGURE, unit.EQUIVALENT = unit.ROOT / "configure.py", unit.ROOT / "docs/EQUIVALENT.md"
    put(rel_splits, base)
    put("configure.py", conf)
    put("docs/EQUIVALENT.md", "| Unit |\n")
    unit.git("init", "-q")
    unit.git("config", "user.name", "t")
    unit.git("config", "user.email", "t@t")
    unit.git("add", ".")
    unit.git("commit", "-q", "-m", "base")
    unit.run = lambda cmd, tail=30: cmd[0] == "ninja" or real[0](cmd, tail)
    assert refused(unit.add, SimpleNamespace(dir="rel", ranges=["0x1000", "0x1100", "0x1080", "0x1200"]))
    assert unit.git("status", "--porcelain") == ""
    unit.add(SimpleNamespace(dir="rel", ranges=["0x1000", "0x1100", "0x1100", "0x1200", "0x1200", "0x1300", "0x1300", "0x1400"]))
    good, bad_link, no_reason, equal = names = [f"rel/rel_{a}.cpp" for a in ("1000", "1100", "1200", "1300")]
    scores = {good: 100.0, bad_link: 100.0, no_reason: 50.0, equal: 50.0}
    unit.measure = lambda source: ([(f"fn_{source[-8:-4]}", 8, scores[source.removeprefix("src/")])], 100.0)
    unit.audit_equiv.parse_obj = lambda path: {f"fn_{a}": [] for a in ("1000", "1100", "1200", "1300")}
    unit.build = lambda *flags: f'Matching, "{bad_link}"' not in unit.CONFIGURE.read_text()
    unit.diffcheck = lambda units: {}
    left = message(unit.done, SimpleNamespace(units=names, reason=["fn_1300=why"], diff_ok=[], trailer=[]))
    assert "fn_1200" in left and "fn_1100" not in left
    head = unit.git("show", "HEAD:configure.py")
    assert f'Object(Matching, "{good}")' in head and f'Equivalent("{bad_link}")' in head
    assert f'Equivalent("{equal}")' in head and no_reason not in head
    assert unit.git("rev-list", "--count", "HEAD").strip() == "4"
    assert unit.git("show", "HEAD:docs/EQUIVALENT.md") == f"| Unit |\n| `{equal}` | `fn_1300` | 8 | 50.0 | why |\n"

# a commit that fails is reported after the others are committed; a unit already committed is not a failure
with tempfile.TemporaryDirectory() as tmp:
    unit.ROOT = Path(tmp)
    unit.CONFIGURE, unit.EQUIVALENT = unit.ROOT / "configure.py", unit.ROOT / "docs/EQUIVALENT.md"
    put(rel_splits, base)
    put("configure.py", conf)
    put("docs/EQUIVALENT.md", "| Unit |\n")
    unit.git("init", "-q")
    unit.git("config", "user.name", "t")
    unit.git("config", "user.email", "t@t")
    unit.git("add", ".")
    unit.git("commit", "-q", "-m", "base")
    unit.run = lambda cmd, tail=30: cmd[0] == "ninja" or real[0](cmd, tail)
    unit.add(SimpleNamespace(dir="rel", ranges=["0x1000", "0x1100", "0x1100", "0x1200", "0x1200", "0x1300"]))
    first, failing, last = names = [f"rel/rel_{a}.cpp" for a in ("1000", "1100", "1200")]
    unit.measure = lambda source: ([(f"fn_{source[-8:-4]}", 8, 100.0)], 100.0)
    unit.audit_equiv.parse_obj = lambda path: {f"fn_{a}": [] for a in ("1000", "1100", "1200")}
    unit.build = lambda *flags: True
    unit.diffcheck = lambda units: {}
    real_commit = unit.commit
    unit.commit = lambda u, source, msg, trailers: u != failing and real_commit(u, source, msg, trailers)
    left = message(unit.done, SimpleNamespace(units=names, reason=[], diff_ok=[], trailer=[]))
    assert failing in left and first not in left and last not in left
    assert unit.git("rev-list", "--count", "HEAD").strip() == "3"
    assert f'Object(Matching, "{last}")' in unit.git("show", "HEAD:configure.py")
    # the same unit again: nothing new to commit, so it is not a failure and no commit is claimed
    assert real_commit(first, "src/" + first, "again", []) == "unchanged"
    assert unit.git("rev-list", "--count", "HEAD").strip() == "3"
    unit.commit = real_commit
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        assert message(unit.done, SimpleNamespace(units=[first], reason=[], diff_ok=[], trailer=[])) == ""
    assert "nothing new to commit for " + first in out.getvalue() and "committed main" not in out.getvalue()
    assert unit.git("rev-list", "--count", "HEAD").strip() == "3"
    # the Equivalent fallback build fails too: nothing is committed
    builds = iter([True])
    unit.build = lambda *flags: next(builds, False)
    assert "nothing committed" in message(unit.done, SimpleNamespace(units=[failing], reason=[], diff_ok=[], trailer=[]))
    assert unit.git("rev-list", "--count", "HEAD").strip() == "3"

# a DIFF keeps its unit out unless that function is waived, with the text in its row; untestable does not
with tempfile.TemporaryDirectory() as tmp:
    unit.ROOT = Path(tmp)
    unit.CONFIGURE, unit.EQUIVALENT = unit.ROOT / "configure.py", unit.ROOT / "docs/EQUIVALENT.md"
    put(rel_splits, base)
    put("configure.py", conf)
    put("docs/EQUIVALENT.md", "| Unit |\n")
    results = Path(tmp) / "results.json"
    put("tools/diffcheck/run.py", "import shutil, sys\nshutil.copy('results.json', sys.argv[sys.argv.index('--json') + 1])\n")
    unit.git("init", "-q")
    unit.git("config", "user.name", "t")
    unit.git("config", "user.email", "t@t")
    unit.git("add", ".")
    unit.git("commit", "-q", "-m", "base")
    unit.run = lambda cmd, tail=30: cmd[0] == "ninja" or real[0](cmd, tail)
    unit.add(SimpleNamespace(dir="rel", ranges=["0x1000", "0x1100", "0x1100", "0x1200"]))
    bad, fine = names = [f"rel/rel_{a}.cpp" for a in ("1000", "1100")]
    unit.measure = lambda source: ([(f"fn_{source[-8:-4]}", 8, 50.0)], 100.0)
    unit.audit_equiv.parse_obj = lambda path: {f"fn_{a}": [] for a in ("1000", "1100")}
    unit.build = lambda *flags: True
    unit.diffcheck = real_diffcheck
    unit.show = lambda cmd, tail=40: cmd[1] == "tools/diffcheck/run.py" and real[0](cmd)
    unit.commit = real_commit
    results.write_text(json.dumps([{"unit": bad, "function": "fn_1000", "state": "different"},
                                   {"unit": fine, "function": "fn_1100", "state": "untestable"}]))

    def done(*diff_ok):
        return message(unit.done, SimpleNamespace(units=names, reason=["fn_1000=r", "fn_1100=r"],
                                                  diff_ok=list(diff_ok), trailer=[]))

    assert "needs fn=explanation" in done("fn_1000=")
    left = done("fn_1100=not the one that differs")
    assert bad in left and "fn_1000" in left and fine not in left
    assert bad not in unit.git("show", "HEAD:docs/EQUIVALENT.md") + unit.git("show", "HEAD:configure.py")
    assert f"| `{fine}` | `fn_1100` | 8 | 50.0 | r |\n" in unit.git("show", "HEAD:docs/EQUIVALENT.md")
    assert done("fn_1000=stub order") == ""
    assert "| 50.0 | r; diffcheck DIFF is a harness artefact: stub order |" in unit.git("show", "HEAD:docs/EQUIVALENT.md")
    # without --reason: a proven function gets the measured one, an untestable or much shorter one is refused
    results.write_text(json.dumps([{"unit": bad, "function": "fn_1000", "state": "same"},
                                   {"unit": fine, "function": "fn_1100", "state": "untestable", "reason": "segv"}]))
    unit.measured_reason = lambda source, name: "measured"
    left = message(unit.done, SimpleNamespace(units=names, reason=[], diff_ok=[], trailer=[]))
    assert "fn_1100 (8 B, 50.0 %): segv" in left and bad not in left
    assert f"| `{bad}` | `fn_1000` | 8 | 50.0 | measured |\n" in unit.git("show", "HEAD:docs/EQUIVALENT.md")
    unit.measured_reason = lambda source, name: None
    assert "shorter" in message(unit.done, SimpleNamespace(units=[bad], reason=[], diff_ok=[], trailer=[]))
    # a diffcheck that dies without results commits nothing
    put("tools/diffcheck/run.py", "raise SystemExit('boom')\n")
    head = unit.git("rev-parse", "HEAD")
    assert "did not finish" in done()
    assert unit.git("rev-parse", "HEAD") == head

# the measured reason counts the instructions, and is withheld when the C is much shorter
def instr(*ops):
    return [ai_instr_align.Instruction(i * 4, "", op, "r3, r4", "") for i, op in enumerate(ops)]
unit.align.find_objects = lambda source, version: ("ours", "retail")
code = {"ours": instr("lwz", "add", "blr"), "retail": instr("lwz", "sub", "blr")}
unit.align.disassemble = lambda obj, name: code[obj]
assert real_reason("s", "f") == "measured: 2 of 3 retail instructions equal, 1 in opcode; diffcheck same"
code["retail"] = instr(*["lwz"] * 9)
assert real_reason("s", "f") is None

import card
# the card has the add command and the declarations a worker would search for
with tempfile.TemporaryDirectory() as tmp:
    card.MAIN_CHECKOUT = Path(tmp)
    for path, text in (
            ("config/GCNE7D/splits.txt", "ig/a.cpp:\n\t.text       start:0x80000100 end:0x80000200\n\n"
                                         "cri/b.cpp:\n\t.text       start:0x80000300 end:0x80000400\n"),
            ("config/GCNE7D/symbols.txt", "lbl_new = .sdata2:0x80001000; // type:object size:0x4\n"),
            ("build/GCNE7D/asm/a.s", ".obj lbl_new, global\n\t.float 0.5\n.endobj lbl_new\n"),
            ("src/ig/a.cpp", 'extern "C" void* lbl_a, *lbl_b;\nextern "C" int callee(int x) {\n}\nUSE(lbl_macro)\n')):
        (Path(tmp) / path).parent.mkdir(parents=True, exist_ok=True)
        (Path(tmp) / path).write_text(text)
    subprocess.run("git init -q && git add src", shell=True, cwd=tmp, check=True)
    todo = [{"name": n, "addr": a, "size": 0x10, "unit": ""} for n, a in
            (("f", 0x80000200), ("g", 0x80000210), ("h", 0x80000400))]
    assert card.add_command(todo, "dol", 0) == ["python3 tools/factory/unit.py add ig 0x80000200 0x80000220",
                                                "python3 tools/factory/unit.py add cri 0x80000400 0x80000410"]
    rel = [dict(f, addr=f["addr"] - 0x80000000 + 0xF0, unit=u) for f, u in zip(todo, "xyy")]
    assert card.add_command(rel, "rel", 0xF0) == [
        "python3 tools/factory/unit.py add auto 0x200 0x210 0x210 0x220 0x400 0x410"]
    asm = "f:\n\tbl callee\n\tbl _savegpr_27\n\tlfs f1, lbl_new@sda21(r0)\n\tlis r3, lbl_a@ha\n" \
          "\tlwz r3, lbl_b+0x4@l(r3)\n\tlis r4, lbl_macro@ha\n"
    assert card.symbol_lines(asm, todo) == (
        ["int callee(int x);", "extern void * lbl_a;", "extern void *lbl_b;"],
        ["lbl_macro  // used in src/ig/a.cpp", "lbl_new  // .sdata2 0x4, .float 0.5"])

# the card shows the C of a solved function with the same instructions
with tempfile.TemporaryDirectory() as tmp:
    card.MAIN_CHECKOUT = Path(tmp)
    body = "/* 0 */\tlwz r3, lbl_{0}@sda21(r0)\n.L_{0}:\n/* 4 */\tbl fn_{0}\n"
    for path, text in (("build/GCNE7D/asm/a.s", "".join(f".fn {n}, global\n{b}.endfn {n}\n" for n, b in (
            ("todo", body.format("80001000")), ("solved", body.format("80002000")), ("other", "\tblr\n")))),
            ("src/ig/a.cpp", "int solved(void) {\n    return g();\n}\nint other() {\n}\n")):
        (Path(tmp) / path).parent.mkdir(parents=True, exist_ok=True)
        (Path(tmp) / path).write_text(text)
    card.pending_functions = lambda: [{"name": "todo", "unit": "", "pending": True}] + [
        {"name": n, "unit": "ig/a.cpp", "pending": False} for n in ("other", "solved")]
    assert card.similar([{"name": "todo"}]) == [
        "- `todo`: same instructions, other symbols as `solved` (src/ig/a.cpp)",
        "```", "int solved(void) {\n    return g();\n}", "```"]

dol_a = unit.insert(dol, "cri/b.cpp", 0x1100, 0x1200)
dol_ab = unit.insert(dol_a, "cri/d.cpp", 0x1300, 0x1400)
assert unit.own_splits(dol, dol_ab, "cri/b.cpp", False) == dol_a

# a new unit with only an .init range (sdk/os/__start.c) is placed by its address, not by a .text range
init = "sdk/os/__start.c:\n\t.init       start:0x00001150 end:0x00001180\n"
init_at = "Sections:\n\t.text  type:code\n\ncri/a.cpp:\n\t.text       start:0x00001000 end:0x00001100\n\n" \
          "sdk/os/__start.c:\n\t.init       start:0x00001150 end:0x00001180\n\n" \
          "cri/c.cpp:\n\t.text       start:0x00001200 end:0x00001300\n"
assert unit.own_splits(dol, dol + "\n" + init, "sdk/os/__start.c", False) == init_at
late = "sdk/os/__start.c:\n\t.init       start:0x00002000 end:0x00002030\n"
assert unit.own_splits(dol, dol + "\n" + late, "sdk/os/__start.c", False).endswith(
    "cri/c.cpp:\n\t.text       start:0x00001200 end:0x00001300\n\n" + late)
assert "already" in message(unit.insert_block, dol + "\n" + init, "sdk/os/__start.c", [init.split("\n")[1]])

free = splits(auto(0x1000, 0x1100), auto(0x1200, 0x1400))
assert "free but has no auto/ block" in message(unit.carve, free, "auto/tu_001100.cpp", 0x1100, 0x1200)
assert "overlaps" in message(unit.carve, splits(own(0x1100, 0x1200)), "auto/tu_001150.cpp", 0x1150, 0x1250)
assert "rel_1100.cpp's .text" in message(unit.carve, splits(own(0x1100, 0x1200)), "auto/tu_001150.cpp", 0x1150, 0x1250)

# the twin adoption reads the splits here: touching pieces are one range, a carved auto unit is hand-owned
with tempfile.TemporaryDirectory() as tmp:
    carve_rel.ROOT, path = Path(tmp), Path(tmp) / "splits.txt"
    (Path(tmp) / "src/rel/auto").mkdir(parents=True)
    (Path(tmp) / "src/rel/auto/tu_001100.cpp").touch()
    two = ("ig/a.cpp", auto(0x1000, 0x1080)[1] + auto(0x1080, 0x1100)[1])
    path.write_text(splits(two, auto(0x1100, 0x1200), auto(0x1200, 0x1300)))
    _, hand, free = carve_rel.parse_splits(path)
    assert hand == {"ig/a.cpp": {".text": (0x1000, 0x1100)}, "auto/tu_001100.cpp": {".text": (0x1100, 0x1200)}}
    assert list(free) == ["auto/tu_001200.cpp"]
    path.write_text(splits(("ig/a.cpp", auto(0x1000, 0x1080)[1] + auto(0x1090, 0x1100)[1])))
    assert refused(carve_rel.parse_splits, path)
print("ok")
