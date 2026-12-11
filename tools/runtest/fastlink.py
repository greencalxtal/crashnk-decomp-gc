#!/usr/bin/env python3
"""Build main.dol and main_rel.rel for a runtime test, with a fast REL link.

`mwld GC/2.7` takes 20+ minutes on the ~7,100 REL objects (two passes: the
.preplf and the .plf).  Here the REL objects are first merged with GNU
`ld -r` in the same order (under a second), and mwld then links that single
object with the module's own ldscript (FORCEACTIVE, -m _prolog,
-strip_partial) in well under a second.  With the matching configuration the
result equals retail main.rel except for one extra null word at the end of
.dtors (GNU ld keeps the terminators of the inputs), which changes nothing
at runtime.  It is meant for --non-matching test builds only; the normal
build keeps the ninja link and its hash check.

    tools/runtest/fastlink.py            # after configure.py [--non-matching ...]

The DOL is linked by ninja as usual (about 10 s).  Everything is written to
build/GCNE7D/fastlink/ (main.dol, main.elf, main_rel/main_rel.{plf,rel}),
the input of tools/runtest/run.py --build.
"""

import re
import shutil
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent.parent
B = "build/GCNE7D"
PLF = B + "/main_rel/main_rel.plf"
FAST = B + "/fastlink"

LD_SCRIPT = """\
SECTIONS
{
  .dtk_pad1 0 : { *(.dtk_pad1) }
  .dtk_pad2 0 : { *(.dtk_pad2) }
  .text 0 : { *(.init) *(.text) }
  .ctors 0 : { *(.ctors) }
  .dtors 0 : { *(.dtors) }
  .rodata 0 : { *(.rodata) }
  .data 0 : { *(.data) *(extabindex) *(extab) }
  .bss 0 : { *(.bss) }
  /DISCARD/ : { *(.comment) *(.note.split) *(.mwcats*) }
}
"""


def plf_inputs(build_ninja):
    """Explicit inputs of the main_rel.plf link statement, in order."""
    text = Path(build_ninja).read_text()
    i = text.index("build %s: link" % PLF)
    j = text.index("\n\n", i)
    stmt = text[i:j].replace("$\n", " ")
    head = stmt.split("|", 1)[0]
    objs = head.split(": link", 1)[1].split()
    vars_ = dict(re.findall(r"^\s+(\w+) = (.*)$", text[i:j], re.M))
    return objs, vars_


def run(cmd, **kw):
    r = subprocess.run(cmd, cwd=REPO, capture_output=True, text=True, **kw)
    if r.returncode != 0:
        sys.stderr.write(r.stdout[-4000:] + r.stderr[-4000:])
        raise SystemExit("fastlink: failed: %s" % " ".join(cmd[:4]))
    return r


def main():
    # A changed splits/config file regenerates build.ninja through the dtk
    # split; the link inputs are only known after that.
    run(["ninja", "build.ninja"])
    objs, vars_ = plf_inputs(REPO / "build.ninja")
    out = REPO / FAST
    out.mkdir(parents=True, exist_ok=True)
    # Objects and the DOL through ninja.
    rsp = out / "targets.txt"
    rsp.write_text("\n".join(objs + [B + "/main.dol"]) + "\n")
    run(["sh", "-c", "xargs -a %s ninja" % rsp])
    merged_in = [o for o in objs if not o.endswith("pad_sections.o")]
    pads = [o for o in objs if o.endswith("pad_sections.o")]
    (out / "objs.txt").write_text("\n".join(merged_in) + "\n")
    (out / "rel.ld").write_text(LD_SCRIPT)
    run(["build/tools/binutils/powerpc-eabi-ld", "-r", "-T", str(out / "rel.ld"),
         "-o", str(out / "combined.o"), "@" + str(out / "objs.txt")])
    mw = vars_.get("mw_version", "GC/2.7")
    lcf = B + "/main_rel/ldscript.lcf"
    # Outputs go to build/GCNE7D/fastlink/, never over the ninja outputs:
    # ninja would take a newer .plf as up to date in the matching build.
    plf = FAST + "/main_rel/main_rel.plf"
    (REPO / FAST / "main_rel").mkdir(parents=True, exist_ok=True)
    run(["build/tools/wibo", "build/compilers/%s/mwldeppc.exe" % mw, "-fp", "hardware",
         "-nodefaults", "-sdata", "0", "-sdata2", "0", "-r1", "-lcf", lcf, "-m", "_prolog",
         "-strip_partial", "-o", plf, FAST + "/combined.o"] + pads)
    for name in ("main.dol", "main.elf"):
        shutil.copyfile(REPO / B / name, REPO / FAST / name)
    run(["build/tools/dtk", "rel", "make", "-w", "-c", "config/GCNE7D/config.generated.yml",
         "-n", "main", "-n", "main_rel", FAST + "/main.elf", plf])
    print("fastlink: %s/main.dol %s/main_rel/main_rel.rel" % (FAST, FAST))


if __name__ == "__main__":
    main()
