// main_rel unit .text 0x360E0-0x36314 (carved from auto/tu_0360e0).
//
// fn_1_360E0 appends the low nbits of value (LSB first) to a bit buffer;
// the write is dropped when it would pass the capacity. fn_1_36264 scans
// the lbl_1_bss_8904 records for a matching entry in lbl_1_bss_967C.
//
// Names are local placeholders: only offsets and call targets are verified.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;

#define AT(T, p, o) (*(T*)((char*)(p) + (o)))

extern "C" s32 fn_1_27548(void* recs, s32 idx);
extern "C" s32 fn_1_275E0(void* recs);
extern "C" s32 fn_1_2C5C4(void* list, s32 idx, s32 i);
// The card's declaration returns Ent*; here the result is compared as a word.
extern "C" u32 fn_1_2D7D0(void* mgr, s32 index);
extern "C" void* lbl_1_bss_8904;
extern "C" void* lbl_1_bss_967C;

// Bit buffer: data at +0x4, capacity in bits at +0x8, write cursor (bits) at +0x10.
// shortcut: bit-at-a-time loop, retail moves whole bytes when aligned; nbits <= 32.
extern "C" void fn_1_360E0(void* self, u32 value, u32 nbits) {
    u32 cap = AT(u32, self, 0x8);
    u32 pos = AT(u32, self, 0x10);
    if (pos + nbits > cap) {
        return;
    }
    u8* data = AT(u8*, self, 0x4);
    for (u32 i = 0; i < nbits; i++) {
        u32 bit = pos + i;
        u32 mask = 1U << (bit & 7);
        u32 v = (value >> i) & 1;
        data[bit >> 3] = (u8)((data[bit >> 3] & ~mask) | (v ? mask : 0));
    }
    AT(u32, self, 0x10) = pos + nbits;
}

extern "C" s32 fn_1_36264(void* unused, u32 value) {
    void* recsA = lbl_1_bss_8904;
    void* recsB = lbl_1_bss_967C;
    for (s32 i = 0; i < fn_1_275E0(recsA); i++) {
        for (s32 j = 0; j < fn_1_27548(recsA, i); j++) {
            if (value == fn_1_2D7D0(recsB, fn_1_2C5C4(recsB, i, j))) {
                return 1;
            }
        }
    }
    return 0;
}
