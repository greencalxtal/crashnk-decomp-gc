//@ reference: fn_1_1CE3E8
// calls ${s1} on every element of the list at +0x24, last to first
#include "rel/twins.h"
extern "C" void ${s1}(void* self, s32 index);
extern "C" void ${name}(void* self) {
    s32 i = *(s32*)(*(char**)((char*)self + 0x24) + 8) - 1;
    while (i >= 0) {
        ${s1}(self, i);
        i -= 1;
    }
}
