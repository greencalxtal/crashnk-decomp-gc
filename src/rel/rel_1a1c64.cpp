// REL unit .text 0x1A1C64..0x1A1D1C (fn_1_1A1C64): runs the node
// interpreter fn_1_1A1810 over the nodes of the container at arg0+8
// starting at index arg3, with a fresh ctx {arg1, 0, 0}; stops at the
// first node returning 1. Then stores ctx+4 through arg2 (when
// non-null) and the ctx byte at +8 through arg4 (when non-null).
// Returns 0 when there is no container, else 1.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// register allocation/scheduling differs (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct Node {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
};

struct Ctx {
    void* f0;  // 0x00
    s32 f4;    // 0x04
    u8 b8;     // 0x08
    u8 pad9[3];
};

struct Container {
    u32 pad0;
    Node* array;  // 0x04
    u8 pad8[8];
    s32 count;    // 0x10
};

struct Holder {
    u8 pad0[8];
    Container* f8;  // 0x08
};

extern "C" {
s32 fn_1_1A1810(Node* node, Ctx* ctx);
}

extern "C" s32 fn_1_1A1C64(Holder* arg0, void* arg1, s32* arg2, s32 arg3, u8* arg4) {
    Container* cont = arg0->f8;
    if (cont == 0) {
        return 0;
    }
    Ctx ctx;
    ctx.f0 = arg1;
    ctx.f4 = 0;
    ctx.b8 = 0;
    for (s32 i = arg3; i < cont->count; i++) {
        if (fn_1_1A1810(&cont->array[i], &ctx) == 1) {
            break;
        }
    }
    if (arg2 != 0) {
        *arg2 = ctx.f4;
    }
    if (arg4 != 0) {
        *arg4 = ctx.b8;
    }
    return 1;
}
