//@ group: fn_1_24C218
//@ reference: fn_1_24C218
// 184 B, 2 copies. Factory: a resource check on the second argument against a
// rodata name, then a 0x160-byte object allocated with (0x160, 0x1A), its +4
// size word stored, the third argument passed to an initialiser, a vtable
// store, a second initialiser, +0x150 cleared and a global counter bumped.
// Returns the object, or 0 when the check or the allocation fails.
#include "rel/twins.h"

extern "C" {
extern char ${s1};
extern int ${s2}(void* res, void* name);
extern void* ${s3}(u32 size, int align);
extern void ${s4}(void* obj, void* arg);
extern char ${s5};
extern void ${s6}(void* obj);
extern u32 ${s7};
}

struct Eq24C218 {
    void* vt;       // 0x00
    u32 f4;         // 0x04
    u8 pad[0x148];
    u32 f150;       // 0x150
};

extern "C" Eq24C218* ${name}(void* a, void* b, void* c) {
    if ((u8)${s2}(b, &${s1}) == 0) {
        return 0;
    }
    Eq24C218* o = (Eq24C218*)${s3}(0x160, 0x1A);
    o->f4 = 0x160;
    if (o == 0) {
        return o;
    }
    ${s4}(o, c);
    o->vt = &${s5};
    ${s6}(o);
    o->f150 = 0;
    ${s7} = ${s7} + 1;
    return o;
}
