//@ group: fn_1_23892C
//@ reference: fn_1_23892C
// 180 B, 2 copies. Small-object factory: allocate 0x2C bytes with (0x2C, 3),
// store the +4 size word, then three successive vtable stores with nine zero
// words at +8..+0x28 between the second and the third. When +8 is still 0 the
// object is returned, otherwise its vtable slot +0x08 is called with 1 and 0
// is returned.
#include "rel/twins.h"

extern "C" {
extern void* ${s1}(u32 size, int align);
extern char ${s2};
extern char ${s3};
extern char ${s4};
}

struct Eq23892CVt {
    virtual void release(int flag);   // vtable +0x08
};

struct Eq23892C {
    void* vt;    // 0x00
    u32 f4;      // 0x04
    void* f8;    // 0x08
    u32 fC;      // 0x0C
    u32 f10;     // 0x10
    u32 f14;     // 0x14
    u32 f18;     // 0x18
    u32 f1C;     // 0x1C
    u32 f20;     // 0x20
    u32 f24;     // 0x24
    u32 f28;     // 0x28
};

extern "C" Eq23892C* ${name}() {
    Eq23892C* o = (Eq23892C*)${s1}(0x2C, 3);
    o->f4 = 0x2C;
    if (o != 0) {
        o->vt = &${s2};
        o->vt = &${s3};
        o->f8 = 0;
        o->fC = 0;
        o->f10 = 0;
        o->f14 = 0;
        o->f18 = 0;
        o->f1C = 0;
        o->f20 = 0;
        o->f24 = 0;
        o->f28 = 0;
        o->vt = &${s4};
    }
    if (o->f8 == 0) {
        return o;
    }
    if (o != 0) {
        ((Eq23892CVt*)o)->release(1);
    }
    return 0;
}
