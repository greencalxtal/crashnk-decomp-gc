// Helpers shared by tu_11b6e0 and tu_11c764 (same code as the inlines of tu_11d5f0).
#include "fake_tgmath.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))
#define TCALL(T, obj, tab, off) (*(T*)((char*)*(void**)((char*)(obj) + (tab)) + (off)))
#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

typedef void* (*FnRetPtr)(void*);
typedef void (*FnObjPtr)(void*, void*);
typedef void (*FnObjInt)(void*, s32);
typedef void (*FnSelfIntPtrF)(void*, s32, void*, f32);

extern "C" {
void fn_800590E4(void* p);
void fn_8005B9F8(void* list, void* value);
void fn_80112E94(void* a, void* b);
void fn_8011302C(void** a, void* b, s32 c);
f32 fn_80147CD8(void* a, void* b);
}

extern f32 lbl_1_rodata_16018;   // 0.0
extern f32 lbl_1_rodata_16054;   // 1.0
extern f32 lbl_1_rodata_16058;   // 0.001 (ms to s)

// Releases a ref-counted object: the count lives at +4, the low 23 bits are the count.
static inline void release(void* p) {
    if (p) {
        u32* rc = (u32*)((char*)p + 4);
        *rc = *rc - 1;
        if (!(*rc & 0x7FFFFF)) {
            fn_800590E4(p);
        }
    }
}

// Copies src into dst line by line; the item's +0x70 gets the widest line width
// reported by fn_80147CD8 (item+0x74 font). A newline ends a line.
static inline void set_label_text(void* item, const char* src, char* dst) {
    f32 best = lbl_1_rodata_16018;
    s32 n = 0;
    for (const char* p = src; *p; p++) {
        if (*p == '\n') {
            dst[n] = 0;
            f32 w = fn_80147CD8(FLD(void*, item, 0x74), dst);
            if (w > best) {
                best = w;
            }
            n = 0;
        } else {
            dst[n++] = *p;
        }
    }
    dst[n] = 0;
    f32 w = fn_80147CD8(FLD(void*, item, 0x74), dst);
    if (w > best) {
        best = w;
    }
    FLD(f32, item, 0x70) = best;
}

// Drops the item's list entries and its holder list, then relinks the holder.
static inline void reset_item_lists(void* item) {
    void* holder = FLD(void*, item, 0x2C);
    void* node30 = FLD(void*, FLD(void*, item, 0x28), 0x30);
    if (node30) {
        void* sub = FLD(void*, node30, 0x14);
        for (s32 k = 0; k < FLD(s32, sub, 8); k++) {
            fn_8005B9F8(FLD(void*, holder, 0x20), ((void**)FLD(void*, sub, 0x10))[k]);
        }
    }
    s32 n = 0;
    void* h1c = FLD(void*, holder, 0x1C);
    if (h1c) {
        n = FLD(s32, h1c, 8);
    }
    for (s32 k = n - 1; k >= 0; k--) {
        void* out = 0;
        fn_8011302C(&out, holder, k);
        if (out) {
            release(out);
        }
    }
    fn_80112E94(holder, FLD(void*, FLD(void*, item, 0x28), 8));
}

// Per-frame steer of the object at self towards its target (self+0x14). The step is
// speed (self+0xC) times dt in seconds. Updates self+0x24 and self+0x10.
static inline void steer(char* self, s32 dt) {
    f32 step = FLD(f32, self, 0xC) * (lbl_1_rodata_16058 * (f32)dt);
    f32 d[3];
    d[0] = FLD(f32, self, 0x14);
    d[1] = FLD(f32, self, 0x18);
    d[2] = FLD(f32, self, 0x1C);
    f32* pos = (f32*)TCALL(FnRetPtr, self, 4, 0x10)(self);
    d[0] = d[0] - pos[0];
    d[1] = d[1] - pos[1];
    d[2] = d[2] - pos[2];
    f32 d2 = (d[0] * d[0] + d[1] * d[1]) + d[2] * d[2];
    f32 len = sqrtf(d2);
    f32 inv = lbl_1_rodata_16054 / len;
    d[0] = d[0] * inv;
    d[1] = d[1] * inv;
    d[2] = d[2] * inv;
    if (len <= step) {
        // The target is within one step: snap to it and stop.
        FLD(u8, self, 0x24) = 1;
        TCALL(FnObjPtr, self, 4, 0xC)(self, self + 0x14);
        FLD(u8, self, 0x24) = 0;
        FLD(u8, self, 0x10) = 0;
    } else {
        FLD(u8, self, 0x24) = 1;
        f32 v[3];
        v[0] = d[0] * step;
        v[1] = d[1] * step;
        v[2] = d[2] * step;
        f32* p2 = (f32*)TCALL(FnRetPtr, self, 4, 0x10)(self);
        v[0] = v[0] + p2[0];
        v[1] = v[1] + p2[1];
        v[2] = v[2] + p2[2];
        TCALL(FnObjPtr, self, 4, 0xC)(self, v);
        FLD(u8, self, 0x24) = 0;
    }
}

// Ticks the countdown at self+8; reaching zero arms the steer flag at self+0x10.
static inline void tick_timer(char* self, s32 dt) {
    if (FLD(s32, self, 8) > 0) {
        FLD(s32, self, 8) = FLD(s32, self, 8) - dt;
        if (FLD(s32, self, 8) <= 0) {
            FLD(u8, self, 0x10) = 1;
            FLD(s32, self, 8) = 0;
        }
    }
}
