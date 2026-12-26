// REL unit .text 0x1A6530..0x1A7754 (GUI screen node interpreter glue):
//   fn_1_1A6530(idx, val): recursive walk over the global node array
//     (lbl_1_bss_4C070+0x3C) via fn_1_1B9770 state pairs {code, next};
//     code 2 drives the two-level child restore/recurse sequence
//     transliterated from retail (inlined levels plus tail calls).
//   fn_1_1A68A8(obj): loops fn_1_1B9770 on the last node until code 1
//     (returns next) or a non-2 code (-1).
//   fn_1_1A6950/fn_1_1A6C80: install the selected node (fn_1_1A8340
//     teardown when f2C live, fn_1_1A9D40, f30 = last->f4-1), then the
//     shared fn_1_1A1C64 gate -> fn_1_1BDDB4 block, screen register
//     fn_1_1BF924, fn_1_1A6C64 reset, fn_1_1CA7AC.
//   fn_1_1A6BD8: addref'd *arg0 through fn_1_1BF924(glob+4, &copy).
//   fn_1_1A6C64: reset f18/f1C=-1, b20/b21=0.
//   fn_1_1A6E9C: advance logic (fn_1_1B9BBC history pair, INT_MAX
//     sentinel, fn_1_1CA628 dispatch).
//   fn_1_1A7054: glob ref through fn_1_1BFEA8.
//   fn_1_1A7140: per-frame update (fn_1_1B0488(idx, float) timer
//     checks, fn_1_1A1C64 probes, fn_1_1BDDB4 blocks, fn_1_1A0CB8
//     first-word call, fn_1_1CA4C0/fn_1_1C6CD8(*4F1B0), f50 vtable
//     slots 7/6 at +4, fn_1_1BFECC, fn_1_1A6E9C reset).
//
// Call arguments checked per call site against retail asm:
// fn_1_1BDDB4(spC) and fn_1_1BFEA8(spC) take the stack ref;
// fn_1_1A8340(obj, obj->f2C); fn_1_1B9A90(self+0x2C, a1, a3);
// fn_1_1C6CD8(*lbl_1_bss_4F1B0); fn_1_1A0CB8(*obj->f2C, obj->f44).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// scheduling/register allocation differs (W8 rel-gui).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct RefObj {
    u32 pad0;
    u32 refs; // 0x04
};

struct H9770 {
    void* f0; // 0x00 list
    s32 f4;   // 0x04 value
};

struct Holder2C {
    u8 pad00[4];
    RefObj* f4; // 0x04
};

struct Glob {
    u8 pad00[4];
    void* f04; // 0x04
    u8 b08;    // 0x08
    u8 pad09[0x23];
    Holder2C* f2C; // 0x2C
    u8 pad30[0xC];
    H9770** arr3C; // 0x3C
    u8 pad40[4];
    void* f44; // 0x44
};

struct Screen {
    u8 pad00[4];
    void* f04;         // 0x04
    u8 pad08[0xC];
    void* f14;         // 0x14 vtable obj
    s32 f18;           // 0x18
    s32 f1C;           // 0x1C
    u8 b20;            // 0x20
    u8 b21;            // 0x21
    u8 pad22[0xA];
    void* f2C;         // 0x2C current node holder
    s32 f30;           // 0x30
    void** f34;        // 0x34 node array
    u8 pad38[4];
    H9770** f3C;       // 0x3C node array
    s32 f40;           // 0x40 count
    s32 f44;           // 0x44
    u8 pad48[8];
    void* f50;         // 0x50 vtable at +4
};

struct Sub5C {
    u8 pad00[0x6C];
    s32 f6C; // 0x6C
    f32 f70; // 0x70
};

extern "C" {
extern Glob* lbl_1_bss_4C070;
extern u8 lbl_1_bss_4C07C;
extern void* lbl_1_bss_4F1B0;
extern void* lbl_1_bss_4FD8C;
extern f32 lbl_1_rodata_17098;
void fn_800590E4(void* p);
void fn_1_1B9770(H9770* node, s32* state);
void fn_1_1A6530(s32 idx, s32 val);
s32 fn_1_1A68A8(Screen* obj);
void fn_1_1A8340(void* self, void* f2C);
void fn_1_1A9D40(void* self, void* node);
s32 fn_1_1A1C64(void* holder, void* ctx, s32* outIdx, s32 start, u8* flagOut);
s32 fn_1_1BF924(void* a, void** b);
void fn_1_1BDDB4(void* a);
void fn_1_1BFEA8(void* a);
void fn_1_1BFECC(void* a);
void fn_1_1CA7AC(void* a);
void fn_1_1CA4C0(void* a);
void fn_1_1C6CD8(void* a);
void fn_1_1A6C64(Screen* obj);
u8 fn_1_1A6E9C(Screen* obj);
void fn_1_1B9BBC(s32* out);
u32 fn_1_1B9C18(void* a);
void fn_1_1CA628(void* a, u32 b, s32 c, u8 d, u8 e);
u8 fn_1_1B9A90(void* item, void* id, s32 flag);
s32 fn_1_1A0CB8(s32 a, void* b);
u8 fn_1_1B0488(s32 idx, f32 f);
void fn_1_1B045C(s32 idx);
}

static inline void refAdd(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs + 1;
    }
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline H9770* nodeAt(s32 idx) {
    return lbl_1_bss_4C070->arr3C[idx];
}

// Copy of (glob->f2C)->f4 with the retail addref/release dance.
static inline RefObj* globInnerRef() {
    RefObj* var = 0;
    Glob* g = lbl_1_bss_4C070;
    if (g != 0) {
        Holder2C* h = g->f2C;
        if (h != 0) {
            RefObj* inner = h->f4;
            if (inner != 0) {
                refAdd(inner);
            }
            var = inner;
            if (var != 0) {
                refRelease(var);
            }
        }
    }
    return var;
}

static inline void bddBlock() {
    Glob* g = lbl_1_bss_4C070;
    if ((g != 0) && (g->f2C != 0)) {
        RefObj* var = globInnerRef();
        RefObj* spC = var;
        if (var != 0) {
            refAdd(var);
        }
        if (spC != 0) {
            fn_1_1BDDB4(spC);
        }
        if (spC != 0) {
            refRelease(spC);
        }
    }
}

extern "C" void fn_1_1A6530(s32 idx, s32 val) {
    if (lbl_1_bss_4C070 == 0) {
        return;
    }
    nodeAt(idx)->f4 = val;
    s32 st1[2];
    fn_1_1B9770(nodeAt(idx), st1);
    if (st1[0] == 1) {
        return;
    }
    if (st1[0] < 1) {
        return;
    }
    if (st1[0] >= 3) {
        return;
    }
    s32 saved1 = nodeAt(idx)->f4 + 1;
    if (lbl_1_bss_4C070 != 0) {
        nodeAt(st1[1])->f4 = 0;
        s32 st2[2];
        fn_1_1B9770(nodeAt(st1[1]), st2);
        if ((st2[0] != 1) && (st2[0] >= 1) && (st2[0] < 3)) {
            s32 savedChild = nodeAt(st1[1])->f4 + 1;
            if (lbl_1_bss_4C070 != 0) {
                nodeAt(st2[1])->f4 = 0;
                s32 st3[2];
                fn_1_1B9770(nodeAt(st2[1]), st3);
                if ((st3[0] != 1) && (st3[0] >= 1) && (st3[0] < 3)) {
                    s32 gc = nodeAt(st2[1])->f4 + 1;
                    fn_1_1A6530(st3[1], 0);
                    fn_1_1A6530(st2[1], gc);
                }
            }
            if (lbl_1_bss_4C070 != 0) {
                nodeAt(st1[1])->f4 = savedChild;
                s32 st4[2];
                fn_1_1B9770(nodeAt(st1[1]), st4);
                if ((st4[0] != 1) && (st4[0] >= 1) && (st4[0] < 3)) {
                    fn_1_1A6530(st4[1], 0);
                    fn_1_1A6530(st1[1], nodeAt(st1[1])->f4 + 1);
                }
            }
        }
    }
    if (lbl_1_bss_4C070 == 0) {
        return;
    }
    nodeAt(idx)->f4 = saved1;
    s32 st5[2];
    fn_1_1B9770(nodeAt(idx), st5);
    if (st5[0] == 1) {
        return;
    }
    if (st5[0] < 1) {
        return;
    }
    if (st5[0] >= 3) {
        return;
    }
    s32 savedTop = nodeAt(idx)->f4 + 1;
    if (lbl_1_bss_4C070 != 0) {
        nodeAt(st5[1])->f4 = 0;
        s32 st6[2];
        fn_1_1B9770(nodeAt(st5[1]), st6);
        if ((st6[0] != 1) && (st6[0] >= 1) && (st6[0] < 3)) {
            s32 gc = nodeAt(st5[1])->f4 + 1;
            fn_1_1A6530(st6[1], 0);
            fn_1_1A6530(st5[1], gc);
        }
    }
    if (lbl_1_bss_4C070 == 0) {
        return;
    }
    nodeAt(idx)->f4 = savedTop;
    s32 st7[2];
    fn_1_1B9770(nodeAt(idx), st7);
    if (st7[0] == 1) {
        return;
    }
    if (st7[0] < 1) {
        return;
    }
    if (st7[0] >= 3) {
        return;
    }
    fn_1_1A6530(st7[1], 0);
    fn_1_1A6530(idx, nodeAt(idx)->f4 + 1);
}

extern "C" s32 fn_1_1A68A8(Screen* obj) {
    for (;;) {
        H9770* node = obj->f3C[obj->f40 - 1];
        s32 st[2];
        fn_1_1B9770(node, st);
        if (st[0] == 1) {
            return st[1];
        }
        if ((st[0] >= 1) && (st[0] < 3)) {
            fn_1_1A6530(st[1], 0);
            obj->f3C[obj->f40 - 1]->f4 = obj->f3C[obj->f40 - 1]->f4 + 1;
        }
        if (st[0] != 2) {
            return -1;
        }
    }
}

static inline void installBlock(Screen* obj, RefObj* sp14) {
    if ((fn_1_1A1C64(*(void**)((char*)sp14 + 0x24), lbl_1_bss_4C070->f44, 0, 0, 0) != 0) &&
        (lbl_1_bss_4C070 != 0) && (lbl_1_bss_4C070->b08 == 0)) {
        bddBlock();
    }
    {
        RefObj* sp10 = sp14;
        refAdd(sp10);
        fn_1_1BF924(obj->f04, (void**)&sp10);
        refRelease(sp10);
    }
}

extern "C" s32 fn_1_1A6950(Screen* obj) {
    obj->f3C[obj->f40 - 1]->f4 = 0;
    s32 idx = fn_1_1A68A8(obj);
    if (idx == -1) {
        return 0;
    }
    if ((obj->f2C != 0) && (*(void**)((char*)obj->f2C + 4) != 0)) {
        fn_1_1A8340(obj, obj->f2C);
    }
    obj->f2C = obj->f34[idx];
    obj->f30 = obj->f3C[obj->f40 - 1]->f4 - 1;
    fn_1_1A9D40(obj, obj->f2C);
    RefObj* sp14 = *(RefObj**)((char*)obj->f2C + 4);
    refAdd(sp14);
    installBlock(obj, sp14);
    fn_1_1A6C64(obj);
    fn_1_1CA7AC(lbl_1_bss_4FD8C);
    refRelease(sp14);
    return 1;
}

extern "C" s32 fn_1_1A6BD8(void** arg0) {
    RefObj* sp8 = (RefObj*)*arg0;
    refAdd(sp8);
    s32 r = fn_1_1BF924(lbl_1_bss_4C070->f04, (void**)&sp8);
    refRelease(sp8);
    return r;
}

extern "C" void fn_1_1A6C64(Screen* obj) {
    obj->f18 = -1;
    obj->f1C = -1;
    obj->b20 = 0;
    obj->b21 = 0;
}

extern "C" void fn_1_1A6C80(Screen* obj, void* a1, s32 a2, s32 a3) {
    if ((fn_1_1B9A90((char*)obj + 0x2C, a1, a3) & 0xFF) != 0) {
        if (obj->f2C != 0) {
            fn_1_1A8340(obj, obj->f2C);
        }
        fn_1_1A9D40(obj, a1);
        obj->f2C = a1;
        obj->f30 = a2;
        RefObj* sp14 = *(RefObj**)((char*)a1 + 4);
        refAdd(sp14);
        installBlock(obj, sp14);
        refRelease(sp14);
    }
}

extern "C" u8 fn_1_1A6E9C(Screen* obj) {
    if ((*(u8*)((char*)*(void**)((char*)obj->f04 + 0xC) + 0xB4) != 0) ||
        (((u8)((s32 (*)(void*))(*(void***)obj->f14)[40])(obj->f14) & 0xFF) == 0)) {
        ((void (*)(void*))(*(void***)obj->f14)[23])(obj->f14);
        return 0;
    }
    s32 temp = obj->f18;
    u32 var30 = 0;
    s32 var31 = obj->f1C;
    if (temp == 1) {
        s32 buf[2];
        buf[0] = 0;
        buf[1] = -1;
        fn_1_1B9BBC(buf);
        if (buf[1] >= 0) {
            var31 = 0x7FFFFFFF;
            obj->f3C[obj->f40 - 1]->f4 = buf[1] + 1;
            obj->f18 = 0;
            var30 = (u32)buf[0];
        }
    } else if (temp >= 2) {
        obj->f3C[obj->f40 - 1]->f4 = temp - 2;
        obj->f18 = 0;
    }
    if (obj->f18 == 0) {
        if (var31 >= 0) {
            if (var31 != 0x7FFFFFFF) {
                var30 = (u32)obj->f34[var31];
            }
        } else {
            var30 = fn_1_1B9C18((char*)obj + 0x2C);
            if (var30 == 0) {
                s32 idx = fn_1_1A68A8(obj);
                if (idx < 0) {
                    return 0;
                }
                var30 = (u32)obj->f34[idx];
            }
        }
        fn_1_1CA628(lbl_1_bss_4FD8C, var30, obj->f3C[obj->f40 - 1]->f4 - 1, obj->b20, obj->b21);
    }
    return 1;
}

extern "C" void fn_1_1A7054() {
    RefObj* var = globInnerRef();
    RefObj* spC = var;
    if (var != 0) {
        refAdd(var);
    }
    if (spC != 0) {
        fn_1_1BFEA8(spC);
    }
    if (spC != 0) {
        refRelease(spC);
    }
}

extern "C" u8 fn_1_1A7140(Screen* obj) {
    RefObj* var31 = globInnerRef();
    if (var31 != 0) {
        void* temp26 = *(void**)((char*)var31 + 0x3C);
        if ((temp26 != 0) && (*(u8*)((char*)temp26 + 0x8C) == 0) &&
            (*(s32*)((char*)lbl_1_bss_4FD8C + 4) == 0)) {
            void* temp27 = *(void**)((char*)temp26 + 0x68);
            if (temp27 != 0) {
                f32 varf1 = *(f32*)((char*)temp27 + 0x38);
                s32 varr28 = *(s32*)((char*)temp27 + 0x34);
                if (varf1 == lbl_1_rodata_17098) {
                    Sub5C* sub = *(Sub5C**)((char*)*(void**)((char*)temp27 + 0x18) + 0x5C);
                    varf1 = sub->f70;
                    varr28 = sub->f6C;
                }
                if ((varf1 != lbl_1_rodata_17098) && (fn_1_1B0488(varr28, varf1) != 0)) {
                    void* temp27_2 = *(void**)((char*)temp27 + 0x3C);
                    void* temp29 = *(void**)((char*)*(void**)((char*)temp27 + 0x18) + 0x5C);
                    s32 sp24 = 0;
                    u8 sp8 = 0;
                    u8 varr26 = (u8)fn_1_1A1C64(temp29, lbl_1_bss_4C070->f44, &sp24, 0, &sp8);
                    if (sp8 == 0) {
                        u8 varflag = 0;
                        if ((fn_1_1A1C64(temp27_2, lbl_1_bss_4C070->f44, 0, 0, &sp8) != 0) || (varr26 != 0)) {
                            varflag = 1;
                        }
                        varr26 = varflag;
                        if ((sp8 == 0) && (sp24 < 0) &&
                            ((fn_1_1A1C64(temp29, lbl_1_bss_4C070->f44, 0, -sp24, 0) != 0) || (varflag != 0))) {
                            varr26 = 1;
                        }
                    }
                    if ((varr26 != 0) && (lbl_1_bss_4C070 != 0) && (lbl_1_bss_4C070->b08 == 0)) {
                        bddBlock();
                    }
                    fn_1_1B045C(varr28);
                }
            } else {
                Sub5C* sub = *(Sub5C**)((char*)temp26 + 0x5C);
                s32 idx = sub->f6C;
                if ((sub->f70 != lbl_1_rodata_17098) && (fn_1_1B0488(idx, sub->f70) != 0)) {
                    if ((fn_1_1A1C64(*(void**)((char*)temp26 + 0x5C), lbl_1_bss_4C070->f44, 0, 0, 0) != 0) &&
                        (lbl_1_bss_4C070 != 0) && (lbl_1_bss_4C070->b08 == 0)) {
                        bddBlock();
                    }
                    fn_1_1B045C(idx);
                }
            }
        }
    }
    if (*(s32*)obj->f2C != -1) {
        fn_1_1A0CB8(*(s32*)obj->f2C, (void*)(s32)obj->f44);
    }
    if (*(s32*)((char*)lbl_1_bss_4FD8C + 4) == 0) {
        if ((lbl_1_bss_4C070 != 0) && (lbl_1_bss_4C070->b08 == 0)) {
            bddBlock();
        }
        lbl_1_bss_4C07C = 0;
    } else {
        lbl_1_bss_4C07C = 1;
    }
    fn_1_1CA4C0(lbl_1_bss_4FD8C);
    if (lbl_1_bss_4F1B0 != 0) {
        fn_1_1C6CD8(lbl_1_bss_4F1B0);
    }
    if (obj->f50 != 0) {
        void* o50 = obj->f50;
        s32 r = ((s32 (*)(void*))(*(void***)((char*)o50 + 4))[7])(o50);
        if ((r & 0xFF) != 0) {
            ((void (*)(void*))(*(void***)((char*)o50 + 4))[6])(o50);
        }
    }
    if (var31 != 0) {
        fn_1_1BFECC(var31);
    }
    u8 active = fn_1_1A6E9C(obj);
    if (active != 0) {
        fn_1_1A6C64(obj);
    }
    return active;
}
