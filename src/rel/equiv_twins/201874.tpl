//@ group: fn_1_201874
//@ reference: fn_1_201874
// 100 B, 5 auto copies (the group's sixth copy is matched in rel_1f6de4).
// Static initializer: writes three vtable words into ${s3}, sets its +4 and +8
// words to 1 and registers it with ${s5} as destructor and ${s6} as node. The
// .ctors word is emitted by the unit's own ctor_ref.
#include "rel/twins.h"

extern "C" {
extern char ${s1}[];            // first vtable
extern char ${s2}[];            // third vtable
extern char ${s3}[];            // object
extern char ${s4}[];            // second vtable
extern void ${s5}();
extern char ${s6}[];            // registration node
extern void ${s7}(void*, void*, void*);
extern void ${name}();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)${name};
#pragma force_active off

extern "C" void ${name}() {
    *(void**)${s3} = ${s1};
    *(void**)${s3} = ${s4};
    *(void**)${s3} = ${s2};
    *(u32*)((char*)${s3} + 4) = 1;
    *(u32*)((char*)${s3} + 8) = 1;
    ${s7}(${s3}, (void*)${s5}, ${s6});
}
