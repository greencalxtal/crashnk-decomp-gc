//@ group: fn_1_9C624
//@ reference: fn_1_9C624
// 108 B, 2 copies. Factory: allocate a 0x90-byte object with (0x90, 0x11),
// store its +4 size word, then hand the three arguments to the constructor
// and return its result (the object itself when the allocation failed).
#include "rel/twins.h"

extern "C" {
extern void* ${s1}(u32 size, int align);
extern void* ${s2}(void* obj, void* a, void* b, void* c);
}

struct Eq9C624 {
    void* vt;   // 0x00
    u32 f4;     // 0x04
};

extern "C" void* ${name}(void* a, void* b, void* c) {
    Eq9C624* o = (Eq9C624*)${s1}(0x90, 0x11);
    o->f4 = 0x90;
    if (o == 0) {
        return o;
    }
    return ${s2}(o, a, b, c);
}
