// Only .text 0x263020..0x263250; the neighbours live in other units.
// REL unit .text 0x2623FC..0x2642B4: fn_1_2623FC
// and fn_1_26265C sweep pair finders (sorted 12-byte
// interval lists, cror >= inner matches, strict >
// outer matches, fn_1_262DAC emit); fn_1_2627F8
// sort wrapper; fn_1_262828 bitmask field test;
// fn_1_262B38 overlap test (same-body/flag gates,
// AABB, type-0x400 transforms via fn_1_284CA0,
// mask test, user callback unkAC); fn_1_262DAC
// ordered pair emit with dedupe search;
// fn_1_262EAC list migration; fn_1_263020
// quicksort (insertion cutoff, cycling pivots).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern s32 lbl_1_bss_66B2C;
extern u8 lbl_1_bss_66B30;

typedef u8 (*UserFn)(void* a, void* b);
typedef void (*Slot2Fn)(void* self, int one);

extern "C" {
void fn_1_2623FC(void* arg0, void* arg1);
void fn_1_26265C(void* arg0);
void fn_1_2627F8(void* arg0, void* arg1);
u8 fn_1_262828(void* arg0, u32 arg1, u32 arg2);
u8 fn_1_262B38(void* arg0, void* arg1, void* arg2);
void fn_1_262DAC(void* arg0, void* arg1, void* arg2);
void fn_1_262EAC(void* arg0, u8 arg1, u8 arg2);
void fn_1_263020(void* arg0, void* arg1);
void fn_1_2622C4(void* self, void* list, void* src);
void fn_1_263718(void* list, int minus1);
void fn_1_263250(void** out, void* container, void* key);
void fn_1_2632EC(void* list, void* end, int one, void** item);
void fn_1_263778(void* a, void* b, void* c);
void* fn_1_263898(void* begin, void* end, void* pivotHolder);
void* fn_1_263A58(void* begin, void* end, void* pivotHolder);
void fn_1_2632EC(void* list, void* end, int one, void** item);
void fn_1_263C48(void* begin, void* end);
u8 fn_1_284CA0(void* a, void* b, void* c, void* d, f32 f1, f32 f2,
               f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f9,
               f32 f10, f32 f11);
void fn_1_28EE64(void* self);
void fn_1_2F1884(f32* out, void* src);
void fn_1_2F1F24(f32* out, void* a, void* b);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
}

struct Vec3 {
    s32 f0;
    s32 count;
    u32 data;
};

extern "C" void fn_1_2627F8(void* arg0_, void* arg1_);

extern "C" u8 fn_1_262828(void* arg0_, u32 arg1, u32 arg2);

static inline void emitPair(void* arg0, void* a, void* b) {
    fn_1_262DAC(arg0, a, b);
}

extern "C" void fn_1_2623FC(void* arg0_, void* arg1_);

extern "C" void fn_1_26265C(void* arg0_);

extern "C" u8 fn_1_262B38(void* arg0_, void* arg1_, void* arg2_);

extern "C" void fn_1_262DAC(void* arg0_, void* arg1_, void* arg2_);

extern "C" void fn_1_262EAC(void* arg0_, u8 arg1, u8 arg2);

extern "C" void fn_1_263020(void* arg0_, void* arg1_) {
    char* lo = (char*)arg0_;
    char* hi = (char*)arg1_;
    for (;;) {
        s32 n = (s32)((hi - lo) / 12);
        if (n <= 1) {
            return;
        }
        if (n <= 0x14) {
            fn_1_263C48(lo, hi);
            return;
        }
        if (lbl_1_bss_66B30 == 0) {
            lbl_1_bss_66B2C = -4;
            lbl_1_bss_66B30 = 1;
        }
        s32 c1 = lbl_1_bss_66B2C;
        s32 c1next = c1 + 1;
        lbl_1_bss_66B2C = c1next;
        s32 idx1 = n / 4 + (c1 - (c1 / 5) * 5);
        if (c1next >= 5) {
            lbl_1_bss_66B2C = -4;
        }
        s32 c2 = lbl_1_bss_66B2C;
        s32 c2next = c2 + 1;
        lbl_1_bss_66B2C = c2next;
        s32 idx2 = (n * 3) / 4 + (c2 - (c2 / 5) * 5);
        if (c2next >= 5) {
            lbl_1_bss_66B2C = -4;
        }
        char* last = hi - 12;
        fn_1_263778(lo + idx1 * 12, lo + idx2 * 12, last);
        struct Pivot {
            u8 b;
            char pad[3];
            void* ptr;
        };
        struct Pivot piv;
        u8 garbage;
        piv.b = garbage;
        piv.ptr = last;
        char* part = (char*)fn_1_263898(lo, last, &piv);
        if (part == lo) {
            f32 t0 = *(f32*)(part + 0);
            f32 t1 = *(f32*)(part + 4);
            s32 t2 = *(s32*)(part + 8);
            *(f32*)(part + 0) = *(f32*)(last + 0);
            *(f32*)(part + 4) = *(f32*)(last + 4);
            *(s32*)(part + 8) = *(s32*)(last + 8);
            *(f32*)(last + 0) = t0;
            *(f32*)(last + 4) = t1;
            *(s32*)(last + 8) = t2;
            struct Pivot piv2;
            piv2.b = garbage;
            piv2.ptr = lo;
            struct Pivot pivUnused;
            pivUnused.b = garbage;
            pivUnused.ptr = lo;
            lo = (char*)fn_1_263A58(part + 12, hi, &piv2);
            (void)pivUnused;
            continue;
        }
        s32 nLeft = (s32)((part - lo) / 12);
        s32 nRight = (s32)((hi - part) / 12);
        if (nLeft < nRight) {
            fn_1_263020(lo, part);
            lo = part;
        } else {
            fn_1_263020(part, hi);
            hi = part;
        }
    }
}
