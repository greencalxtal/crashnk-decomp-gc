// REL unit .text 0x2614C..0x2635C (inside auto/tu_02614c). Two of its
// functions, fn_1_2614C (0x2614C) and fn_1_261E8 (0x261E8). The disassembly
// lists the same code at file offsets 0x26248 and 0x262E4.
//
// fn_1_2614C: if the global at lbl_1_bss_28B0 has its byte at +0x80 set and
//   the flag argument is non-zero, copy the state word of the global's child
//   (lbl_1_bss_84C0 -> +4 -> +0xC) into the record at self+4, register that
//   record once through fn_1_1698D0 (manager lbl_1_bss_48F78) and clear
//   self+8. Same shape as fn_1_260C4, minus the global-flag gate.
//
// fn_1_261E8: append the 32-bit word at src+0xC to the bit sink at r4
//   (byte buffer +4, capacity in bits at +8, bit cursor at +0x10). The word
//   goes in LSB first: stream bit k is bit k of the word. Nothing is written
//   and the cursor stays put when pos+32 exceeds the capacity. Bits of the
//   buffer outside the written range keep their values.
//   The retail code stages the word as four little-endian bytes on the stack
//   (a byte-swapped stw) and then merges them in at the bit cursor. The C
//   below does the same merge with shifts, so it does not depend on byte
//   order.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_28B0;
extern char* lbl_1_bss_84C0;
extern char* lbl_1_bss_48F78;
void fn_1_1698D0(void* manager, void* object);
}

extern "C" void fn_1_2614C(char* self, unsigned int flag) {
    if (*(unsigned char*)(lbl_1_bss_28B0 + 0x80) == 0) {
        return;
    }
    if ((flag & 0xFF) == 0) {
        return;
    }
    char* child = *(char**)(self + 0x4);
    *(unsigned int*)(child + 0xC) =
        *(unsigned int*)(*(char**)(lbl_1_bss_84C0 + 0x4) + 0xC);
    if (*(unsigned char*)(child + 0x10) == 0) {
        fn_1_1698D0(lbl_1_bss_48F78, child);
        *(unsigned char*)(child + 0x10) = 1;
    }
    *(unsigned int*)(self + 0x8) = 0;
}

extern "C" void fn_1_261E8(char* src, char* sink) {
    unsigned int word = *(unsigned int*)(src + 0xC);
    unsigned int startPos = *(unsigned int*)(sink + 0x10);
    unsigned int capBits = *(unsigned int*)(sink + 0x8);
    if (startPos + 0x20 > capBits) {
        return;
    }

    // The word as four little-endian bytes, LSB first (the retail stack copy).
    unsigned char local[4];
    for (int i = 0; i < 4; i++) {
        local[i] = (unsigned char)(word >> (8 * i));
    }

    unsigned char* buf = *(unsigned char**)(sink + 0x4);
    unsigned int pos = startPos;
    unsigned int srcPos = 0;
    unsigned int remaining = 0x20;

    while (remaining != 0) {
        unsigned int srcOff = srcPos & 7;
        unsigned int dstOff = pos & 7;
        unsigned int n = 8 - srcOff;
        if (remaining < n) {
            n = remaining;
        }
        if (8 - dstOff < n) {
            n = 8 - dstOff;
        }
        unsigned int mask = (1u << n) - 1;
        unsigned int bits = ((unsigned int)local[srcPos >> 3] >> srcOff) & mask;
        unsigned int dst = buf[pos >> 3];
        dst = (dst & ~(mask << dstOff)) | (bits << dstOff);
        buf[pos >> 3] = (unsigned char)dst;
        srcPos += n;
        pos += n;
        remaining -= n;
    }

    *(unsigned int*)(sink + 0x10) = startPos + 0x20;
}
