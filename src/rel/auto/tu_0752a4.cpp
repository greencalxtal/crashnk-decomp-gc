// main_rel unit .text 0x752A4-0x75834
// A segment-chain object: fn_1_752A4 constructs it (owner at +0x0, vtable
// word at +0x4, counts/pointers at +0x8..+0x14, flag +0x18). fn_1_752D0 is
// its destructor (virtual release of +0x14 through the owner's slot 0x2C, then
// delete when flag > 0). fn_1_75348 stores three pointers, rebuilds the
// per-segment array at +0x14 by a virtual allocation (slot 0x20) and fills it
// with cross products of neighbouring segments (fn_800AD76C).
// fn_1_755AC..fn_1_75748 interpolate segment points (fn_800AD840) and search
// the nearest segment to a point. fn_1_757EC wraps an index modulo the count,
// fn_1_7580C copies one segment point out.
//
// EQUIVALENT, not matching: same calls, offsets and arithmetic order as retail;
// mwcc orders the float temporaries differently.

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" char lbl_1_data_E568[];
extern "C" float lbl_1_rodata_148E8;
extern "C" float lbl_1_rodata_148EC;

extern "C" void fn_80006E00(void* p);
extern "C" void fn_800AD76C(f32* v, f32* b);
extern "C" void fn_800AD840(f32* out, f32* a, f32* b, f32 t);

// Retail calls every helper here; keep them out of line.
#pragma dont_inline on

// Virtual slot 0x2C of obj: release the child passed in.
static void vcall_2c(void* obj, void* arg) {
    void* vt = *(void**)obj;
    ((void (*)(void*, void*))(*(void**)((u8*)vt + 0x2C)))(obj, arg);
}

// Virtual slot 0x20 of obj: allocate size bytes of elem-sized records.
static void* vcall_20(void* obj, s32 size, s32 elem) {
    void* vt = *(void**)obj;
    return ((void* (*)(void*, s32, s32))(*(void**)((u8*)vt + 0x20)))(obj, size, elem);
}

extern "C" void* fn_1_752A4(void* self, void* arg) {
    PTR(self, 0x0) = arg;
    PTR(self, 0x4) = lbl_1_data_E568;
    S32(self, 0x8) = 0;
    S32(self, 0xC) = 0;
    S32(self, 0x10) = 0;
    S32(self, 0x14) = 0;
    U8(self, 0x18) = 0;
    return self;
}

extern "C" void* fn_1_752D0(void* self, s32 flag) {
    if (self != 0) {
        PTR(self, 0x4) = lbl_1_data_E568;
        if (PTR(self, 0x14) != 0) {
            vcall_2c(PTR(self, 0x0), PTR(self, 0x14));
        }
        if ((s16)flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" s32 fn_1_7559C(void* self) {
    return S32(PTR(PTR(self, 0xC), 0x1C), 0x8);
}

extern "C" s32 fn_1_757EC(void* self, s32 i) {
    s32 n = S32(PTR(PTR(self, 0xC), 0x1C), 0x8);
    return (i + 1) % n;
}

extern "C" void fn_1_7580C(void* self, s32 i, f32* out) {
    f32* src = (f32*)((u8*)PTR(self, 0x14) + i * 12);
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
}

extern "C" void fn_1_75348(void* self, void* a, void* b, void* c) {
    PTR(self, 0x8) = a;
    PTR(self, 0xC) = b;
    PTR(self, 0x10) = c;
    U8(self, 0x18) = 1;
    if (PTR(self, 0x14) != 0) {
        vcall_2c(PTR(self, 0x0), PTR(self, 0x14));
    }
    s32 n = fn_1_7559C(self);
    PTR(self, 0x14) = vcall_20(PTR(self, 0x0), n * 12, 12);

    n = fn_1_7559C(self);
    for (s32 i = n - 1; i >= 0; i--) {
        s32 idx = fn_1_757EC(self, i);
        f32* A = (f32*)PTR(PTR(PTR(self, 0x8), 0x1C), 0x10);
        f32* B = (f32*)PTR(PTR(PTR(self, 0x10), 0x1C), 0x10);
        f32 v[3];
        f32 w[3];
        for (s32 k = 0; k < 3; k++) {
            v[k] = A[idx * 3 + k] - A[i * 3 + k];
            w[k] = B[idx * 3 + k] - A[i * 3 + k];
        }
        fn_800AD76C(v, w);
        f32* out = (f32*)PTR(self, 0x14);
        for (s32 k = 0; k < 3; k++) {
            out[i * 3 + k] = v[k];
        }
    }
}

// Point on segment idx at parameter t: the blend of the two end points,
// through fn_800AD840 (lerp), with t shifted by 0x148EC below 0x148E8.
// Like retail, the end points are copied to locals before the blend.
extern "C" void fn_1_755AC(void* self, f32* out, s32 idx, f32 t) {
    f32 c[3];
    f32 b[3];
    f32* src;
    s32 k;
    if (t < lbl_1_rodata_148E8) {
        src = (f32*)((u8*)PTR(PTR(PTR(self, 0xC), 0x1C), 0x10) + idx * 12);
        for (k = 0; k < 3; k++) c[k] = src[k];
        src = (f32*)((u8*)PTR(PTR(PTR(self, 0x8), 0x1C), 0x10) + idx * 12);
        for (k = 0; k < 3; k++) b[k] = src[k];
        fn_800AD840(out, b, c, t + lbl_1_rodata_148EC);
    } else {
        src = (f32*)((u8*)PTR(PTR(PTR(self, 0xC), 0x1C), 0x10) + idx * 12);
        for (k = 0; k < 3; k++) b[k] = src[k];
        src = (f32*)((u8*)PTR(PTR(PTR(self, 0x10), 0x1C), 0x10) + idx * 12);
        for (k = 0; k < 3; k++) c[k] = src[k];
        fn_800AD840(out, b, c, t);
    }
}

// Squared distance from pt to the point of segment idx at t.
extern "C" f32 fn_1_756E0(void* self, f32* pt, s32 idx, f32 t) {
    f32 tmp[3];
    fn_1_755AC(self, tmp, idx, t);
    f32 dx = pt[0] - tmp[0];
    f32 dy = pt[1] - tmp[1];
    f32 dz = pt[2] - tmp[2];
    return dz * dz + (dx * dx + dy * dy);
}

// Index of the segment nearest to pt at t; ties keep the higher index.
extern "C" s32 fn_1_75748(void* self, f32* pt, f32 t) {
    s32 best = S32(PTR(PTR(self, 0xC), 0x1C), 0x8) - 1;
    f32 bestD = fn_1_756E0(self, pt, best, t);
    for (s32 i = best - 1; i >= 0; i--) {
        f32 d = fn_1_756E0(self, pt, i, t);
        if (bestD > d) {
            bestD = d;
            best = i;
        }
    }
    return best;
}

#pragma dont_inline off
