// REL unit .text 0x1EECB8..0x1EF064: global holder setup (lazy
// lbl_1_bss_58FD0 creation, the four-slot reference rotation through
// the +0x18 array, the +0x58/+0x68 clears), the three pooled values
// from lbl_1_data_2B260 fed to fn_80166B74/fn_80166BCC/fn_80166B24 and
// released as string handles, plus the teardown entry. Verified
// against the retail disassembly. Type and member names are
// placeholders.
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

struct Holder10 {
    u8 pad000[0x54];
    Rt* f54;          // +0x54
};

struct ObjC {
    u8 pad000[0x2C];
    void* f2C;        // +0x2C
};

struct SelfCB {
    u8 pad00[0xC];
    ObjC* fC;         // +0x0C
    Holder10* f10;    // +0x10
    Rt* f14;          // +0x14
};

extern "C" {
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
void* fn_8005A8B4(void* self);
void* fn_1_1E55C4(void* a);
void fn_1_1EDC40(void* a, s32 b);
u32 fn_80046988(s32 a);
u32 fn_8004679C(u32 a);
void* fn_800468DC(u32 a, void* b);
void fn_80166B74(void* a, void* b, void* c);
void fn_80166BCC(void* a, void* b, void* c);
void fn_80166B24(void* a, void* b);
extern void* lbl_1_bss_58FC0;
extern Rt* lbl_1_bss_58FD0;
extern u32 lbl_802333A8;
extern char lbl_1_data_2B260[];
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

static inline void releaseStr(void* p) {
    if (p) {
        Rt* h = (Rt*)((char*)p - 8);
        u32 n = h->rc - 1;
        h->rc = n;
        if (n == 0)
            fn_8006BD54(h->vt, h);
    }
}

static inline void* pooledValue(char* ptr) {
    if (lbl_802333A8 == 0) {
        u32 v = fn_80046988(0x10);
        if (v != 0)
            v = fn_8004679C(v);
        lbl_802333A8 = v;
    }
    return fn_800468DC(lbl_802333A8, ptr);
}

extern "C" void fn_1_1EECB8(SelfCB* arg0) {
    lbl_1_bss_58FC0 = arg0;
    if (lbl_1_bss_58FD0 == 0) {
        void* created = fn_8005A8B4(arg0);
        releaseRef(lbl_1_bss_58FD0);
        Rt* newObj = (Rt*)fn_1_1E55C4(created);
        lbl_1_bss_58FD0 = newObj;
        Holder10* holder = arg0->f10;
        keepRef(newObj);
        releaseRef(holder->f54);
        holder->f54 = newObj;
    }
    for (int i = 0; i < 4; i++) {
        Rt* tmp = arg0->f14;
        keepRef(tmp);
        void** slot = (void**)((char*)arg0->f10 + 0x18 + i * 4);
        releaseRef((Rt*)*slot);
        *slot = tmp;
    }
    fn_1_1EDC40(arg0->f10, 1);
    for (int i = 0; i < 4; i++) {
        *(void**)((char*)arg0->f10 + 0x68 + i * 4) = 0;
        *(void**)((char*)arg0->f10 + 0x58 + i * 4) = 0;
    }
    void* sp10 = pooledValue(lbl_1_data_2B260);
    void* spC = pooledValue(lbl_1_data_2B260 + 0xC);
    void* sp8 = pooledValue(lbl_1_data_2B260 + 0x18);
    ObjC* objc = arg0->fC;
    fn_80166B74(objc, objc->f2C, objc);
    fn_80166BCC(arg0->fC, sp10, arg0->f10);
    fn_80166BCC(arg0->fC, arg0->f10, spC);
    fn_80166B24(arg0->fC, arg0->f10);
    releaseStr(sp8);
    releaseStr(spC);
    releaseStr(sp10);
}

extern "C" void fn_1_1EEFF4(SelfCB* arg0) {
    fn_80166B74(arg0->fC, arg0->f10, 0);
    releaseRef(lbl_1_bss_58FD0);
    lbl_1_bss_58FD0 = 0;
}
