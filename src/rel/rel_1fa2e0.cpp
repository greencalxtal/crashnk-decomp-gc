// REL unit .text 0x1FA2E0..0x1FA4A4: gated slot dispatch
// (fn_1_1FA2E0), its fn_8005A5AC-style callback (fn_1_1FA394) and the
// registration pair (fn_1_1FA3E4/fn_1_1FA460). Verified against the
// retail disassembly (fn_801361BC is called with the fn_80100948
// result in r3 plus the meta/callback/slot registers; the DOL callee
// reads only its first argument).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Rt { void** vt; u32 rc; };

struct Vt98 {
    u8 pad000[0x64];
    void (*slot64)(void* self, s32 a, s32 b);          // +0x64
    u8 pad68[0x94 - 0x68];
    s32 (*slot94)(void* self, s32 a);                  // +0x94
    s32 (*slot98)(void* self, s32 a);                  // +0x98
    void (*slot9C)(void* self);                        // +0x9C
    void (*slotA0)(void* self, s32 a, void* b);        // +0xA0
};

struct ArgA2E0 {
    void** vt;             // +0x00
    u8 pad04[0x54 - 4];
    u8 byte54;             // +0x54
};

extern "C" {
void fn_800590E4(void* p);
void* fn_800A22E0();
void* fn_80100948(s32 zero);
void fn_801361BC(void* self, void* meta, void* fn, void* slot);
void fn_8004E1C0();
extern void* lbl_1_bss_59E04;
extern void* lbl_1_bss_5A1E4;
extern u8 lbl_1_bss_5A1E8;
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

extern "C" s32 fn_1_1FA2E0(ArgA2E0* arg0, s32 arg1) {
    s32 result;
    if (arg0->byte54 == 0) {
        Vt98* vt = (Vt98*)arg0->vt;
        vt->slot9C(arg0);
        result = vt->slot98(arg0, arg1);
        vt->slot64(arg0, 0xC, 0);
    }
    ((Vt98*)arg0->vt)->slotA0(arg0, arg1, lbl_1_bss_5A1E4);
    return result;
}

extern "C" s32 fn_1_1FA394(s32 arg0, void* arg1) {
    if (lbl_1_bss_5A1E8 == 1)
        return 0;
    return ((Vt98*)*(void***)arg1)->slot94(arg1, arg0);
}

extern "C" void fn_1_1FA3E4() {
    Rt* sp8 = (Rt*)fn_80100948(0);
    fn_801361BC(sp8, lbl_1_bss_59E04, (void*)fn_1_1FA394, &lbl_1_bss_59E04);
    fn_8004E1C0();
    lbl_1_bss_5A1E4 = fn_800A22E0();
    releaseRef(sp8);
}

extern "C" void fn_1_1FA460() {
    releaseRef((Rt*)lbl_1_bss_5A1E4);
}
