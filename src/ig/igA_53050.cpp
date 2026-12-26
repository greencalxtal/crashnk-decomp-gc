// Engine unit .text 0x80053050..0x800530DC: rebinds a serialized slot to the
// owner's live object and lets the array bookkeeping observe it.
#include "ig/ig_object.h"

extern "C" void fn_80052F8C(void* self, char*);
extern "C" void fn_8004B418(void* p);
extern "C" void* fn_8004B3AC(igObject* o);
extern "C" void fn_80052EE0(void* self, char* base);

extern "C" void fn_80053050(void* self, char* base) {
    fn_80052F8C(self, base);
    if (*(igU8*)((char*)self + 0x41)) {
        void* p = *(void**)(base + *(igU32*)((char*)self + 8));
        if (p)
            fn_8004B418(p);
    }
    void* owner = *(void**)((char*)self + 0x20);
    igObject* o = *(igObject**)owner;
    *(void**)(base + *(igU32*)((char*)self + 8)) =
        o ? fn_8004B3AC(o) : 0;
    fn_80052EE0(self, base);
}
