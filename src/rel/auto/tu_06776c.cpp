// main_rel unit .text 0x6776C-0x67C58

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

extern "C" f32 lbl_1_rodata_14850[];
extern "C" void* lbl_1_bss_E78;
extern "C" void* lbl_1_bss_27C0;

extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" s32 fn_1_179780(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" s32 fn_1_1796E8(void* reader);
extern "C" s32 fn_1_57480(void* o);
extern "C" s32 fn_1_57474(void* o);
extern "C" f32 fn_1_57534(void* o);
extern "C" f32 fn_1_57540(void* o);
extern "C" s32 fn_1_B4F78(void* slot, s32 index);
extern "C" u8 fn_1_66050(void* o);
extern "C" void fn_1_6608C(void* o, u32 add);

extern "C" void fn_1_6776C(void* self, char* name) {
    void* r = fn_1_6EE4(lbl_1_bss_E78, name);
    S32(self, 0x34) = fn_1_179780(r, 4, 0);
    U32(self, 0x38) = (u32)(lbl_1_rodata_14850[0] * fn_1_1798B0(r, 4, 3));
    S32(self, 0x3C) = fn_1_179780(r, 5, 0);
    U32(self, 0x40) = (u32)(lbl_1_rodata_14850[0] * fn_1_1798B0(r, 5, 3));
    F32(self, 0x44) = fn_1_1798B0(r, 6, 0);
    S32(self, 0x20) = fn_1_1796E8(r);
    S32(self, 0x20) -= 10;
    PTR(self, 0x28) = (*(Alloc**)self)->alloc(S32(self, 0x20) << 2, 4);
    PTR(self, 0x24) = (*(Alloc**)self)->alloc(S32(self, 0x20) << 2, 4);
    PTR(self, 0x2C) = (*(Alloc**)self)->alloc(S32(self, 0x20) << 2, 4);
    for (s32 i = 0; i < S32(self, 0x20); i++) {
        s32 row = i + 10;
        s32 lap = fn_1_179780(r, row, 0);
        f32 frac = fn_1_1798B0(r, row, 1);
        ((f32*)PTR(self, 0x24))[i] = frac + (f32)lap;
        ((s32*)PTR(self, 0x28))[i] = fn_1_179780(r, row, 3);
        ((s32*)PTR(self, 0x2C))[i] = fn_1_179780(r, row, 5);
    }
    fn_1_179630(r, -1);
    (*(Alloc**)r)->release(r);
    U8(self, 0x1C) = 1;
}

// Fires every table entry passed since the last call; returns 1 if any did.
extern "C" s32 fn_1_67994(void* self, void* drv) {
    s32 fired = 0;
    s32 lap = fn_1_57480(PTR(self, 0x14));
    f32 pos = (f32)lap + fn_1_57540(PTR(self, 0x14));
    for (s32 i = S32(self, 0x30) + 1; i < S32(self, 0x20); i++) {
        if (pos >= ((f32*)PTR(self, 0x24))[i]) {
            if (drv != 0 && ((s32*)PTR(self, 0x28))[i] > 0) {
                u8 ok;
                switch (((s32*)PTR(self, 0x2C))[i]) {
                case 1: {
                    s32 mine = fn_1_57474(PTR(self, 0x14));
                    ok = fn_1_57474(drv) > mine;
                    break;
                }
                case 2: {
                    s32 mine = fn_1_57474(PTR(self, 0x14));
                    ok = mine > fn_1_57474(drv);
                    break;
                }
                case 3:
                    ok = 1;
                    break;
                default:
                    ok = 0;
                    break;
                }
                if (ok) {
                    fn_1_B4F78(PTR(PTR(self, 0x14), 0x80), ((s32*)PTR(self, 0x28))[i]);
                    fired = 1;
                }
            }
            S32(self, 0x30) = i;
        }
    }
    return fired;
}

extern "C" u8 fn_1_67B1C(void* self, void* drv) {
    u8 fired = 0;
    if (PTR(self, 0x18) != 0 && drv != 0) {
        if (S32(lbl_1_bss_27C0, 0x4C) <= fn_1_57480(drv) &&
            F32(self, 0x44) <= fn_1_57534(drv)) {
            return fired;
        }
        if (S32(self, 0x34) > 0 && U8(PTR(self, 0x18), 0x24D) && fn_1_66050(PTR(self, 0x18))) {
            fn_1_B4F78(PTR(PTR(self, 0x14), 0x80), S32(self, 0x34));
            fn_1_6608C(PTR(self, 0x18), U32(self, 0x38));
            fired = 1;
        }
        if (!fired) {
            u8 second = 0;
            if (S32(self, 0x3C) > 0) {
                s32 place = fn_1_57474(drv);
                if (fn_1_57474(PTR(self, 0x18)) > place && fn_1_66050(PTR(self, 0x18))) {
                    fn_1_B4F78(PTR(PTR(self, 0x14), 0x80), S32(self, 0x3C));
                    fn_1_6608C(PTR(self, 0x18), U32(self, 0x40));
                    second = 1;
                }
            }
            fired = second;
        }
    }
    return fired;
}
