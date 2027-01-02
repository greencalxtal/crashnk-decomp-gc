// main_rel unit .text 0x42FFC-0x430B8: load a 13 row, 2 column string table.
// Offsets, calls and data references were read from the retail disassembly.

#include "ig/ig_vtable_header.h"

typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
// VT: object vtable at +4; VT0: vtable at +0
#define VT(o, off) (*(void**)(*(u8**)((u8*)(o) + 4) + (off)))
#define VT0(o, off) (*(void**)(*(u8**)(o) + (off)))

extern "C" {
    extern void* lbl_1_bss_E78;
    extern s32 lbl_1_bss_E3B0[];
    extern s32 lbl_1_bss_E3E4[];
    void* fn_1_6EE4(void* g, char* name);
    s32 fn_1_179780(void* reader, s32 row, s32 col);
    void fn_1_179630(void* reader, s32 flags);
}

// Vtable view of an object with the vptr at +0: nine dummies put m2C at slot 0x2C.
struct VtblOwner {
    IG_MWCC_VT_HEADER();
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28();
    virtual void m2C(void* reader);
};

extern "C" void fn_1_42FFC(char* name)
{
    void* reader = fn_1_6EE4(lbl_1_bss_E78, name);
    for (u32 i = 0; i < 13; i++) {
        lbl_1_bss_E3E4[i] = fn_1_179780(reader, i + 2, 0);
        lbl_1_bss_E3B0[i] = fn_1_179780(reader, i + 2, 1);
    }
    fn_1_179630(reader, -1);
    void* owner = P(reader, 0);
    ((VtblOwner*)owner)->m2C(reader);
}
