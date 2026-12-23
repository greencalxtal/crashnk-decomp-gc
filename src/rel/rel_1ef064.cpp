// REL unit .text 0x1EF064..0x1EF438: two filtered forwards (slot
// 0x80 / fn_80112E94 on the first meta match, fn_80112E94 on the
// second) returning 1/0 and the fn_8011318C != -1 variants, plus the
// drain loop over the +0x1C list count through fn_8011302C.
// Verified against the retail disassembly. Type and member names
// are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Rt {
    void** vt;
    u32 rc;
};

struct ArgObj {
    u8 pad00[0x14];
    void* f14;        // +0x14
    u8 byte18;        // +0x18
    u8 pad19[0x1C - 0x19];
    void* f1C;        // +0x1C
};

struct Self64 {
    u8 pad00[0x14];
    void* f14;        // +0x14
};

struct Vt80 {
    u8 pad000[0x80];
    void (*slot80)(void* self, s32 a, void* b); // +0x80
};

extern "C" {
void fn_800590E4(void* p);
unsigned char fn_8005A5AC(void* object, void* meta);
void fn_80112E94(void* a, void* b);
s32 fn_8011318C(void* a, void* b);
void fn_8011302C(Rt** out, void* a, s32 b);
extern void* lbl_1_bss_58F28;
extern void* lbl_802413B0;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

static inline Rt* castFilter(Rt* p, void* meta) {
    Rt* node = 0;
    if (p && fn_8005A5AC(p, meta) != 0)
        node = p;
    return node;
}

extern "C" s32 fn_1_1EF064(Self64* arg0, Rt* arg1) {
    if (fn_8005A5AC(arg1, lbl_1_bss_58F28) != 0) {
        Rt* spC = castFilter(arg1, lbl_1_bss_58F28);
        keepRef(spC);
        ArgObj* aobj = (ArgObj*)spC;
        if (aobj->byte18 == 1) {
            ((Vt80*)*(void***)arg0->f14)->slot80(arg0->f14, 0, aobj->f1C);
        } else {
            fn_80112E94(arg0->f14, aobj->f1C);
        }
        releaseRef(spC);
        return 1;
    }
    if (fn_8005A5AC(arg1, lbl_802413B0) != 0) {
        Rt* sp8 = castFilter(arg1, lbl_802413B0);
        keepRef(sp8);
        fn_80112E94(arg0->f14, ((ArgObj*)sp8)->f14);
        releaseRef(sp8);
        return 0;
    }
    return 0;
}

extern "C" s32 fn_1_1EF210(Self64* arg0, Rt* arg1) {
    if (fn_8005A5AC(arg1, lbl_1_bss_58F28) != 0) {
        Rt* spC = castFilter(arg1, lbl_1_bss_58F28);
        keepRef(spC);
        s32 result = fn_8011318C(arg0->f14, ((ArgObj*)spC)->f1C) != -1;
        releaseRef(spC);
        return result;
    }
    if (fn_8005A5AC(arg1, lbl_802413B0) != 0) {
        Rt* sp8 = castFilter(arg1, lbl_802413B0);
        keepRef(sp8);
        s32 result = fn_8011318C(arg0->f14, ((ArgObj*)sp8)->f14) != -1;
        releaseRef(sp8);
        return result;
    }
    return 0;
}

extern "C" void fn_1_1EF3B0(Self64* arg0) {
    for (;;) {
        void* obj = *(void**)((char*)arg0->f14 + 0x1C);
        s32 n = obj ? *(s32*)((char*)obj + 8) : 0;
        if (n <= 0)
            break;
        Rt* sp8 = 0;
        fn_8011302C(&sp8, arg0->f14, 0);
        releaseRef(sp8);
    }
}
