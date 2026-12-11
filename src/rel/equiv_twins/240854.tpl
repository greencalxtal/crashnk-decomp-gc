//@ group: fn_1_240854
//@ reference: fn_1_240854
// 176 B, 2 copies. Named-resource factory: ${s2}(name, ${s1}) rejects
// unknown names, then a 0x104-byte object (align 0x1A) gets its +4 size word,
// ${s4}(o, arg) initialises it, the ${s5} vtable is stored, ${s6}(o) runs,
// and the +0xF4/+0xF8/+0x100/+0xFC words are cleared in that order. The size
// store happens before the null test, as retail does.
#include "rel/twins.h"

extern "C" {
extern char ${s1};
extern char ${s5};
u8 ${s2}(char* name, const char* key);
void* ${s3}(u32 size, int align);
void ${s4}(void* o, void* arg);
void ${s6}(void* o);
}

struct Eq240854 {
    void* vt;    // 0x00
    int size;    // 0x04
    char pad[0xEC];
    int fF4;     // 0xF4
    int fF8;     // 0xF8
    int fFC;     // 0xFC
    int f100;    // 0x100
};

extern "C" Eq240854* ${name}(void* unused, char* name, void* arg) {
    if (!${s2}(name, &${s1})) {
        return 0;
    }
    Eq240854* o = (Eq240854*)${s3}(0x104, 0x1A);
    o->size = 0x104;
    if (o != 0) {
        ${s4}(o, arg);
        o->vt = &${s5};
        ${s6}(o);
        o->fF4 = 0;
        o->fF8 = 0;
        o->f100 = 0;
        o->fFC = 0;
    }
    return o;
}
