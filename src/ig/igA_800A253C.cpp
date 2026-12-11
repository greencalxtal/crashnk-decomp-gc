// Engine unit .text 0x800A253C..0x800A2608: table setup - registers two
// entries of the global object's callback table, sets the upper and lower
// bound vectors of two elements through the virtual setter (fn_800ADC60) and
// registers the three bound pointers (1 function). Reconstructed from the
// retail disassembly; every call's arguments were traced in the asm.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igS32 s32;
typedef igU8 u8;

extern "C" {
extern void* lbl_80239928;

struct Table {
    u8 _00[8];
    s32 f08;
    u8 _0C[0x14];
    s32 f20;
    s32 f28;
    s32 f30;
};
extern Table lbl_80206550;
extern f32 __float_max;
extern s32 fn_80056B18(void* a, void* b);
extern void fn_800566BC(void* a, void* b, s32 c);
extern void* fn_80056674(void* a, s32 b);
extern void fn_80056738(void* a, void* b, void* c, void* d, s32 e);
extern void fn_800ADC60(void* obj, f32* vec, f32* bound);
}

extern "C" void fn_800A253C() {
    Table* table = &lbl_80206550;
    void* object = lbl_80239928;
    s32 index = fn_80056B18(object, table);
    fn_800566BC(object, &table->f08, 2);
    void* upper = fn_80056674(object, index);
    f32 max[3];
    max[0] = __float_max;
    max[1] = __float_max;
    max[2] = __float_max;
    fn_800ADC60(upper, max, &__float_max);
    void* lower = fn_80056674(object, index + 1);
    f32 min[3];
    min[0] = -__float_max;
    min[1] = -__float_max;
    min[2] = -__float_max;
    fn_800ADC60(lower, min, &__float_max);
    fn_80056738(object, &table->f20, &table->f28, &table->f30, index);
}
