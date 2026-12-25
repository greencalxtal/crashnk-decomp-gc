// main_rel unit .text 0x66CB8-0x67130

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define VFN(o, slot) ((*(void***)(o))[(slot) / 4])

struct Alloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* alloc(u32 size, s32 align);  // vtable +0x20
    virtual void v7();
    virtual void v8();
    virtual void release(void* p);             // vtable +0x2C
};

extern "C" f32 lbl_1_rodata_14848[];
extern "C" void* lbl_1_bss_E78;
extern "C" void* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_1E0A4;

extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" s32 fn_1_179780(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" f32 fn_1_7C768(void* v);
extern "C" s32 fn_1_57480(void* o);
extern "C" s32 fn_1_57474(void* o);
extern "C" f32 fn_1_57534(void* o);

extern "C" void fn_1_66CB8(void* self, char* name) {
    void* r = fn_1_6EE4(lbl_1_bss_E78, name);
    U32(self, 0x20) = (u32)(lbl_1_rodata_14848[0] * fn_1_1798B0(r, 5, 0));
    U32(self, 0x24) = (u32)(lbl_1_rodata_14848[0] * fn_1_1798B0(r, 6, 0));
    f32 d = fn_1_1798B0(r, 0xB, 0);
    F32(self, 0x2C) = d * d;
    U8(self, 0x28) = fn_1_179780(r, 0xC, 0) == 1;
    F32(self, 0x58) = fn_1_1798B0(r, 0xF, 0);
    F32(self, 0x5C) = fn_1_1798B0(r, 0x10, 0);
    F32(self, 0x54) = fn_1_1798B0(r, 0x11, 0);
    S32(self, 0x30) = fn_1_179780(r, 0x12, 0);
    PTR(self, 0x34) = (*(Alloc**)self)->alloc(S32(self, 0x30) << 2, 4);
    PTR(self, 0x38) = (*(Alloc**)self)->alloc(S32(self, 0x30) << 2, 4);
    PTR(self, 0x3C) = (*(Alloc**)self)->alloc(S32(self, 0x30) << 2, 4);
    PTR(self, 0x40) = (*(Alloc**)self)->alloc(S32(self, 0x30) << 2, 4);
    for (s32 i = 0; i < S32(self, 0x30); i++) {
        s32 row = 0x15 + i * 2;
        ((f32*)PTR(self, 0x34))[i] = fn_1_1798B0(r, row, 2);
        ((f32*)PTR(self, 0x38))[i] = fn_1_1798B0(r, row + 1, 2);
        ((f32*)PTR(self, 0x3C))[i] = fn_1_1798B0(r, row, 7);
        ((f32*)PTR(self, 0x40))[i] = fn_1_1798B0(r, row + 1, 7);
    }
    fn_1_179630(r, -1);
    (*(Alloc**)r)->release(r);
    U8(self, 0x18) = 1;
}

static inline f32 lerp(f32 a, f32 b, f32 t) { return t * (b - a) + a; }

static inline f32 dist2(void* a, void* b) {
    f32 dx = F32(a, 0x10) - F32(b, 0x10);
    f32 dy = F32(a, 0x14) - F32(b, 0x14);
    f32 dz = F32(a, 0x18) - F32(b, 0x18);
    return dx * dx + dy * dy + dz * dz;
}

extern "C" f32 fn_1_66F18(void* self, void* drv) {
    f32 t = fn_1_7C768(lbl_1_bss_1E0A4);
    if (drv == 0) {
        return F32(self, 0x54);
    }
    if (S32(lbl_1_bss_27C0, 0x4C) <= fn_1_57480(drv) &&
        F32(self, 0x58) <= fn_1_57534(drv)) {
        return F32(self, 0x5C);
    }
    s32 place = fn_1_57474(drv);
    if (fn_1_57474(PTR(self, 0x14)) < place) {
        if (U8(self, 0x28)) {
            f32 d = dist2(PTR(self, 0x14), drv);
            if (d > F32(self, 0x2C)) {
                return lerp(F32(self, 0x44), F32(self, 0x48), t);
            }
            f32 r = d / F32(self, 0x2C);
            f32 a = lerp(F32(self, 0x44), F32(self, 0x48), t);
            f32 b = lerp(F32(self, 0x4C), F32(self, 0x50), t);
            return r * (a - b) + b;
        }
        return lerp(F32(self, 0x44), F32(self, 0x48), t);
    }
    if (U8(self, 0x28)) {
        return lerp(F32(self, 0x4C), F32(self, 0x50), t);
    }
    f32 d = dist2(PTR(self, 0x14), drv);
    if (d > F32(self, 0x2C)) {
        return lerp(F32(self, 0x4C), F32(self, 0x50), t);
    }
    f32 r = d / F32(self, 0x2C);
    f32 a = lerp(F32(self, 0x44), F32(self, 0x48), t);
    f32 b = lerp(F32(self, 0x4C), F32(self, 0x50), t);
    return r * (b - a) + a;
}
