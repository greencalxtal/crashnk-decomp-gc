// Engine unit .text 0x80052764..0x800528DC: memory pool helpers.
#include "ig/ig_arena.h"
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void* lbl_802335B4;
extern "C" void fn_80053D98();
extern "C" igS32 fn_8005390C(void*, void*, igS32, void*, void*);
extern "C" igS32 fn_80060F98(void*, void*, igS32, void*, void*);

extern "C" void fn_80052764(void* self, void* a, igS32 n) {
    igS32 elementSize = *(igS32*)((char*)self + 0x4C);
    if (!lbl_802335B4)
        fn_80053D98();
    ((igObjectVt2*)lbl_802335B4)->v0x0C4(a, (void*)(n * elementSize));
}

extern "C" igS32 fn_800527D4(void* self, void* a, igS32 offset, void* c, void* d) {
    igS32 i;
    igS32 start = offset;
    for (i = 0; i < *(igS32*)((char*)self + 0x4C); i++) {
        offset += fn_8005390C(self, a, offset, c, d);
        a = (char*)a + 4;
    }
    return offset - start;
}

extern "C" igS32 fn_80052854(void* self, void* a, igS32 offset, void* c, void* d) {
    igS32 i;
    igS32 start = offset;
    for (i = 0; i < *(igS32*)((char*)self + 0x4C); i++) {
        offset += fn_80060F98(self, a, offset, c, d);
        a = (char*)a + 4;
    }
    return (offset - start + 3) & ~3;
}
