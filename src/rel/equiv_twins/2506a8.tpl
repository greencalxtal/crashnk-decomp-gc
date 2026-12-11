//@ group: fn_1_2506A8
//@ reference: fn_1_2506A8
// 232 B, 2 copies. List node allocator: unsigned guard on the count at ctx+0
// (aborts through fprintf(&__files[0xA0], msg) when it would wrap), 0x14-byte
// node through fn_1_236CD0(0x14, 0xE), the two-word vector copied to +0xC,
// +0/+4 cleared, the owner pointer merged into the low-bit flag at +8, the
// node linked at list+0 or list+4 by the first byte flag, count bumped, the
// registrar called with ctx+4 and the head cached at ctx+8 by the second
// byte flag.
#include "rel/twins.h"

struct Eq2506A8Ctx {
    u32 f0;         // 0x00 count
    void* f4;       // 0x04
    void* f8;       // 0x08
};

struct Eq2506A8List {
    void* f0;       // 0x00
    void* f4;       // 0x04
};

struct Eq2506A8Node {
    void* f0;       // 0x00
    void* f4;       // 0x04
    u32 f8;         // 0x08 flag:1 | owner:31
    u32 v0;         // 0x0C
    u32 v4;         // 0x10
};

extern "C" {
extern char ${s1}[];
extern char ${s2};
extern Eq2506A8Node* ${s3}(u32 size, int align);
extern void ${s4}(Eq2506A8Node* n, void* owner);
int fprintf(void* stream, const char* fmt, ...);
void abort();
}

extern "C" Eq2506A8Node* ${name}(Eq2506A8Ctx* ctx, Eq2506A8List* list, u8 front,
                                 u8 head, u32* vec) {
    if (ctx->f0 > 0xFFFFFFFE) {
        fprintf((void*)((char*)${s1} + 0xA0), &${s2});
        abort();
    }
    Eq2506A8Node* n = ${s3}(0x14, 0xE);
    if ((u8*)n + 0xC != 0) {
        n->v0 = vec[0];
        n->v4 = vec[1];
    }
    n->f0 = 0;
    n->f4 = 0;
    n->f8 = (n->f8 & 1) | (u32)list;
    if (front != 0) {
        list->f0 = n;
    } else {
        list->f4 = n;
    }
    ctx->f0++;
    ${s4}(n, ctx->f4);
    if (head != 0) {
        ctx->f8 = n;
    }
    return n;
}
