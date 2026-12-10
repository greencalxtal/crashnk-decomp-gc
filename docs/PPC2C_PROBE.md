# `ppc2c` probe without DWARF

PLAN.md plan v3, item 2 (2026-12-10). Question: can `crashwoc-vita`'s
PowerPC-to-C translator cover CNK code that we do not want to decompile by hand,
given that CNK has no DWARF?

## Answer

Translating is nearly free. Being correct is not: without types, only about
**41 % of the remaining code bytes** (62 % of the functions) can be expected to
behave on a little-endian machine. The rest needs the type of every 8/16-bit
access, which mostly means doing the struct work of a decompilation.

## Coverage

`python3 tools/ppc2c_probe/classify.py`, over the 12,123 functions
(4.14 MB) that had no C:

| | Functions | Bytes |
|---|---|---|
| Translated without error | 96.8 % | 91.5 % |
| of which only 32-bit and float accesses outside the stack | 62.5 % | 41.1 % |
| of which 8/16-bit accesses or `rlwimi` | 34.3 % | 50.4 % |
| Not translated: paired-single arithmetic | 2.2 % | 7.5 % |
| Not translated: privileged SDK instructions and parser crashes | 0.9 % | 1.0 % |

Two small additions were needed, both in the probe and not in `ppc2c`: skip the
`_savegpr_N` / `_restgpr_N` calls and the `psq_st` / `psq_l` spills of
callee-saved registers (translated registers are C locals). Without them only
about half of the functions translate.

## Behaviour

`python3 tools/ppc2c_probe/fuzz.py` runs leaf functions twice, the retail
instructions under `qemu-ppc` and the translated C natively, on the same memory
words and arguments:

| Group | Functions run | Same results on every trial |
|---|---|---|
| 32-bit and float accesses only | 560 | 556 (99.3 %) |
| With 8/16-bit accesses or `rlwimi` | 350 | 106 (30.3 %) |

In the first group no trial that finished on both sides gave a different
result: the 4 functions listed are trials where a garbage pointer faulted on
one side only (the two processes map different addresses). The second group
shows that the endianness problem is the rule, not a corner case. The test
fills memory with 32-bit words, so it is harsh on byte arrays and strings,
which would be right in the real game.

## Limits

- Only leaf functions with no external reference were executed. Calls, globals
  and virtual dispatch were translated but never run.
- "32-bit only" is necessary, not sufficient: data loaded from disc and the
  static tables still have to be byte-swapped field by field (`crashwoc-vita`
  takes those layouts from DWARF), and one 32-bit load of two adjacent 16-bit
  fields reads them swapped.
- No performance measurement.

## What it means for the plan

- `ppc2c` is not a shortcut around the structs. It could cover cold code that
  only touches words and floats; how many bytes that is depends on the
  execution census (plan v3, item 1).
- Extending it to paired singles matters only if the census shows that code is
  cold (it is 7.5 % of the bytes).
- The fuzz method is useful on its own: the same retail-versus-native run can
  check equivalent C for leaf functions, without `ppc2c`.
