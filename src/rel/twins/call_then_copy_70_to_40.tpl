//@ reference: fn_1_C8A24
// runs ${s1}(self, src) and copies src->0x70 to self+0x40 (1 more copy).
#include "rel/twins.h"

extern "C" void ${s1}(void* self, void* src);

extern "C" void ${name}(void* self, void* src) {
    ${s1}(self, src);
    *(u32*)((char*)self + 0x40) = *(u32*)((char*)src + 0x70);
}
