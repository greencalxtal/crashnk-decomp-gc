"""Self-check for audit_equiv constant comparison: run `python3 tools/test_audit_equiv.py`."""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import audit_equiv as a  # noqa: E402


def seq(*lines):
    return [a.Insn(mn, ops) for mn, ops in lines]


def main():
    # lis r3,0x8000 (retail) and lis r3,-32768 (ours) are the same 32-bit value
    retail = seq(("lis", "r3,0x8000"), ("bl", "OSGetTime"))
    ours = seq(("lis", "r3,-32768"), ("bl", "OSGetTime"))
    assert a.arg_constants(retail, 1)[0] == 0x80000000
    assert a.arg_constants(ours, 1)[0] == 0x80000000
    # negative li is the same value as its 32-bit spelling
    assert a.arg_constants(seq(("li", "r3,-1"), ("bl", "f")), 1)[0] == 0xFFFFFFFF
    assert a.arg_constants(seq(("li", "r3,-1"), ("bl", "f")), 1) == \
        a.arg_constants(seq(("li", "r3,0xffffffff"), ("bl", "f")), 1)
    # a genuinely different value still differs
    assert a.arg_constants(seq(("lis", "r3,0x8001"), ("bl", "f")), 1)[0] != 0x80000000
    print("audit_equiv constant self-check: ok")
    struct_self_check()


def struct_self_check():
    # function-pointer members (and arrays of them) take 4 bytes each
    import tempfile
    src = ("struct DynArrayHdr {\n"
           "    void* data;\n"
           "    void (*dtor)(void*, s16);\n"
           "    s32 count;\n"
           "    void (*hooks[2])(int);\n"
           "    u32 cap;\n"
           "    void** items;\n"
           "};\n")
    with tempfile.TemporaryDirectory() as d:
        p = Path(d) / "s.cpp"
        p.write_text(src)
        fields = a.parse_structs(p)["DynArrayHdr"]
    assert fields == [(0, 4, "data"), (4, 4, "dtor"), (8, 4, "count"),
                      (12, 8, "hooks"), (20, 4, "cap"), (24, 4, "items")], fields
    print("audit_equiv struct self-check: ok")


if __name__ == "__main__":
    main()
