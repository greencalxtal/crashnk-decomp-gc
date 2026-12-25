// Only .text 0x262B38..0x262EAC; the neighbours live in other units.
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
u8 fn_1_284CA0(void* shape, const f32* xf, const void* halfA,
               const void* halfB, f32 margin);  // 1 = separated
void fn_1_28EE64(void* self);
void fn_1_2F1884(f32* out, void* src);
void fn_1_2F1F24(f32* out, void* a, void* b);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
}

// Four rows of three used floats; the callees fill the first 12.
struct Xform {
    f32 m[16];

    void set(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h,
             f32 i, f32 j, f32 k, f32 l) {
        m[0] = a;
        m[1] = b;
        m[2] = c;
        m[3] = d;
        m[4] = e;
        m[5] = f;
        m[6] = g;
        m[7] = h;
        m[8] = i;
        m[9] = j;
        m[10] = k;
        m[11] = l;
    }
} __attribute__((aligned(16)));

struct BodyFlags {
    signed char fHigh : 1;  // mask 0x80
    signed char fMid : 1;   // mask 0x40: active
    signed char fRest : 6;
};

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

#pragma push
#pragma use_lmw_stmw on
extern "C" u8 fn_1_262B38(void* arg0_, void* arg1_, void* arg2_) {
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    char* body1 = *(char**)(arg1 + 0x18);
    char* body2 = *(char**)(arg2 + 0x18);
    if (body1 == body2 || (!((BodyFlags*)(body1 + 0x18))->fMid &&
                           !((BodyFlags*)(body2 + 0x18))->fMid)) {
        return 0;
    }
    u8 overlap = 0;
    if (!(*(f32*)(arg1 + 0x20) > *(f32*)(arg2 + 0x30)) &&
        !(*(f32*)(arg1 + 0x30) < *(f32*)(arg2 + 0x20)) &&
        !(*(f32*)(arg1 + 0x24) > *(f32*)(arg2 + 0x34)) &&
        !(*(f32*)(arg1 + 0x34) < *(f32*)(arg2 + 0x24)) &&
        !(*(f32*)(arg1 + 0x28) > *(f32*)(arg2 + 0x38)) &&
        !(*(f32*)(arg1 + 0x38) < *(f32*)(arg2 + 0x28))) {
        overlap = 1;
    }
    if (overlap == 0) {
        return 0;
    }
    if (*(s32*)(arg1 + 0x14) == 0x400 &&
        *(s32*)(arg2 + 0x14) == 0x400) {
        void* t28 = *(void**)(arg1 + 0x1F0);
        void* t27 = *(void**)(arg2 + 0x1F0);
        if (t28 != 0 && t27 != 0) {
            Xform copy, l110, lD0, l90, l50, l10;  // retail stack order
            fn_1_28EE64(arg1_);
            fn_1_28EE64(arg2_);
            fn_1_28EE64(arg2_);
            fn_1_28EE64(arg1_);
            fn_1_2F1884(l10.m, arg1 + 0x150);
            fn_1_2F1F24(l50.m, l10.m, arg2 + 0x150);
            fn_1_2F1884(l90.m, (char*)t28 + 0x20);
            fn_1_2F1F24(lD0.m, l90.m, l50.m);
            fn_1_2F1F24(l110.m, lD0.m, (char*)t27 + 0x20);
            copy.set(l110.m[0], l110.m[1], l110.m[2], l110.m[3],
                     l110.m[4], l110.m[5], l110.m[6], l110.m[7],
                     l110.m[8], l110.m[9], l110.m[10], l110.m[11]);
            u8 touching = fn_1_284CA0(t28, copy.m, (char*)t28 + 0x10,
                                      (char*)t27 + 0x10,
                                      *(f32*)((char*)arg0_ + 0x14)) == 0;
            if (!touching) {
                return 0;
            }
        }
    }
    if (*(u32*)(arg1 + 0x54) != 0 && *(u32*)(arg2 + 0x54) != 0 &&
        fn_1_262828(arg0_, *(u32*)(arg1 + 0x54),
                    *(u32*)(arg2 + 0x54)) == 0) {
        return 0;
    }
    UserFn userFn = *(UserFn*)((char*)arg0_ + 0xA8);
    if (userFn != 0) {
        return userFn(arg1_, arg2_);
    }
    return 1;
}
#pragma pop

extern "C" void fn_1_262DAC(void* arg0_, void* arg1_, void* arg2_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    if (fn_1_262B38(arg0_, arg1_, arg2_) != 0) {
        void* pair[2];
        pair[0] = arg1_;
        pair[1] = arg2_;
        s32 a14 = *(s32*)(arg1 + 0x14);
        s32 b14 = *(s32*)(arg2 + 0x14);
        if (a14 < b14 ||
            (a14 == b14 &&
             *(u32*)(arg1 + 0x50) < *(u32*)(arg2 + 0x50))) {
            pair[0] = arg2_;
            pair[1] = arg1_;
        }
        u8 emit = 1;
        if (*(u32*)(arg0 + 0x50) != 0) {
            s32 keyHi = (s32)pair[1];
            s32 keyLo = (s32)pair[0] + (keyHi >> 31);
            s32 keyStruct[2];
            keyStruct[0] = keyLo;
            keyStruct[1] = keyHi;
            void* found;
            fn_1_263250(&found, arg0 + 0x50, keyStruct);
            if (found != (void*)(arg0 + 0x54)) {
                emit = 0;
            }
        }
        if (emit != 0) {
            fn_1_2632EC(arg0 + 0x44,
                        *(char**)(arg0 + 0x4C) +
                            *(s32*)(arg0 + 0x48) * 8,
                        1, pair);
        }
    }
}

extern "C" void fn_1_262EAC(void* arg0_, u8 arg1, u8 arg2);

extern "C" void fn_1_263020(void* arg0_, void* arg1_);
