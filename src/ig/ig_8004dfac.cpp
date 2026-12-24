// ig unit .text 0x8004DFAC-0x8004E088: registers the field group of the class at lbl_802334A8 and its two callbacks.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, const char* name, igS32 n);
extern "C" void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
extern "C" void fn_80056B24(void* callback);
extern "C" void fn_800399CC();
extern "C" void fn_8004E068();
extern "C" void* lbl_802334A8;
extern "C" char lbl_801F8B98[];

extern "C" void fn_8004DFAC() {
    void* meta = lbl_802334A8;
    char* t = lbl_801F8B98;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, t + 0x10, 4);
    fn_80056738(meta, t + 0x54, t + 0x64, t + 0x74, n);
    FLD(void*, lbl_802334A8, 0x40) = (void*)fn_800399CC;
    fn_80056B24((void*)fn_8004E068);
}
