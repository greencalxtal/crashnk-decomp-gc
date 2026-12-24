// main_rel unit .text 0x77374-0x775D4
// fn_1_77374: copies self+0x18 to self+0x14, and when the flag at self+0x10 is set
// picks one entry of two float tables (self+0x24, self+0x28) by an index scaled
// from fn_1_80264 and self+0x20.
// fn_1_77428: fills self's reader-derived fields: two float tables of self+0x20
// entries, the object's 0x2C vtable slot to close the reader, and a callback
// at object+0x18 of the object at self+0xC.
typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" void* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_1ED2C;
extern "C" f32 fn_1_80264(void* a, void* b, void* c);
extern "C" void* lbl_1_bss_E78;
extern "C" char* fn_1_77860(void* self);
extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" s32 fn_1_179780(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" u32 __cvt_fp2unsigned(double);
extern "C" f32 lbl_1_rodata_14928;

typedef void (*FnSet)(void*, void*);
typedef void* (*FnGet)(void*, s32, s32);
typedef void (*FnCb)(void*, s32);

extern "C" void fn_1_77374(char* self) {
    *(u32*)(self + 0x14) = *(u32*)(self + 0x18);
    *(u32*)(self + 0x1C) = 0;
    if (self[0x10] != 0) {
        void* g = lbl_1_bss_27C0;
        f32 k = fn_1_80264(lbl_1_bss_1ED2C, *(void**)((char*)g + 0x54), *(void**)((char*)g + 0x58));
        s32 idx = (s32)(k * (f32)*(u32*)(self + 0x20));
        *(f32*)(self + 0x2C) = ((f32*)*(void**)(self + 0x24))[idx];
        *(f32*)(self + 0x30) = ((f32*)*(void**)(self + 0x28))[idx];
    }
}

extern "C" void fn_1_77428(char* self) {
    void* r = fn_1_6EE4(lbl_1_bss_E78, fn_1_77860(self));
    *(u32*)(self + 0x18) = __cvt_fp2unsigned(lbl_1_rodata_14928 * fn_1_1798B0(r, 2, 0));
    *(f32*)(self + 0x34) = fn_1_1798B0(r, 3, 0);
    *(s32*)(self + 0x20) = fn_1_179780(r, 8, 0);
    void* obj = *(void**)self;
    s32 count = *(s32*)(self + 0x20);
    *(void**)(self + 0x24) = VCALL(FnGet, obj, 0x20)(obj, count * 4, 4);
    *(void**)(self + 0x28) = VCALL(FnGet, obj, 0x20)(obj, count * 4, 4);
    f32 k = lbl_1_rodata_14928;
    for (s32 i = 0; i < count; i++) {
        s32 row = i + 0xB;
        f32 a = fn_1_1798B0(r, row, 0);
        ((f32*)*(void**)(self + 0x24))[i] = a;
        f32 b = fn_1_1798B0(r, row, 1);
        ((f32*)*(void**)(self + 0x28))[i] = b;
        ((f32*)*(void**)(self + 0x28))[i] = ((f32*)*(void**)(self + 0x28))[i] * k;
        ((f32*)*(void**)(self + 0x24))[i] = ((f32*)*(void**)(self + 0x24))[i] * k;
    }
    fn_1_179630(r, -1);
    void* obj2 = *(void**)r;
    VCALL(FnSet, obj2, 0x2C)(obj2, r);
    self[0x10] = 1;
    void* cb = *(void**)(self + 0xC);
    ((FnCb)*(void**)((char*)cb + 0x18))(self, 0);
}
