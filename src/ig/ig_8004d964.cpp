// ig unit .text 0x8004D964-0x8004DA84: registers the field group of the class at lbl_80233490 from the table at lbl_801F89E0.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, const char* name, igS32 n);
extern "C" void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
extern "C" void* lbl_80233490;
extern "C" char lbl_801F89E0[];

extern "C" void fn_8004D964() {
    void* meta = lbl_80233490;
    char* t = lbl_801F89E0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, t + 0x14, 2);
    fn_80056738(meta, t + 0x2C, t + 0x34, t + 0x3C, n);
}
