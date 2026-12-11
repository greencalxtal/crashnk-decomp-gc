//@ group: fn_1_24155C
//@ reference: fn_1_24155C
// 172 B, 4 copies. Factory: validates the argument against the rodata tag,
// allocates a 0x100-byte node (the size word is stored before the null test,
// as retail does), constructs it with the context argument, installs the
// vtable, runs the initialiser and clears the three tail fields. Returns the
// node or 0.
#include "rel/twins.h"

struct Eq24155CNode {
    void* vt;       // 0x00
    u32 f4;         // 0x04
    u8 pad8[0xEC];
    u32 fF4;        // 0xF4
    u32 fF8;        // 0xF8
    u32 fFC;        // 0xFC
};

extern "C" {
extern char ${s1};
extern int ${s2}(void* arg, void* tag);
extern Eq24155CNode* ${s3}(int size, int align);
extern void ${s4}(Eq24155CNode* n, void* ctx);
extern char ${s5};
extern void ${s6}(Eq24155CNode* n);
}

extern "C" Eq24155CNode* ${name}(void* self, void* arg, void* ctx) {
    if ((u8)${s2}(arg, &${s1}) != 0) {
        Eq24155CNode* n = ${s3}(0x100, 0x1A);
        n->f4 = 0x100;
        if (n != 0) {
            ${s4}(n, ctx);
            n->vt = &${s5};
            ${s6}(n);
            n->fFC = 0;
            n->fF4 = 0;
            n->fF8 = 0;
        }
        return n;
    }
    return 0;
}
