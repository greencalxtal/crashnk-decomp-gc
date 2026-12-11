//@ reference: fn_1_6BDC
// releases the singleton in ${s1} through the allocator it owns (vtable slot
// 0x2C) and clears the pointer.
#include "rel/twins.h"
struct ${name}_Singleton {
    TwinAllocator* allocator;   // 0x00
};
extern "C" ${name}_Singleton* ${s1};
extern "C" void ${s2}(void* self, int flags);
extern "C" void ${name}() {
    if (${s1} != 0) {
        TwinAllocator* allocator = ${s1}->allocator;
        ${s2}(${s1}, -1);
        allocator->free(${s1});
        ${s1} = 0;
    }
}
