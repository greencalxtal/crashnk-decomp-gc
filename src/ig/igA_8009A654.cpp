// Engine unit .text 0x8009A654..0x8009A770: registers the callback table of
// the global object, sets the upper bound through the virtual setter with an
// identity orientation, installs a callback on the next two elements and
// registers the bound pointers (1 function). Reconstructed from the retail
// disassembly; every call's arguments were traced in the asm.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igS32 s32;
typedef igU8 u8;

extern "C" {
extern void* lbl_80239738;

struct Table {
    u8 _00[0x14];
    s32 f14[4];
    u8 _24[0x54 - 0x24];
    s32 f54[4];
    s32 f64[4];
    s32 f74[4];
};
extern Table lbl_80203C50;
extern f32 lbl_801E6F70;
extern f32 lbl_801E6F74;
extern s32 fn_80056B18(void* a);
extern void fn_800566BC(void* a, void* b, s32 c);
extern void* fn_80056674(void* a, s32 b);
extern void fn_80056738(void* a, void* b, void* c, void* d, s32 e);
extern void fn_800A9634(void* a, f32* m);
extern void fn_80066930(void* a, s32 b);
extern void fn_8009A2A0();
}

extern "C" void fn_8009A654() {
    Table* table = &lbl_80203C50;
    void* object = lbl_80239738;
    s32 index = fn_80056B18(object);
    fn_800566BC(object, &table->f14, 4);
    void* upper = fn_80056674(object, index);
    f32 q[4] = {lbl_801E6F70, lbl_801E6F74, lbl_801E6F74, lbl_801E6F74};
    f32 m[16] = {
        lbl_801E6F70, lbl_801E6F74, lbl_801E6F74, lbl_801E6F74,
        lbl_801E6F74, lbl_801E6F70, lbl_801E6F74, lbl_801E6F74,
        lbl_801E6F74, lbl_801E6F74, lbl_801E6F70, lbl_801E6F74,
        lbl_801E6F74, lbl_801E6F74, lbl_801E6F74, lbl_801E6F70};
    fn_800A9634(upper, m);
    (void)q;
    void* e1 = fn_80056674(object, index + 1);
    *(void**)((char*)e1 + 0x30) = (void*)fn_8009A2A0;
    void* e2 = fn_80056674(object, index + 2);
    fn_80066930(e2, -1);
    fn_80056738(object, &table->f54, &table->f64, &table->f74, index);
}

#ifndef PORT
// 0x8009A770: copies the word at +0x10 into the halfword at +0xA.
extern "C" void fn_8009A770(void* self) {
    *(unsigned short*)((char*)self + 0xA) = *(int*)((char*)self + 0x10);
}
#endif
