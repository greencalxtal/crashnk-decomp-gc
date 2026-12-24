// CRI SFX channel: the halfword at +0xA0 (the channel's mode), written on a
// non-null channel (.text 0x801ACDE4..0x801ACDF4).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.
extern "C" {

void fn_801ACDE4(char* ch, int v) {
    if (ch == 0)
        return;
    *(short*)(ch + 0xA0) = (short)v;
}
}
