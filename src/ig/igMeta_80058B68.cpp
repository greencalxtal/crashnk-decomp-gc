// Engine unit .text 0x80058B68..0x80058BDC: the second half of the object
// initialisation of fn_80058A78, with the context arguments swapped
// (fn_80058B68).
#include "ig/ig_object.h"

extern "C" void fn_8004E358();
extern "C" igS32 fn_8004E494();
extern "C" void fn_800591E4(void* self);
extern "C" void fn_8005A608(igS32 a, igS32 b, igContext* ctx, igS32 value);

extern "C" void fn_80058B68(void* self, void* settings) {
    igS32 value = *(igS32*)((char*)settings + 0x60);
    *(igS32*)((char*)self + lbl_802329D0->_390) = value;
    *(igU32*)((char*)self + 4) = (*(igU32*)((char*)self + 4) & ~0x7FFFFF) | 1;
    *(igU8*)((char*)self + 5) &= ~0x80;
    fn_8005A608(0, 1, lbl_802329D0, value);
    fn_8004E358();
    *(igU32*)((char*)self + 4) = (igU32)fn_8004E494();
    fn_800591E4(self);
}
