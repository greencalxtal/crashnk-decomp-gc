//@ group: fn_1_2407D4
//@ reference: fn_1_2407D4
// 23 copies, 128 B, static initializers. Writes the three float limits into
// ${s1}[0..2], stores the vtable words ${s2}, ${s7} and ${s8} (the last wins)
// at ${s1}+0x18, then registers that object with ${s6} as destructor and
// ${s1}+0xC as registration node through ${s9}. The .ctors word is emitted by
// the unit's own `ctor_ref` (the same pattern as rel_19858c.cpp); the .bss pool
// stays with the auto bss object, as for that unit.
#include "rel/twins.h"

extern "C" {
extern u32 ${s1}[];              // 0x18-byte pool: floats, node at +0xC
extern char ${s2};
extern int ${s3}[];              // float source
extern int ${s4}[];              // float source
extern int ${s5}[];              // float source
extern void ${s6}(void*);
extern char ${s7};
extern char ${s8};
extern void ${s9}(void*, void*, void*);
extern void ${name}();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)${name};
#pragma force_active off

extern "C" void ${name}() {
    *(void**)((char*)${s1} + 0x18) = &${s2};
    ((float*)${s1})[0] = *(float*)${s5};
    *(void**)((char*)${s1} + 0x18) = &${s7};
    ((float*)${s1})[1] = *(float*)${s4};
    ((float*)${s1})[2] = *(float*)${s3};
    *(void**)((char*)${s1} + 0x18) = &${s8};
    ${s9}((char*)${s1} + 0x18, (void*)${s6}, (char*)${s1} + 0xC);
}
