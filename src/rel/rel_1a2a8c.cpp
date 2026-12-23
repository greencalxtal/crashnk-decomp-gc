// REL unit .text 0x1A2A8C..0x1A3D6C (GUI screen globals):
//   fn_1_1A2A8C/fn_1_1A2B38: bounds-checked indexed/name lookup in
//     the glob+0x48 string table.
//   fn_1_1A2AF4: scale a point by (glob+4)/640, (glob+8)/480.
//   fn_1_1A2C54(arg): glob->f2C == fn_1_1A4574(arg, 0) (arg passed
//     through in r3).
//   fn_1_1A2CC4: glob->f2C->f4 copy (addref/release dance).
//   fn_1_1A2D64: glob-idle gate -> BDDB4 block.
//   fn_1_1A2E6C: if *4FD8C+4 == 0 and fn_1_1A2EDC(1,1,arg1), run
//     fn_1_1A4574(arg0, glob+0x1C).
//   fn_1_1A2EDC/fn_1_1A3020/fn_1_1A3124: idle-state setters (f18=-1,
//     f1C=-1, b20=b21=0) with the pre_race-suppressed
//     fn_1_1031B8(*43CDC, name, 0,0,0, *17090, *17094) event.
//   fn_1_1A317C(holder): fn_1_1A1C64(holder, glob->f44, 0,0,0) gate
//     -> BDDB4 block.
//   fn_1_1A32AC(arg0, arg1): triple fn_1_1A1C64 check (arg0 with
//     out-idx/flag, arg1, then arg0 at -outIdx) -> BDDB4 block.
//   fn_1_1A349C: glob->b64 = 1.
//   fn_1_1A34B4(arg0): clears b11; when b64 set and *4FD8C+4 == 0,
//     fn_1_1BE8E4(globRef->f3C) when present, clears b64.
//   fn_1_1A359C: main advance: finds the glob->f4C entry in the
//     +0x44 table (twice), sscanf's its string for the index, walks
//     fn_1_1C022C entries for the (1<<idx) mask bit, installs the
//     match at var+0x3C (fn_1_1BE8E4), then the f3C/b8C sub-object
//     dispatch (slot 0x50, pre_race back event, fn_8005A5AC gate,
//     two A1C64-check paths ending in fn_1_1BB4C4).
//
// Call arguments checked per call site against retail asm:
// fn_1_1BDDB4(spC) takes the stack ref; fn_1_1A1C64(holder, glob44,
// out, start, flag) positions; fn_1_1031B8(ctx, name, 0,0,0, f, f).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// scheduling/register allocation differs (W8 rel-gui).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct RefObj {
    u32 pad0;
    u32 refs; // 0x04
};

struct Holder2C {
    u8 pad00[4];
    RefObj* f4; // 0x04
};

struct StrCont {
    u8 pad00[4];
    char** array; // 0x04
    u8 pad08[8];
    s32 count; // 0x10
};

struct Glob {
    u8 pad00[4];
    void* f04; // 0x04
    u8 b08;    // 0x08
    u8 pad09[0xF];
    s32 f18; // 0x18
    s32 f1C; // 0x1C
    u8 b20;  // 0x20
    u8 b21;  // 0x21
    u8 pad22[0xA];
    Holder2C* f2C; // 0x2C
    u8 pad30[0xC];
    u8 pad3C[4];
    u8 pad40[4];
    void* f44; // 0x44 container
    StrCont* f48; // 0x48 string table
    s32 f4C; // 0x4C id
    u8 pad50[0x14];
    u8 b64; // 0x64
};

struct EntryC {
    s32 id;  // 0x00
    s32 val; // 0x04 string ptr
    u8 flag; // 0x08
    u8 pad9[3];
};

struct Cont44 {
    u8 pad00[4];
    EntryC* array; // 0x04
    u8 pad08[8];
    s32 count; // 0x10
};

struct CurObj {
    u8 pad00[0x3C];
    void* f3C; // 0x3C
};

struct Screen34 {
    u8 pad00[0x11];
    u8 b11;  // 0x11
    u8 pad12[0x52];
    u8 b64; // 0x64
};

extern "C" {
extern Glob* lbl_1_bss_4C070;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_43CDC;
extern u32 lbl_1_bss_C50C;
extern void* lbl_1_bss_4FD8C;
extern s32 lbl_1_bss_4AACC;
extern f32 lbl_1_bss_4C074;
extern f32 lbl_1_rodata_17088;
extern f32 lbl_1_rodata_1708C;
extern f32 lbl_1_rodata_17090;
extern f32 lbl_1_rodata_17094;
extern char lbl_1_data_24950[];
extern char lbl_1_data_24A14[];
extern char lbl_1_data_24A20[];
extern char lbl_1_data_24A2C[];
void fn_800590E4(void* p);
s32 strcmp(const char* a, const char* b);
s32 sscanf(const char* s, const char* fmt, s32* out);
s32 fn_1_1A4574(void* a, void* b);
u8 fn_1_3BAC8(u32 a);
void fn_1_1031B8(void* ctx, void* name, s32 a, s32 b, s32 c, f32 x, f32 y);
s32 fn_1_1A1C64(void* holder, void* ctx, s32* outIdx, s32 start, u8* flagOut);
void fn_1_1BDDB4(void* a);
void fn_1_1BE8E4(void* a);
void* fn_1_1C022C(void* holder, s32 idx);
u8 fn_8005A5AC(void* a, s32 meta);
void fn_1_1BB4C4(void* a, s32 b);
u8 fn_1_1A2EDC(u8 a, u8 b, u8 c);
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
    if ((g != 0) && (g->b08 == 0) && (g->f2C != 0)) {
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

static inline s32 globIdle(Glob* g) {
    return (g->f18 == -1) && (g->f1C == -1) && (g->b20 == 0) && (g->b21 == 0);
}

static inline s32 notPreRace() {
    s32 flag = 1;
    u32 v = lbl_1_bss_C50C;
    if ((v != 0) && (fn_1_3BAC8(v) != 0) && (strcmp((char*)v + 0x630, lbl_1_data_24A14) == 0)) {
        flag = 0;
    }
    return flag;
}

static inline u8 a1c64Check(void* h1, void* h2) {
    s32 outIdx = 0;
    u8 flag = 0;
    u8 res = (u8)fn_1_1A1C64(h1, lbl_1_bss_4C070->f44, &outIdx, 0, &flag);
    if (flag == 0) {
        u8 flag2 = 0;
        if ((fn_1_1A1C64(h2, lbl_1_bss_4C070->f44, 0, 0, &flag) != 0) || (res != 0)) {
            flag2 = 1;
        }
        res = flag2;
        if ((flag == 0) && (outIdx < 0) &&
            ((fn_1_1A1C64(h1, lbl_1_bss_4C070->f44, 0, -outIdx, 0) != 0) || (flag2 != 0))) {
            res = 1;
        }
    }
    return res;
}

extern "C" void* fn_1_1A2A8C(s32 idx) {
    Glob* g = lbl_1_bss_4C070;
    if ((g == 0) || (g->f48 == 0)) {
        return 0;
    }
    char** p = 0;
    if ((idx >= 0) && (idx < g->f48->count)) {
        p = &g->f48->array[idx];
    }
    if (p == 0) {
        return 0;
    }
    return *p;
}

extern "C" void fn_1_1A2AF4(f32* x, f32* y) {
    *x *= lbl_1_bss_4C074 / lbl_1_rodata_17088;
    *y *= (&lbl_1_bss_4C074)[1] / lbl_1_rodata_1708C;
}

extern "C" void* fn_1_1A2B38(char* name) {
    Glob* g = lbl_1_bss_4C070;
    if ((g == 0) || (g->f48 == 0)) {
        return 0;
    }
    s32 idx = -1;
    if (name != 0) {
        for (s32 i = 0; i < g->f48->count; i++) {
            if (strcmp(g->f48->array[i], name) == 0) {
                idx = i;
                break;
            }
        }
    }
    if (idx == -1) {
        return name;
    }
    if ((idx >= 0) && (idx < g->f48->count)) {
        return g->f48->array[idx];
    }
    return 0;
}

extern "C" s32 fn_1_1A2C54(void* arg) {
    Glob* g = lbl_1_bss_4C070;
    if (g == 0) {
        return 0;
    }
    if (g->f2C == 0) {
        return 0;
    }
    return (s32)g->f2C == fn_1_1A4574(arg, 0);
}

extern "C" void* fn_1_1A2CC4() {
    Glob* g = lbl_1_bss_4C070;
    if (g == 0) {
        return 0;
    }
    if (g->f2C == 0) {
        return 0;
    }
    return globInnerRef();
}

extern "C" void fn_1_1A2D64() {
    Glob* g = lbl_1_bss_4C070;
    if ((g != 0) && (g->b08 == 0)) {
        bddBlock();
    }
}

extern "C" void fn_1_1A2E6C(s32 arg0, u8 arg1) {
    if ((*(s32*)((char*)lbl_1_bss_4FD8C + 4) == 0) && (fn_1_1A2EDC(1, 1, arg1) != 0)) {
        fn_1_1A4574((void*)(s32)arg0, (char*)lbl_1_bss_4C070 + 0x1C);
    }
}

extern "C" u8 fn_1_1A2EDC(u8 arg0, u8 arg1, u8 arg2) {
    Glob* g = lbl_1_bss_4C070;
    u8 ok = 0;
    if (globIdle(g)) {
        ok = 1;
    }
    if (ok != 0) {
        g->f18 = 0;
        g->b20 = arg1;
        g->b21 = arg2;
        if ((arg0 == 0) && (*(s32*)((char*)lbl_1_bss_28B0 + 0x60) != 0xB)) {
            if (notPreRace() != 0) {
                fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_24A20, 0, 0, 0,
                            lbl_1_rodata_17090, lbl_1_rodata_17094);
            }
        }
        return 1;
    }
    return 0;
}

extern "C" void fn_1_1A3020() {
    Glob* g = lbl_1_bss_4C070;
    u8 ok = 0;
    if (globIdle(g)) {
        ok = 1;
    }
    if (ok != 0) {
        g->f18 = 1;
        if (notPreRace() != 0) {
            fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_24A2C, 0, 0, 0,
                        lbl_1_rodata_17090, lbl_1_rodata_17094);
        }
    }
}

extern "C" void fn_1_1A3124(s32 arg0) {
    Glob* g = lbl_1_bss_4C070;
    u8 ok = 0;
    if (globIdle(g)) {
        ok = 1;
    }
    if (ok != 0) {
        g->f18 = arg0 + 2;
    }
}

extern "C" void fn_1_1A317C(void* holder) {
    if ((fn_1_1A1C64(holder, lbl_1_bss_4C070->f44, 0, 0, 0) != 0) &&
        (lbl_1_bss_4C070 != 0) && (lbl_1_bss_4C070->b08 == 0)) {
        bddBlock();
    }
}

extern "C" void fn_1_1A32AC(void* arg0, void* arg1) {
    if ((a1c64Check(arg0, arg1) != 0) && (lbl_1_bss_4C070 != 0) && (lbl_1_bss_4C070->b08 == 0)) {
        bddBlock();
    }
}

extern "C" void fn_1_1A349C() {
    lbl_1_bss_4C070->b64 = 1;
}

extern "C" void fn_1_1A34B4(Screen34* arg0) {
    arg0->b11 = 0;
    if ((arg0->b64 != 0) && (*(s32*)((char*)lbl_1_bss_4FD8C + 4) == 0)) {
        RefObj* var = 0;
        Glob* g = lbl_1_bss_4C070;
        if (g != 0) {
            var = globInnerRef();
        }
        if ((var != 0) && (*(void**)((char*)var + 0x3C) != 0)) {
            fn_1_1BE8E4(*(void**)((char*)var + 0x3C));
        }
        arg0->b64 = 0;
    }
}

extern "C" void fn_1_1A359C() {
    RefObj* var30 = globInnerRef();
    if (var30 == 0) {
        return;
    }
    s32 var28;
    {
        Glob* g = lbl_1_bss_4C070;
        if ((g == 0) || (g->f44 == 0)) {
            var28 = -1;
        } else {
            Cont44* cont = (Cont44*)g->f44;
            s32 want = g->f4C;
            u8 foundFlag = 0;
            for (s32 i = 0; i < cont->count; i++) {
                if (cont->array[i].id == want) {
                    foundFlag = cont->array[i].flag;
                    break;
                }
            }
            if (foundFlag == 0) {
                var28 = -1;
            } else {
                u8 flag2 = 0;
                s32 strVal = 0;
                for (s32 i = 0; i < cont->count; i++) {
                    EntryC* e = &cont->array[i];
                    if (e->id == want) {
                        if (e->flag == 0) {
                            flag2 = 0;
                        } else {
                            strVal = e->val;
                            flag2 = 1;
                        }
                        break;
                    }
                }
                if (flag2 == 0) {
                    var28 = -1;
                } else {
                    s32 parsed = 0;
                    sscanf((const char*)strVal, lbl_1_data_24950 + 0xC0, &parsed);
                    var28 = parsed - 1;
                }
            }
        }
    }

    CurObj* curObj = (CurObj*)var30;
    for (s32 idx = 0;; idx++) {
        RefObj* cand = (RefObj*)fn_1_1C022C(var30, idx);
        if (cand == 0) {
            break;
        }
        u32 mask = *(u32*)((char*)cand + 0x60);
        if ((mask != 0) && (((1 << var28) & (s32)mask) != 0)) {
            refAdd(cand);
            refRelease((RefObj*)curObj->f3C);
            curObj->f3C = cand;
            fn_1_1BE8E4(cand);
            break;
        }
    }

    void* cur = curObj->f3C;
    if (cur == 0) {
        return;
    }
    void* var29_2;
    if (*(u8*)((char*)cur + 0x8C) != 0) {
        if ((var28 >= 0) && ((u32)var28 < 4U)) {
            var29_2 = *(void**)((char*)cur + 0x6C + var28 * 4);
        } else {
            var29_2 = 0;
        }
    } else {
        var29_2 = *(void**)((char*)cur + 0x68);
    }
    if (var29_2 == 0) {
        u8 r = ((u8 (*)(void*))(*(void***)cur)[20])(cur);
        if (r != 0) {
            Glob* g = lbl_1_bss_4C070;
            if (globIdle(g)) {
                g->f18 = 1;
                if (notPreRace() != 0) {
                    fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_24950 + 0xDC, 0, 0, 0,
                                lbl_1_rodata_17090, lbl_1_rodata_17094);
                }
            }
        }
        return;
    }
    if (fn_8005A5AC(var29_2, lbl_1_bss_4AACC) == 0) {
        return;
    }
    void* temp10 = *(void**)((char*)var29_2 + 0x10);
    if ((*(u8*)((char*)var29_2 + 0x6C) != 0) && (*(u8*)((char*)temp10 + 0x24) != 0)) {
        void* h1 = (char*)*(void**)((char*)*(void**)((char*)var29_2 + 0x18) + 0x5C) + 0x24;
        void* h2 = *(void**)((char*)var29_2 + 0x48);
        if (a1c64Check(h1, h2) != 0) {
            bddBlock();
        }
        *(u8*)((char*)var29_2 + 0x6D) = 0;
        fn_1_1BB4C4(temp10, 0);
        return;
    }
    {
        void* h1 = (char*)*(void**)((char*)*(void**)((char*)var29_2 + 0x18) + 0x5C) + 0xC;
        void* h2 = *(void**)((char*)var29_2 + 0x40);
        if (a1c64Check(h1, h2) != 0) {
            bddBlock();
        }
    }
}
