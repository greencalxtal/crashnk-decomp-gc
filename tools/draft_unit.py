#!/usr/bin/env python3
"""Write m2c first drafts for every function of a unit.

    python3 tools/draft_unit.py <unit> [--context FILE ...] [-- m2c args]

<unit> is an objdiff unit name or a unique suffix of one, e.g. `rel_a6348`,
`main_rel/auto_00_0013B304_text`. Run `ninja` first: the input is dtk's
disassembly under build/<version>/.

Output goes to build/<version>/draft/<unit>.c (gitignored: drafts are derived
from the game code), next to <unit>.ctx.c (the context m2c was given).

- Context: tools/decompctx.py over the unit's source (if it has one) and over
  every --context file, preprocessed and reduced to C, because m2c cannot
  parse C++. Declarations that do not survive the reduction are listed at the
  top of <unit>.ctx.c.
- Data: every .rodata/.data object the unit references but another unit owns is
  passed to m2c too, so float constants and switch jump tables resolve.

Tools come from scripts/fetch_tools.sh.
"""

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
M2C_DIR = ROOT / "build/tools/m2c"
PYTHON = ROOT / "build/tools/venv/bin/python"
TARGET = "ppc-mwcc-c++"

sys.path.insert(0, str(M2C_DIR))


# ---------------------------------------------------------------- unit lookup

def find_unit(query):
    units = json.loads((ROOT / "objdiff.json").read_text())["units"]
    query = re.sub(r"\.(c|cpp|cp|s|o)$", "", query.removeprefix("src/"))
    exact = [u for u in units if u["name"] == query]
    found = exact or [u for u in units if u["name"].endswith("/" + query)]
    if len(found) != 1:
        names = ", ".join(u["name"] for u in found[:10])
        raise SystemExit(f"{len(found)} units match {query!r} {names}")
    return found[0]


def asm_path(unit):
    target = unit["target_path"]
    if "/obj/" not in target:
        raise SystemExit(f"no disassembly for {unit['name']} ({target})")
    path = ROOT / Path(target.replace("/obj/", "/asm/", 1)).with_suffix(".s")
    if not path.is_file():
        raise SystemExit(f"{path} not found; run ninja")
    return path


# ----------------------------------------------------------------------- data

OBJ_RE = re.compile(r"^\.obj (\S+?),.*?$.*?^\.endobj \1$", re.M | re.S)
SECTION_RE = re.compile(r"^(\.rodata|\.data|\.bss|\.sdata2?|\.sbss2?|\.text)\b|"
                        r"^\.section (\S+?),", re.M)


def data_objects(asm_dir):
    """name -> (section, block) for every initialised data object of a module."""
    objects = {}
    for path in asm_dir.rglob("*.s"):
        text = path.read_text()
        if ".obj " not in text:
            continue
        sections = [(m.start(), m[1] or m[2]) for m in SECTION_RE.finditer(text)]
        for m in OBJ_RE.finditer(text):
            section = next((s for at, s in reversed(sections) if at < m.start()), "")
            if section in (".rodata", ".data", ".sdata", ".sdata2"):
                objects[m[1]] = (section, m[0])
    return objects


def external_data(text, asm_dir):
    objects = data_objects(asm_dir)
    local = {m[1] for m in OBJ_RE.finditer(text)}
    wanted = sorted(set(re.findall(r"[A-Za-z_][\w$]*", text)) & set(objects) - local)
    return [objects[name] for name in wanted]


def label_jump_targets(code, blocks):
    """Turn `fn+0x54` jump table entries into local labels m2c understands."""
    starts = {}
    for m in re.finditer(r"^\.fn (\S+?),.*\n(?:.*\n)*?/\* ([0-9A-F]{8}) ", code, re.M):
        starts[m[1]] = int(m[2], 16)
    wanted = set()

    def relabel(m):
        if m[1] not in starts:
            return m[0]
        address = starts[m[1]] + int(m[2], 16)
        wanted.add(f"{address:08X}")
        return f".L_{address:08X}"

    blocks = [(s, re.sub(r"\b([A-Za-z_][\w$]*)\+0x([0-9A-F]+)\b", relabel, b))
              for s, b in blocks]
    out = []
    labels = set(re.findall(r"^(\.L_[0-9A-F]{8}):", code, re.M))
    for line in code.splitlines():
        m = re.match(r"/\* ([0-9A-F]{8}) ", line)
        if m and m[1] in wanted and f".L_{m[1]}" not in labels:
            out.append(f".L_{m[1]}:")
        out.append(line)
    return "\n".join(out) + "\n", blocks


def data_asm(blocks):
    out = []
    for section in sorted({s for s, _ in blocks}):
        out.append(section)
        out += [block for s, block in blocks if s == section]
    return "\n".join(out) + "\n"


# -------------------------------------------------------------------- context

def top_level(text):
    """Split C/C++ into top-level declarations and function definitions."""
    chunks, depth, start, i = [], 0, 0, 0
    while i < len(text):
        c = text[i]
        if c in "\"'":
            i += 1
            while i < len(text) and text[i] != c:
                i += 2 if text[i] == "\\" else 1
        elif c in "{(":
            depth += 1
        elif c == ")":
            depth -= 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                head = text[start:i].split("{", 1)[0]
                # A body ends the chunk unless a `;` has to follow.
                if "(" in head and "=" not in head and not head.lstrip().startswith("typedef"):
                    chunks.append(text[start:i + 1])
                    start = i + 1
                elif re.match(r'\s*(extern\s*"C"|namespace\b)', head):
                    chunks.append(text[start:i + 1])
                    start = i + 1
        elif c == ";" and depth == 0:
            chunks.append(text[start:i + 1])
            start = i + 1
        i += 1
    return [c.strip() for c in chunks if c.strip(" \t\n;")]


AGGREGATE_RE = re.compile(
    r"^(typedef\s+)?(struct|class|union)\s+(\w+)\s*(?::\s*([^{;]+?))?\s*\{(.*)\}\s*([^{}]*);$",
    re.S)


def aggregate_to_c(match):
    typedef, kind, name, bases, body, tail = match.groups()
    kind = "union" if kind == "union" else "struct"
    members = []
    for i, base in enumerate(b for b in (bases or "").split(",") if b.strip()):
        members.append(f"{base.split()[-1]} base{i};")
    has_vtable = bool(bases)
    nested = []
    body = re.sub(r"\b(public|private|protected)\s*:", "", body)
    for member in top_level(body):
        if re.match(r"virtual\b", member):
            if not has_vtable:
                members.append("void *vtable;")
                has_vtable = True
            continue
        if re.match(r"(static|friend|typedef|using|template)\b", member):
            continue
        inner = AGGREGATE_RE.match(member)
        if inner:
            nested += aggregate_to_c(inner)
            if inner[6].strip():
                members.append(f"{inner[3]} {inner[6].strip()};")
            continue
        if "(" in member and not re.search(r"\(\s*\*", member):
            continue  # method, constructor or destructor
        members.append(member)
    body = "\n    ".join(members)
    definition = f"{kind} {name} {{\n    {body}\n}}" if members else f"{kind} {name}"
    forward = f"typedef {kind} {name} {name};"
    if typedef:
        return nested + [forward, f"{definition};" if members else "",
                         f"typedef {kind} {name} {tail.strip()};" if tail.strip() != name else ""]
    return nested + [forward, f"{definition} {tail.strip()};" if members or tail.strip() else ""]


def chunk_to_c(chunk):
    """C equivalents (possibly several, possibly none) of one C++ chunk."""
    block = re.match(r'^(?:extern\s*"C"|namespace\s*\w*)\s*\{(.*)\}$', chunk, re.S)
    if block:
        return [c for inner in top_level(block[1]) for c in chunk_to_c(inner)]
    linkage = re.match(r'^extern\s*"C"\s*', chunk)
    if linkage:
        chunk = chunk[linkage.end():]
        if "(" not in chunk and not chunk.startswith(("extern", "typedef")):
            chunk = "extern " + chunk
    chunk = re.sub(r"\b(inline|__inline__)\b\s*", "", chunk)
    forward = re.match(r"^(struct|class|union)\s+(\w+)\s*;$", chunk)
    if forward:
        kind = "union" if forward[1] == "union" else "struct"
        return [f"typedef {kind} {forward[2]} {forward[2]};"]
    aggregate = AGGREGATE_RE.match(chunk)
    if aggregate:
        return aggregate_to_c(aggregate)
    if chunk.endswith("}"):  # function definition -> prototype
        head = chunk.split("{", 1)[0].strip()
        if "::" in head:
            return []
        chunk = re.sub(r"^static\s+", "", head) + ";"
    if chunk.startswith("_Static_assert"):
        return []
    if "(" in chunk and "=" not in chunk:  # C++ reference parameters
        chunk = re.sub(r"(\w)\s*&(?!&)", r"\1 *", chunk)
    return [chunk]


def reduce_to_c(source):
    """Keep what m2c's C parser accepts; return (accepted, rejected)."""
    from m2c_pycparser.c_parser import CParser

    accepted, rejected, seen = [], [], set()
    parser = CParser()
    for chunk in top_level(source):
        for decl in chunk_to_c(chunk):
            if not decl or decl in seen:
                continue
            seen.add(decl)
            try:
                parser.parse("\n".join(accepted + [decl]))
            except Exception:
                rejected.append(" ".join(decl.split())[:100])
            else:
                accepted.append(decl)
    return accepted, rejected


def build_context(sources, out_path):
    """Write the reduced context to out_path; return the rejected count."""
    expanded = []
    raw = out_path.with_suffix(".cpp")
    for source in sources:
        subprocess.run(
            [sys.executable, "tools/decompctx.py", str(source),
             "-o", str(raw.relative_to(ROOT)), "-I", "include"],
            cwd=ROOT, check=True, stdout=subprocess.DEVNULL)
        expanded.append(raw.read_text())
    # decompctx has already inlined the includes: this only expands macros.
    text = subprocess.run(
        ["cpp", "-P", "-nostdinc", "-w", "-"], input="\n".join(expanded),
        capture_output=True, text=True, check=True).stdout
    raw.unlink()
    accepted, rejected = reduce_to_c(text)
    header = "".join(f"// dropped: {r.replace(chr(92), '/')}\n" for r in rejected)
    out_path.write_text(header + "\n".join(accepted) + "\n")
    return len(rejected)


# ------------------------------------------------------------------------ m2c

def run_m2c(inputs, context, extra):
    cmd = [str(PYTHON), str(M2C_DIR / "m2c.py"), "-t", TARGET, *extra]
    if context:
        cmd += ["--context", str(context), "--no-cache"]
    return subprocess.run(cmd + [str(p) for p in inputs],
                          capture_output=True, text=True)


def drafted(output, name):
    return "Decompilation failure" not in output and bool(
        re.search(rf"^\S.*\b{re.escape(name)}\(", output, re.M))


def main():
    argv, extra = sys.argv[1:], []
    if "--" in argv:
        at = argv.index("--")
        argv, extra = argv[:at], argv[at + 1:]
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("unit")
    ap.add_argument("--context", action="append", default=[], type=Path,
                    help="extra C/C++ file or header for the context")
    args = ap.parse_args(argv)
    if not (M2C_DIR / "m2c.py").is_file() or not PYTHON.is_file():
        raise SystemExit("m2c is not installed; run scripts/fetch_tools.sh")

    unit = find_unit(args.unit)
    asm = asm_path(unit)
    parts = asm.relative_to(ROOT).parts  # build/<version>/[<module>/]asm/...
    asm_dir = ROOT.joinpath(*parts[:parts.index("asm") + 1])
    out = ROOT.joinpath(*parts[:2], "draft", unit["name"] + ".c")
    out.parent.mkdir(parents=True, exist_ok=True)

    code = asm.read_text()
    functions = re.findall(r"^\.fn (\S+?),", code, re.M)
    if not functions:
        raise SystemExit(f"no functions in {asm}")
    code, blocks = label_jump_targets(code, external_data(code, asm_dir))
    work_asm = out.with_suffix(".s")
    work_data = out.with_suffix(".data.s")
    work_asm.write_text(code)
    work_data.write_text(data_asm(blocks))
    inputs = [work_asm, work_data]

    sources = [p.resolve() for p in args.context]
    source = unit.get("metadata", {}).get("source_path")
    if source and (ROOT / source).is_file():
        sources.insert(0, ROOT / source)
    context, dropped = None, 0
    if sources:
        context = out.with_suffix(".ctx.c")
        dropped = build_context(sources, context)

    result = run_m2c(inputs, context, extra)
    output = result.stdout
    missing = [f for f in functions
               if not re.search(rf"^(\S.*\b|Decompilation failure in function ){re.escape(f)}\b",
                                output, re.M)]
    if missing:
        # One bad function (or context entry) took the whole run down:
        # redo them one by one so the rest still get drafts.
        pieces = []
        for name in functions:
            one = run_m2c(inputs, context, [*extra, "-f", name])
            pieces.append(one.stdout if one.stdout.strip() else
                          f"/*\nDecompilation failure in function {name}:\n\n"
                          f"{one.stderr.strip()[-1500:]}\n*/\n")
        output = "\n".join(pieces)

    failed = re.findall(r"^Decompilation failure in function (\S+?):", output, re.M)
    out.write_text(output)
    work_asm.unlink()
    work_data.unlink()

    print(f"{unit['name']}: {len(functions) - len(failed)}/{len(functions)} "
          f"functions drafted -> {out.relative_to(ROOT)}")
    if context:
        print(f"  context: {context.relative_to(ROOT)} ({dropped} declarations dropped)")
    if failed:
        print(f"  failed: {', '.join(failed[:20])}{' ...' if len(failed) > 20 else ''}")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
