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


if __name__ == "__main__":
    main()
