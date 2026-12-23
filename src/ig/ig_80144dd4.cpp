// Engine unit .text 0x80144DD4..0x80144E4C (fn_80144DD4, 1 function): forwards every
// entry of the list at self+0x28 to fn_80112E94, then refreshes the bounds.
#include "ig/ig_twins.h"

extern "C" void fn_80112E94(void* a, void* b);
extern "C" void fn_801450B4(char* self);
extern "C" void fn_80144E4C(char* self);

extern "C" void fn_80144DD4(char* self) {
    for (igS32 i = 0; i < *(igS32*)(*(char**)(self + 0x28) + 0x08); ++i) {
        char** items = *(char***)(*(char**)(self + 0x28) + 0x10);
        fn_80112E94(*(void**)(self + 0x0C), *(void**)(items[i] + 0x10));
    }
    fn_801450B4(self);
    fn_80144E4C(self);
}
