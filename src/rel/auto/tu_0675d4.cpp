// main_rel unit .text 0x675D4-0x67728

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

extern "C" u8 lbl_1_data_CFDC[];

extern "C" void fn_1_AE7C0(void* p);
extern "C" void fn_1_AE80C(void* p, int flag);
extern "C" void fn_80006E00(void* p);

extern "C" void* fn_1_675D4(void* self, void* alloc, void* owner, void* drv) {
    PTR(self, 0x0) = alloc;
    fn_1_AE7C0((u8*)self + 4);
    PTR(self, 0xC) = lbl_1_data_CFDC;
    PTR(self, 0x4) = lbl_1_data_CFDC + 8;
    PTR(self, 0x10) = owner;
    PTR(self, 0x14) = drv;
    PTR(self, 0x18) = 0;
    U8(self, 0x1C) = 0;
    S32(self, 0x20) = 0;
    PTR(self, 0x24) = 0;
    PTR(self, 0x28) = 0;
    PTR(self, 0x2C) = 0;
    S32(self, 0x30) = -1;
    return self;
}

extern "C" void* fn_1_6765C(void* self, short flags) {
    if (self != 0) {
        PTR(self, 0xC) = lbl_1_data_CFDC;
        PTR(self, 0x4) = lbl_1_data_CFDC + 8;
        if (PTR(self, 0x2C) != 0) {
            (*(Alloc**)self)->release(PTR(self, 0x2C));
        }
        if (PTR(self, 0x24) != 0) {
            (*(Alloc**)self)->release(PTR(self, 0x24));
        }
        if (PTR(self, 0x28) != 0) {
            (*(Alloc**)self)->release(PTR(self, 0x28));
        }
        fn_1_AE80C((u8*)self + 4, 0);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
