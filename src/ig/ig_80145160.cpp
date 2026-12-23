// Engine unit .text 0x80145160..0x801451C8 (fn_80145160, 1 function): runs fn_80144BA8
// on every entry of the list at self+0x28, with the point at self+0x08 +0x10.
#include "ig/ig_twins.h"

extern "C" void fn_80144BA8(char* self, float* p);

extern "C" void fn_80145160(char* self) {
    for (igS32 i = 0; i < *(igS32*)(*(char**)(self + 0x28) + 0x08); ++i) {
        char** items = *(char***)(*(char**)(self + 0x28) + 0x10);
        fn_80144BA8(items[i], (float*)(*(char**)(self + 0x08) + 0x10));
    }
}
