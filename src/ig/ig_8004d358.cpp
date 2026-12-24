// ig unit .text 0x8004D358-0x8004D478: matches name against two fixed names and returns self when the matching
// virtual getter reports the stored value; 0 otherwise.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void fn_80039250(void* a, void* b);
extern "C" int strcmp(const char* a, const char* b);
extern "C" const char lbl_801F8938[];
extern "C" const char lbl_801F893C[];
extern "C" igResult lbl_802339D8;

extern "C" void* fn_8004D358(void* self, void* a, const char* name) {
    fn_80039250(self, a);
    igS32 flag = 0;
    if (strcmp(name, lbl_801F8938) == 0) {
        igS32 tmp = 0;
        ((void (*)(igS32*, void*, igS32))VFN(self, 0x50))(&tmp, self, 0);
        flag = tmp == *(igS32*)&lbl_802339D8;
    } else if (strcmp(name, lbl_801F893C) == 0) {
        igS32 tmp = 0;
        ((void (*)(igS32*, void*, igS32))VFN(self, 0x50))(&tmp, self, 4);
        flag = tmp == *(igS32*)&lbl_802339D8;
    } else {
        return 0;
    }
    return flag ? self : 0;
}
