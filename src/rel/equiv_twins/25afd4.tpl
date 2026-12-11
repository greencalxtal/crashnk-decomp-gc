//@ group: fn_1_25AFD4
//@ reference: fn_1_25AFD4
// 336 B, 2 copies. List-node insert: throws the length_error message when the
// owner's count is past -2, allocates a 0x14-byte node with fn_1_236CD0(0x14,
// 0xE), copies two words of the caller's value into node+0xC, clears node+0/+4,
// sets node+8 = out | (node+8 & 1), links the node into out[0] or out[1] by the
// first byte flag, bumps the count, registers through fn_1_23B41C(node,
// owner+4), stores it at owner+0xC when the second flag is set and returns it.
// The scratch words at +0x20/+0x38 of the frame receive stack addresses as in
// retail; nothing in the function reads them back.
#include "rel/twins.h"

extern "C" unsigned long strlen(const char*);
extern "C" char* strcpy(char*, const char*);

struct Eq25AFD4Self {
    u32 f0;     // 0x00
    u32 f4;     // 0x04
    u8 pad8[4];
    u32 fC;     // 0x0C
};

struct Eq25AFD4Node {
    u32 f0;     // 0x00
    u32 f4;     // 0x04
    u32 f8;     // 0x08
    u32 fC;     // 0x0C
    u32 f10;    // 0x10
};

struct Eq25AFD4Guard {
    void* vt;   // 0x00
    char* str;  // 0x04
};

struct Eq25AFD4Scratch {
    u8 pad0[0x20];
    u32 f20;    // 0x20
    u8 pad24[0x14];
    u32 f38;    // 0x38
};

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern void* ${s4}(u32 size);
extern void ${s5}(char** str, void* buf);
extern char ${s6};
extern char ${s7};
extern void ${s8}(void*);
extern void ${s9}(char* msg, Eq25AFD4Guard* g, void (*dtor)(void*));
extern void* ${s10}(u32 size, int align);
extern void ${s11}(void* node, void* list);
}

extern "C" void* ${name}(Eq25AFD4Self* self, u32* out, u8 first, u8 second, u32* value) {
    if (self->f0 > 0xFFFFFFFE) {
        Eq25AFD4Guard g;
        g.vt = &${s1};
        g.vt = &${s2};
        u32 len = (u32)strlen(&${s3});
        char* buf = (char*)${s4}(len + 1);
        ${s5}(&g.str, buf);
        strcpy(g.str, &${s3});
        g.vt = &${s6};
        ${s9}(&${s7}, &g, ${s8});
    }
    Eq25AFD4Scratch scratch;
    u32 allocA, allocB;
    Eq25AFD4Node* node = (Eq25AFD4Node*)${s10}(0x14, 0xE);
    scratch.f38 = (u32)&allocA;
    if ((char*)node + 0xC != 0) {
        node->fC = value[0];
        scratch.f20 = (u32)&allocB;
        node->f10 = value[1];
    }
    node->f4 = 0;
    node->f0 = 0;
    node->f8 = (u32)out | (node->f8 & 1);
    if (first != 0) {
        out[0] = (u32)node;
    } else {
        out[1] = (u32)node;
    }
    self->f0 = self->f0 + 1;
    ${s11}(node, (void*)self->f4);
    if (second != 0) {
        self->fC = (u32)node;
    }
    return node;
}
