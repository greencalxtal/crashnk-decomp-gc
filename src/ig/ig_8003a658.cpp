// ig unit .text 0x8003A658-0x8003A700: format a name into self, swapping the object reference counts.
#include "ig/ig_object.h"

extern "C" {
void* fn_8005A8B4(void* self);
void* fn_8006AF4C(void* pool);
void fn_8006A9FC(void* self, const char* fmt, ...);
extern char lbl_801F6170[];
}

extern "C" void fn_8003A658(void** self, void* owner, igS32 x) {
    void* pool = fn_8005A8B4(owner);
    void* tmp = fn_8006AF4C(pool);
    fn_8006A9FC(tmp, lbl_801F6170, *(igS32*)((char*)owner + 0x8), x);
    *self = tmp;
    if (*self)
        *(igS32*)((char*)*self + 0x4) += 1;
    if (tmp) {
        igS32 c = *(igS32*)((char*)tmp + 0x4) - 1;
        *(igS32*)((char*)tmp + 0x4) = c;
        if (!(c & 0x7FFFFF))
            fn_800590E4((igObject*)tmp);
    }
}
