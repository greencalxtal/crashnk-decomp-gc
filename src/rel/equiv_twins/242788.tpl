//@ group: fn_1_242788
//@ reference: fn_1_242788
// 176 B, 3 copies. Factory: validates the argument against the rodata tag,
// allocates a 0xF8-byte node (the size word is stored before the null test),
// constructs it with the context, installs the vtable, runs the initialiser
// and bumps the global instance counter. Returns the node or 0.
#include "rel/twins.h"

struct Eq242788Node {
    void* vt;       // 0x00
    u32 f4;         // 0x04
};

extern "C" {
extern char ${s1};
extern int ${s2}(void* arg, void* tag);
extern Eq242788Node* ${s3}(int size, int align);
extern void ${s4}(Eq242788Node* n, void* ctx);
extern char ${s5};
extern void ${s6}(Eq242788Node* n);
extern int ${s7};
}

extern "C" Eq242788Node* ${name}(void* self, void* arg, void* ctx) {
    if ((u8)${s2}(arg, &${s1}) != 0) {
        Eq242788Node* n = ${s3}(0xF8, 0x1A);
        n->f4 = 0xF8;
        if (n != 0) {
            ${s4}(n, ctx);
            n->vt = &${s5};
            ${s6}(n);
            ${s7}++;
        }
        return n;
    }
    return 0;
}
