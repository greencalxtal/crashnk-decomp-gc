// main_rel unit .text 0x67414-0x674B0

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

extern "C" void* lbl_1_bss_E78;

extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);

extern "C" void fn_1_67414(void* self, char* name) {
    void* r = fn_1_6EE4(lbl_1_bss_E78, name);
    for (s32 i = 2; i >= 0; i--) {
        F32(self, 0x14 + i * 4) = fn_1_1798B0(r, i + 5, 0);
    }
    fn_1_179630(r, -1);
    (*(Alloc**)r)->release(r);
    U8(self, 0x10) = 1;
}
