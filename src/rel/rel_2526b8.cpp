// REL unit .text 0x2526B8..0x252764 (tu_252568).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): string hash compare.
// A base-16 rolling hash over the signed bytes of the string, folded back
// into 28 bits whenever the top nibble is set, is reduced modulo a global
// modulus and compared with the object's +4 word.

typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;

struct Obj_2526b8 {
    char pad0[4];
    u32 hash;
};

extern u32 lbl_1_bss_6688C;
extern s8 lbl_1_bss_66890;

extern "C" s32 fn_1_2526B8(Obj_2526b8* self, const s8* str) {
    if (lbl_1_bss_66890 == 0) {
        lbl_1_bss_66890 = 1;
        lbl_1_bss_6688C = 0x7FFFFFFF;
    }
    u32 h = 0;
    for (; *str != 0; str++) {
        h = h * 16 + (u32)(s32)*str;
        u32 top = h & 0xF0000000u;
        if (top != 0) {
            h ^= top >> 24;
        }
        h &= ~top;
    }
    return self->hash == h % lbl_1_bss_6688C;
}
