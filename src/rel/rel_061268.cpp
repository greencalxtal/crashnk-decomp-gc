// REL unit .text 0x61268..0x61418 (card 330, "Unidentified race code"):
// five small helpers plus one static initializer.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same reads/writes and
// branches as retail; the generated code is not byte-compared.
// - fn_1_61268: stores two words and clears a flag byte at +0xC84..+0xC8C.
// - fn_1_6127C / fn_1_612AC: predicates on the global state word
//   lbl_1_bss_28B0->+0x17C (== 8 and == 0xC).
// - fn_1_612E0: maps the byte at +0xC (1..26) through a jump table to a
//   category 0..4, then to the return value 0x1A / 0x1B / 0x14.
// - fn_1_6138C: initializer of the global at lbl_1_bss_13AE8 (float limits at
//   +0xC/+0x10/+0x14, vtable words at +0x760, registered for destruction).
//   Its .ctors word is emitted by the unit's own ctor_ref (as equiv_2407d4).
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define FLT(p, off) (*(float*)((u8*)(p) + (off)))

extern "C" {
extern void* lbl_1_bss_28B0;
extern char lbl_1_bss_13AE8[];
extern char lbl_1_data_C10;
extern char lbl_1_data_BE0;
extern char lbl_1_data_AAC0;
extern float __float_epsilon;
extern float __float_max;
extern float __float_min;
extern void fn_1_4C430(void*);
extern void __register_global_object(void*, void*, void*);
extern void fn_1_6138C();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_6138C;
#pragma force_active off

extern "C" void fn_1_61268(void* self, u32 a, u32 b) {
    U32(self, 0xC84) = a;
    U32(self, 0xC88) = b;
    U8(self, 0xC8C) = 0;
}

extern "C" s32 fn_1_6127C(void* self) {
    if (U32(self, 0xC84) != 0 && S32(lbl_1_bss_28B0, 0x17C) == 8) {
        return 1;
    }
    return 0;
}

extern "C" s32 fn_1_612AC(void* self) {
    if (U8(PTR(self, 0x8), 0x33) != 0 && S32(lbl_1_bss_28B0, 0x17C) == 0xC) {
        return 1;
    }
    return 0;
}

// The byte at +0xC is a jump-table index (0..0x1A; anything above takes the
// default). The category is then tested in 0..4; a category outside that
// range cannot occur (retail returns r3 unchanged there).
extern "C" s32 fn_1_612E0(void* self) {
    u32 kind = U8(self, 0xC);
    s32 cat;
    switch (kind) {
    case 1: case 2: case 3: case 14:
        cat = 0;
        break;
    case 4: case 5: case 6: case 13:
        cat = 1;
        break;
    case 10: case 11: case 12: case 15:
        cat = 2;
        break;
    case 7: case 8: case 9: case 16:
        cat = 3;
        break;
    case 17: case 18: case 19: case 20: case 21: case 22:
    case 23: case 24: case 25: case 26:
        cat = 4;
        break;
    default:
        cat = 0;
        break;
    }
    if (cat == 0) return 0x1A;
    if (cat == 1) return 0x1B;
    return 0x14;
}

extern "C" void fn_1_6138C() {
    char* o = lbl_1_bss_13AE8;
    PTR(o, 0x760) = &lbl_1_data_C10;
    FLT(o, 0xC) = __float_epsilon;
    PTR(o, 0x760) = &lbl_1_data_BE0;
    FLT(o, 0x10) = __float_max;
    FLT(o, 0x14) = __float_min;
    PTR(o, 0x760) = &lbl_1_data_AAC0;
    S32(o, 0x764) = 1;
    S32(o, 0x768) = 1;
    __register_global_object(o + 0x760, (void*)fn_1_4C430, o + 0x754);
}
