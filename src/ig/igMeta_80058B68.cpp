// Engine unit .text 0x80058B68..0x80058BDC: the second half of the object
// initialisation of fn_80058A78, with the context arguments swapped
// (fn_80058B68).
#include "ig/ig_object.h"

extern "C" void* fn_8004E358(void* base);
extern "C" igS32 fn_8004E494(void* entry);
extern "C" void fn_800591E4(void* self);
extern "C" void* fn_8005A608(void* self);

extern "C" void fn_80058B68(void* self, void* settings) {
    igS32 value = *(igS32*)((char*)settings + 0x60);
    *(igS32*)((char*)self + lbl_802329D0->_390) = value;
    *(igU32*)((char*)self + 4) = (*(igU32*)((char*)self + 4) & ~0x7FFFFF) | 1;
    *(igU8*)((char*)self + 5) &= ~0x80;
    // base of the allocation -> its pool entry -> the entry's id (a byte)
    *(igU8*)((char*)self + 4) = (igU8)fn_8004E494(fn_8004E358(fn_8005A608(self)));
    fn_800591E4(self);
}
