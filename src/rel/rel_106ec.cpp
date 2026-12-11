// REL unit .text 0x106EC..0x1073C: stores a per-index float into the table
// behind lbl_1_bss_56B98 (+0xC), clamped to 1 when the value is above 0.99.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): the two rodata constants are
// written as literals (lbl_1_rodata_190 = 0.99f, lbl_1_rodata_18C = 1.0f).

extern "C" {
extern void* lbl_1_bss_56B98;
}

// r3 is the manager (unused): the slot index comes in r4, the value in f1.
extern "C" void fn_1_106EC(void* mgr, unsigned int index, float value) {
    float* slot = (float*)((char*)lbl_1_bss_56B98 + index * 4 + 0xC);
    if (value > 0.99f)
        *slot = 1.0f;
    else
        *slot = value;
}
