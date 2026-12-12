// REL unit .text 0x2AAA98..0x2AAEB4 (Havok physics): the path stepper of a
// Havok collision agent and its support methods.
//
// The object: +0x00 vtable, +0x58 int cell, +0x5C float fraction,
// +0x64 float step, +0x70 a world/manager object, +0x7C the current agent.
//
// fn_1_2AAA98(self, cell, n) measures the distance from the stored cell,
// resets the body table (fn_1_2AA8D8 count, fn_1_2AA8E0 twice per index),
// takes the singleton fn_1_264330() and calls fn_1_265CB8(singleton, 0),
// divides the distance into n steps, and for each step wraps the fraction
// into [0,1) with ceil/floor, packs {int cell, float fraction} and calls
// self's vtable slot 0x30 with (out, self, &args); finally fn_1_2AB768(self).
// The out object is 16 bytes and retail only writes its two last words
// (out[2] = cell, out[3] = fraction): the first two are uninitialised stack
// words (documented in docs/EQUIVALENT.md).
// fn_1_2AAC60(self, arg) updates the manager (+0x70) through fn_1_27B270,
// fn_1_27B204(self->70, arg) and returns whether fn_1_27B30C(self->70)->4 is
// non-zero (0 without a manager).
// fn_1_2AACD0(self) forwards the step result: if both +0x7C and +0x70 are set,
// it calls self slot 0x20, then fn_1_2A52FC(self->7C, fn_1_27B300(self->70),
// result).
// fn_1_2AAD44(self, newAgent) releases the old agent (+0x7C slot 8 with 1)
// and stores the new one.
// fn_1_2AADA4(self, kind) allocates the agent of a given kind (0: 0x28 bytes,
// fn_1_2A519C, vtable lbl_1_data_37C24; 1: 0x38, fn_1_2A4210; 2: 0x44,
// fn_1_2A5A9C; 3: 0x34, fn_1_2A1F60) through fn_1_236D64(size, 0xD), writes
// the size at +4 and hands it to fn_1_2AAD44.
// Read from build/GCNE7D/main_rel/asm/auto/tu_2aaa98.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

struct Cell {
    s32 i;  // 0x0
    f32 f;  // 0x4
};

extern "C" u8 lbl_1_data_37C24[];
extern "C" f32 lbl_1_rodata_1C124;  // 1.0f
extern "C" f32 lbl_1_rodata_1C108;  // 0.5f

extern "C" s32 fn_1_2AA8D8(void* self);
extern "C" void* fn_1_2AA8E0(void* self, s32 i);
extern "C" void* fn_1_264330(void);
extern "C" void fn_1_265CB8(void* a, s32 b);
extern "C" void fn_1_2AB768(void* self);
extern "C" void fn_1_27B270(void* p);
extern "C" void fn_1_27B204(void* p, void* a);
extern "C" void* fn_1_27B30C(void* p);
extern "C" void* fn_1_27B300(void* p);
extern "C" void fn_1_2A52FC(void* a, void* b, f32 f);
extern "C" void* fn_1_236D64(s32 size, s32 tag);
extern "C" void fn_1_2A519C(void* p);
extern "C" void fn_1_2A4210(void* p);
extern "C" void fn_1_2A5A9C(void* p);
extern "C" void fn_1_2A1F60(void* p);
extern "C" void fn_1_2AAD44(void* self, void* agent);
extern "C" double floor(double);
extern "C" double ceil(double);
static inline f32 fabsf(f32 x) { return __fabsf(x); }

extern "C" void fn_1_2AAA98(void* self_, Cell* cell, s32 n) {
    u8* self = (u8*)self_;
    F(self, 0x64) = (f32)(cell->i - W(self, 0x58)) + (cell->f - F(self, 0x5C));
    for (s32 i = 0; i < fn_1_2AA8D8(self); i++) {
        fn_1_2AA8E0(self, i);
        fn_1_2AA8E0(self, i);
    }
    fn_1_265CB8(fn_1_264330(), 0);
    F(self, 0x64) = F(self, 0x64) / (f32)n;
    f32 one = lbl_1_rodata_1C124;
    for (s32 i = 0; i < n; i++) {
        f32 f = F(self, 0x5C) + F(self, 0x64);
        s32 idx = W(self, 0x58);
        if (fabsf(f) >= one) {
            f32 whole = lbl_1_rodata_1C108 >= f ? (f32)ceil(f) : (f32)floor(f);
            f = f - whole;
            idx += (s32)whole;
        }
        u32 args[2];
        W(args, 0) = (u32)idx;
        W(args, 4) = *(u32*)&f;
        u32 out[4];
        W(out, 8) = (u32)idx;
        W(out, 12) = *(u32*)&f;
        void** vt = *(void***)self;
        ((void (*)(void*, void*, void*))vt[12])(out, self, args);
    }
    fn_1_2AB768(self);
}

extern "C" u32 fn_1_2AAC60(void* self_, void* arg) {
    u8* self = (u8*)self_;
    void* w = P(self, 0x70);
    if (w == 0)
        return 0;
    fn_1_27B270(w);
    fn_1_27B204(P(self, 0x70), arg);
    u32 v = W(fn_1_27B30C(P(self, 0x70)), 4);
    return v != 0;
}

extern "C" void fn_1_2AACD0(void* self_) {
    u8* self = (u8*)self_;
    if (P(self, 0x7C) == 0 || P(self, 0x70) == 0)
        return;
    void** vt = *(void***)self;
    f32 r = ((f32 (*)(void*))vt[8])(self);
    void* q = fn_1_27B300(P(self, 0x70));
    fn_1_2A52FC(P(self, 0x7C), q, r);
}

extern "C" void fn_1_2AAD44(void* self_, void* agent) {
    u8* self = (u8*)self_;
    if (agent != 0) {
        void* old = P(self, 0x7C);
        if (old != 0) {
            if (old != 0) {
                void** vt = *(void***)old;
                ((void (*)(void*, s32))vt[2])(old, 1);
            }
        }
        P(self, 0x7C) = agent;
    }
}

extern "C" void fn_1_2AADA4(void* self, s32 kind) {
    void* p;
    switch (kind) {
    case 0:
        p = fn_1_236D64(0x28, 0xD);
        W(p, 4) = 0x28;
        if (p != 0) {
            fn_1_2A519C(p);
            W(p, 0) = (u32)lbl_1_data_37C24;
        }
        break;
    case 1:
        p = fn_1_236D64(0x38, 0xD);
        W(p, 4) = 0x38;
        if (p != 0)
            fn_1_2A4210(p);
        break;
    case 2:
        p = fn_1_236D64(0x44, 0xD);
        W(p, 4) = 0x44;
        if (p != 0)
            fn_1_2A5A9C(p);
        break;
    case 3:
        p = fn_1_236D64(0x34, 0xD);
        W(p, 4) = 0x34;
        if (p != 0)
            fn_1_2A1F60(p);
        break;
    default:
        p = 0;
        break;
    }
    fn_1_2AAD44(self, p);
}
