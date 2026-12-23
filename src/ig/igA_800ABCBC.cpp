// Engine unit .text 0x800ABCBC..0x800ABD90: registers three callback table
// entries, sets two element vectors through the virtual setter and registers
// the bound pointers (1 function). Reconstructed from the retail disassembly;
// every call's arguments were traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igS32 s32;
typedef igU8 u8;

extern "C" {
extern void* lbl_80239A98;
extern f32 lbl_801E7120;
extern f32 lbl_801E7124;

struct Table {
    u8 _00[8];
    s32 f08[3];
    u8 _14[0x2C - 0x14];
    s32 f2C[3];
    s32 f38[3];
    s32 f44[3];
};
extern Table lbl_802079A8;
extern s32 fn_80056B18(void* a);
extern void fn_800566BC(void* a, void* b, s32 c);
extern void* fn_80056674(void* a, s32 b);
extern void fn_80056738(void* a, void* b, void* c, void* d, s32 e);
extern void fn_800ADC60(void* obj, f32* vec);
}

extern "C" void fn_800ABCBC() {
    Table* table = &lbl_802079A8;
    void* object = lbl_80239A98;
    s32 index = fn_80056B18(object);
    fn_800566BC(object, &table->f08, 3);
    void* e0 = fn_80056674(object, index);
    f32 v0[3] = {lbl_801E7120, lbl_801E7120, lbl_801E7120};
    fn_800ADC60(e0, v0);
    void* e1 = fn_80056674(object, index + 1);
    f32 v1[3] = {lbl_801E7120, lbl_801E7124, lbl_801E7120};
    fn_800ADC60(e1, v1);
    fn_80056738(object, &table->f2C, &table->f38, &table->f44, index);
}

#ifndef PORT
// 0x800ABD90: returns the global object pointer.
extern "C" void* fn_800ABD90() {
    return lbl_80239A98;
}
#endif
