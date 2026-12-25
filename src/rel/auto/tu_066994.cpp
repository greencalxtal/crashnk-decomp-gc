// main_rel unit .text 0x66994-0x66C74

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

extern "C" u8 lbl_1_data_CF60[];
extern "C" f32 lbl_1_rodata_14840[];
extern "C" void* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_1ED2C;

extern "C" void* fn_1_67130();
extern "C" f32 fn_1_66F18(void* self, void* drv);
extern "C" char* fn_1_66C74(void* object);
extern "C" void fn_1_66CB8(void* self, char* name);
extern "C" f32 fn_1_80264(void* a, void* b, void* c);
extern "C" void fn_1_AE7C0(void* p);
extern "C" void fn_1_AE80C(void* p, int flag);
extern "C" void fn_80006E00(void* p);

struct Obj66994 {  // vtable pointer at +0xC
    u8 pad[0xC];
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18(s32 flag);
};

extern "C" void fn_1_66994(void* self) {
    if (U8(self, 0x18)) {
        if (U32(PTR(lbl_1_bss_84C0, 0x10), 0xC) > U32(self, 0x1C)) {
            U32(self, 0x1C) += U32(self, 0x24);
            f32 v = fn_1_66F18(self, fn_1_67130());
            F32(PTR(self, 0x14), 0x1F4) = v;
        }
    } else {
        fn_1_66CB8(self, fn_1_66C74(PTR(self, 0x10)));
        ((Obj66994*)self)->v18(0);
    }
}

extern "C" void fn_1_66A3C(void* self) {
    U32(self, 0x1C) = U32(self, 0x20);
    F32(PTR(self, 0x14), 0x1F4) = F32(self, 0x54);
    if (U8(self, 0x18)) {
        f32 t = fn_1_80264(lbl_1_bss_1ED2C, PTR(lbl_1_bss_27C0, 0x54),
                           PTR(lbl_1_bss_27C0, 0x58));
        s32 i = (s32)(t * (f32)S32(self, 0x30));
        F32(self, 0x44) = ((f32*)PTR(self, 0x34))[i];
        F32(self, 0x48) = ((f32*)PTR(self, 0x38))[i];
        F32(self, 0x4C) = ((f32*)PTR(self, 0x3C))[i];
        F32(self, 0x50) = ((f32*)PTR(self, 0x40))[i];
    }
}

extern "C" void* fn_1_66B0C(void* self, void* alloc, void* owner, void* drv) {
    PTR(self, 0x0) = alloc;
    fn_1_AE7C0((u8*)self + 4);
    PTR(self, 0xC) = lbl_1_data_CF60;
    PTR(self, 0x4) = lbl_1_data_CF60 + 8;
    PTR(self, 0x10) = owner;
    PTR(self, 0x14) = drv;
    U8(self, 0x18) = 0;
    PTR(self, 0x34) = 0;
    PTR(self, 0x38) = 0;
    PTR(self, 0x3C) = 0;
    PTR(self, 0x40) = 0;
    return self;
}

extern "C" void* fn_1_66B88(void* self, short flags) {
    if (self != 0) {
        PTR(self, 0xC) = lbl_1_data_CF60;
        PTR(self, 0x4) = lbl_1_data_CF60 + 8;
        if (PTR(self, 0x34) != 0) {
            (*(Alloc**)self)->release(PTR(self, 0x34));
        }
        if (PTR(self, 0x38) != 0) {
            (*(Alloc**)self)->release(PTR(self, 0x38));
        }
        if (PTR(self, 0x3C) != 0) {
            (*(Alloc**)self)->release(PTR(self, 0x3C));
        }
        if (PTR(self, 0x40) != 0) {
            (*(Alloc**)self)->release(PTR(self, 0x40));
        }
        fn_1_AE80C((u8*)self + 4, 0);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
