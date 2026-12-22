// Engine unit .text 0x80053254..0x800532E4: rebinds a serialized slot to the
// owner's live object and hands the base to the array bookkeeping
// (fn_80053254). Same shape as igA_53050.cpp.
#include "ig/ig_object.h"

extern "C" void fn_80052F8C(void* self, char*);
extern "C" void fn_8004B418(void* p);
extern "C" void* fn_8004B3AC(igObject* o);
extern "C" void fn_80052EE0(void* self, char* base);

extern "C" void fn_80053254(void* self, char* base, char* source) {
    fn_80052F8C(self, base);
    igU32 offset = *(igU32*)((char*)self + 8);
    if (*(igU8*)((char*)self + 0x40)) {
        void* p = *(void**)(base + offset);
        if (p)
            fn_8004B418(p);
    }
    igObject* o = *(igObject**)(source + offset);
    *(void**)(base + offset) = o ? fn_8004B3AC(o) : 0;
    fn_80052EE0(self, base);
}
