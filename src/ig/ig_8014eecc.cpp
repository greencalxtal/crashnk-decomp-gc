// Engine unit .text 0x8014EECC..0x8014EFC0: fn_8014EECC, registers one class
// through the meta registry (fn_80056B18 index, fn_800566BC field, two entries
// bound to lbl_80239490) and hands the field tables to fn_80056738.
// Equivalent C; the fn_80056738 value argument is the index (an integer, retail r7).

#include "ig/ig_types.h"

#ifndef NULL
#define NULL 0
#endif

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void fn_80045A94(void* f, igS32 a);
extern "C" void fn_80056738(void* object, const void* a, const void* b, const void* c, igS32 value);
extern "C" void* fn_800575B0(void* arg);
extern "C" igU8* lbl_802329D0;
extern "C" void* lbl_80242848;
extern "C" void* lbl_80239490;
extern "C" char lbl_80220D70[];

extern "C" void fn_8014EECC() {
    void* meta = lbl_80242848;
    igS32 index = fn_80056B18(meta);
    igU8* obj;

    fn_800566BC(meta, lbl_80220D70 + 0x18, 3);
    obj = (igU8*)fn_80056674(meta, index);
    if (lbl_80239490 == NULL)
        lbl_80239490 = fn_800575B0(*(void**)(lbl_802329D0 + 0x34));

    *(void**)(obj + 0x38) = lbl_80239490;
    obj[0x34] = 1;

    fn_80045A94(fn_80056674(meta, index + 1), 1);
    fn_80045A94(fn_80056674(meta, index + 2), 1);
    fn_80056738(meta, lbl_80220D70 + 0x54, lbl_80220D70 + 0x60, lbl_80220D70 + 0x6C, index);
}
