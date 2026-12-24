// ig unit .text 0x8004CF1C-0x8004D070: builds the fields of the engine class at lbl_80233468 from the table at lbl_801F8818.
// Equivalent (the order of the field setup is the retail order).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, const char* name, igS32 n);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void fn_80045A94(void* field, igS32 value);
extern "C" void fn_8001F2FC(void* field, igS32 n);
extern "C" void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
extern "C" void fn_8005D548(void* self, igS32 a);
extern "C" void fn_80021798();
extern "C" void* lbl_80233468;
extern "C" void* lbl_802335F8;
extern "C" void* lbl_80232A44;
extern "C" char lbl_801F8818[];

extern "C" void fn_8004CF1C() {
    void* meta = lbl_80233468;
    char* t = lbl_801F8818;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, t + 0x14, 6);
    void* f = fn_80056674(meta, n + 1);
    fn_80045A94(f, -1);
    FLD(igU8, f, 0x26) = 0;
    f = fn_80056674(meta, n + 2);
    FLD(void*, f, 0x38) = lbl_802335F8;
    if (lbl_80232A44 == 0)
        fn_80021798();
    fn_8005D548(f, (igS32)lbl_80232A44);
    FLD(igU8, f, 0x3C) = 0;
    FLD(igU8, f, 0x26) = 0;
    fn_80045A94(fn_80056674(meta, n + 3), -1);
    fn_8001F2FC(fn_80056674(meta, n + 4), 1);
    fn_80045A94(fn_80056674(meta, n + 5), -1);
    fn_80056738(meta, t + 0x84, t + 0x9C, t + 0xB4, n);
}
