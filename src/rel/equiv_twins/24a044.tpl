//@ group: fn_1_24A044
//@ reference: fn_1_24A044
// 164 B, 2 copies. Tagged factory: check the tag object against a rodata tag,
// allocate a 0xFC-byte node with tag 0x1A, store the size word before the null
// test, construct with the argument, install the vtable, initialise and clear
// +0xF4; returns the node or null.
#include "rel/twins.h"

extern "C" {
extern char ${s1}[];   // tag string
extern int ${s2}(void* tag, char* expected);
extern char* ${s3}(u32 size, int align);
extern void ${s4}(void* node, void* arg);
extern char ${s5}[];   // vtable
extern void ${s6}(void* node);
}

extern "C" void* ${name}(void* unused, void* tag, void* arg) {
    if (!${s2}(tag, ${s1})) {
        return 0;
    }
    char* n = ${s3}(0xFC, 0x1A);
    *(u32*)(n + 4) = 0xFC;
    if (n != 0) {
        ${s4}(n, arg);
        *(void**)n = ${s5};
        ${s6}(n);
        *(u32*)(n + 0xF4) = 0;
    }
    return n;
}
