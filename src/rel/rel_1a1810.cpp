// REL unit .text 0x1A1810..0x1A1BF0 (fn_1_1A1810): node interpreter.
// Increments ctx+4, then switches on the kind at arg0+0 (0..12):
//   0: two-key entry fixup over the ctx+0 container (entries of 0xC
//      bytes: word, word, flag byte) driven by the mode/key words at
//      arg0+4/+8/+0xC; 1: fn_1_1A0CB8(arg0+4, ctx+0); 2: fn_1_1A6530(
//      arg0+4, 0); 3: fn_1_1BA114(arg0+4); 4/12: fn_1_1A2EDC(0, 0|1, 0)
//      with ctx byte +8 set and return 1; 5: fn_1_1A3020() likewise;
//      6: fn_1_1A3124(arg0+8) likewise; 7: install fn_1_1C022C(arg0+8)
//      into the fn_1_1A2CC4() object's +0x3C igRef slot (with the
//      addref/release choreography) and pass it to fn_1_1A6BD8;
//      8: ctx+4 = -ctx+4, return 1; 9: fn_1_1B1A94(arg0+4);
//      10/11: fn_1_1B03F4/fn_1_1B045C(arg0+8). Cases 4, 5, 6, 10, 11, 12
//      are guarded by (arg0+4 == 0 || fn_1_1B06CC(arg0+4, ctx+0)).
//      All other paths return 0.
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

extern "C" {
void fn_800590E4(void* p);
void fn_1_1B1A94(void* a);
void fn_1_1B03F4(void* a);
void fn_1_1B045C(void* a);
u8 fn_1_1B06CC(void* a, void* b);
s32 fn_1_1A0CB8(s32 a, void* b);
void fn_1_1A2EDC(s32 a, s32 b, s32 c);
void fn_1_1A3020();
void fn_1_1A3124(s32 a);
void* fn_1_1A2CC4();
void* fn_1_1C022C(void* holder, void* a);
void fn_1_1A6BD8(void** a);
void fn_1_1BA114(void* a);
void fn_1_1A6530(s32 a, s32 b);
}

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Entry {
    s32 f0;   // 0x00
    s32 f4;   // 0x04
    u8 b8;    // 0x08
    u8 pad9[3];
};

struct Container {
    u32 pad0;
    Entry* array;  // 0x04
    u8 pad8[8];
    s32 count;     // 0x10
};

struct Ctx {
    Container* f0;  // 0x00
    s32 f4;         // 0x04
    u8 b8;          // 0x08
    u8 pad9[3];
};

struct Node {
    s32 f0;  // 0x00 kind
    s32 f4;  // 0x04
    s32 f8;  // 0x08
    s32 fC;  // 0x0C
};

struct RefHolder {
    u8 pad0[0x3C];
    RefObj* f3C;  // 0x3C
};

static inline s32 guardPass(Node* arg0, Ctx* ctx) {
    return (arg0->f4 == 0) || (fn_1_1B06CC((void*)(u32)arg0->f4, ctx->f0) != 0);
}

extern "C" s32 fn_1_1A1810(Node* arg0, Ctx* ctx) {
    ctx->f4 = ctx->f4 + 1;
    switch (arg0->f0) {
    case 9:
        fn_1_1B1A94((void*)(u32)arg0->f4);
        return 0;
    case 10:
        if (guardPass(arg0, ctx)) {
            fn_1_1B03F4((void*)(u32)arg0->f8);
        }
        return 0;
    case 11:
        if (guardPass(arg0, ctx)) {
            fn_1_1B045C((void*)(u32)arg0->f8);
        }
        return 0;
    case 8:
        ctx->f4 = -ctx->f4;
        return 1;
    case 0: {
        Container* cont = ctx->f0;
        s32* cmp = (s32*)((char*)arg0 + 4);
        u8 found = 0;
        Entry* savedEntry = 0;
        s32 hasSaved = 0;
        s32 savedVal = 0;
        s32 hasVal = 0;
        for (s32 i = 0; i < cont->count; i++) {
            Entry* e = &cont->array[i];
            s32 matched = 0;
            if (cmp[0] == 1) {
                if (e->f0 == cmp[1]) {
                    e->f4 = cmp[2];
                    e->b8 = 1;
                    found = 1;
                    matched = 1;
                }
            } else if (cmp[0] == 0) {
                if (e->f0 == cmp[1]) {
                    savedEntry = e;
                    hasSaved = 1;
                    if (hasVal != 0) {
                        e->f4 = savedVal;
                        e->b8 = 1;
                        found = 1;
                        matched = 1;
                    }
                }
                if (matched == 0) {
                    if (e->f0 == cmp[2]) {
                        if (e->b8 == 0) {
                            matched = 1;
                        } else {
                            hasVal = 1;
                            savedVal = e->f4;
                            if (hasSaved != 0) {
                                savedEntry->f4 = savedVal;
                                savedEntry->b8 = 1;
                                found = 1;
                                matched = 1;
                            }
                        }
                    }
                }
            }
            if (matched != 0) {
                break;
            }
        }
        return 0;
    }
    case 1:
        fn_1_1A0CB8(arg0->f4, ctx->f0);
        return 0;
    case 4:
        if (guardPass(arg0, ctx)) {
            fn_1_1A2EDC(0, 0, 0);
            ctx->b8 = 1;
            return 1;
        }
        return 0;
    case 12:
        if (guardPass(arg0, ctx)) {
            fn_1_1A2EDC(0, 1, 0);
            ctx->b8 = 1;
            return 1;
        }
        return 0;
    case 5:
        if (guardPass(arg0, ctx)) {
            fn_1_1A3020();
            ctx->b8 = 1;
            return 1;
        }
        return 0;
    case 6:
        if (guardPass(arg0, ctx)) {
            fn_1_1A3124(arg0->f8);
            ctx->b8 = 1;
            return 1;
        }
        return 0;
    case 7:
        if (guardPass(arg0, ctx)) {
            RefHolder* holder = (RefHolder*)fn_1_1A2CC4();
            if (holder != 0) {
                RefObj* nv = (RefObj*)fn_1_1C022C(holder, (void*)(u32)arg0->f8);
                if (nv != 0) {
                    nv->refs = nv->refs + 1;
                }
                RefObj* old = holder->f3C;
                if (old != 0) {
                    old->refs = old->refs - 1;
                    if ((old->refs & 0x7FFFFF) == 0) {
                        fn_800590E4(old);
                    }
                }
                holder->f3C = nv;
                RefObj* slot = (RefObj*)holder;
                if (slot != 0) {
                    slot->refs = slot->refs + 1;
                }
                fn_1_1A6BD8((void**)&slot);
                if (slot != 0) {
                    slot->refs = slot->refs - 1;
                    if ((slot->refs & 0x7FFFFF) == 0) {
                        fn_800590E4(slot);
                    }
                }
            }
        }
        return 0;
    case 3:
        fn_1_1BA114((char*)arg0 + 4);
        return 0;
    case 2:
        fn_1_1A6530(arg0->f4, 0);
        return 0;
    }
    return 0;
}
