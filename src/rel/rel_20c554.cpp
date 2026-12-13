// REL unit .text 0x20C554..0x20CA1C: mode setter (fn_1_20C554) and the
// meta/list registration builder (fn_1_20C568). Verified against the
// retail disassembly (fn_80100948 and the factory helpers take the
// fn_8004E1C0() pool result in r3; fn_8005B9F8 takes list+item).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and releases; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;

struct Rt { void** vt; u32 rc; };

struct Vt58 {
    u8 pad000[0x58];
    void (*slot58)(void* self, s16 a);   // +0x58
};

struct Vt74 {
    u8 pad000[0x74];
    void (*slot74)(void* self, s32 a);   // +0x74
    void (*slot78)(void* self, s32 a);   // +0x78
};

struct Self554 {
    u8 pad00[0x60];
    s32 f60;   // +0x60
    u8 pad64[0x70 - 0x64];
    s32 f70;   // +0x70
};

struct Holder {
    u8 pad00[0x24];
    u32 f24;   // +0x24
};

struct ObjC8 {
    void** vt;   // +0x00
    u32 rc;      // +0x04
    u8 pad08[0x0C - 8];
    u8 byteC;    // +0x0C
};

extern "C" {
void fn_800590E4(void* p);
void fn_8005B9F8(void* list, Rt* item);
void* fn_8004E1C0();
void* fn_80100948(void* pool);
void fn_801361BC(void* self, void* meta, void* fn, void* slot);
Rt* fn_8008829C(void* pool);
Rt* fn_80086BA8(void* pool);
Rt* fn_8009878C(void* pool);
Rt* fn_8009A8B4(void* pool);
Rt* fn_8009ACD8(void* pool);
ObjC8* fn_1_20B45C(void* pool);
void fn_1_20A84C();
void fn_1_20B128();
void fn_1_20BDD4();
extern void* lbl_1_bss_5C9F4;
extern void* lbl_1_bss_5CA08;
extern Rt* lbl_1_bss_5CDAC;
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

static inline void call58(Rt* o, s16 a) {
    ((Vt58*)o->vt)->slot58(o, a);
}

static inline void call74(Rt* o, s32 a) {
    ((Vt74*)o->vt)->slot74(o, a);
}

extern "C" void fn_1_20C554(Self554* arg0, s32 arg1) {
    arg0->f70 = arg1;
    if (arg1 != 3)
        arg0->f60 = arg1;
}

extern "C" void fn_1_20C568() {
    Rt* sp1C = 0;
    Rt* sp18 = 0;
    Rt* sp14 = 0;
    Rt* sp10 = 0;
    fn_8004E1C0();
    Rt* spC = (Rt*)fn_80100948(fn_8004E1C0());
    if (lbl_1_bss_5C9F4 == 0 || (((Holder*)lbl_1_bss_5C9F4)->f24 & 4) == 0)
        fn_1_20A84C();
    fn_801361BC(spC, lbl_1_bss_5C9F4, (void*)fn_1_20BDD4, &lbl_1_bss_5C9F4);
    if (lbl_1_bss_5CA08 == 0 || (((Holder*)lbl_1_bss_5CA08)->f24 & 4) == 0)
        fn_1_20B128();
    fn_801361BC(spC, lbl_1_bss_5CA08, (void*)fn_1_20BDD4, &lbl_1_bss_5CA08);
    void* pool = fn_8004E1C0();
    releaseRef(lbl_1_bss_5CDAC);
    lbl_1_bss_5CDAC = (Rt*)fn_8008829C(pool);
    for (s16 i = 0; i < 3; i++) {
        void* p2 = fn_8004E1C0();
        releaseRef(sp1C);
        sp1C = fn_8009ACD8(p2);
        call74(sp1C, 1);
        call58(sp1C, i);
        fn_8005B9F8(lbl_1_bss_5CDAC, sp1C);
    }
    {
        void* p2 = fn_8004E1C0();
        releaseRef(sp10);
        sp10 = fn_8009878C(p2);
        ((Vt74*)sp10->vt)->slot78(sp10, 0);
        call58(sp10, 0);
        fn_8005B9F8(lbl_1_bss_5CDAC, sp10);
    }
    {
        void* p2 = fn_8004E1C0();
        releaseRef(sp18);
        sp18 = fn_80086BA8(p2);
        call74(sp18, 0);
        fn_8005B9F8(lbl_1_bss_5CDAC, sp18);
    }
    for (s16 i = 1; i < 3; i++) {
        void* p2 = fn_8004E1C0();
        releaseRef(sp10);
        sp10 = fn_8009878C(p2);
        call58(sp10, i);
        call74(sp10, 3);
        fn_8005B9F8(lbl_1_bss_5CDAC, sp10);
        void* p3 = fn_8004E1C0();
        releaseRef(sp14);
        sp14 = fn_8009A8B4(p3);
        call58(sp14, i);
        call74(sp14, 1);
        fn_8005B9F8(lbl_1_bss_5CDAC, sp14);
    }
    ObjC8* last = fn_1_20B45C(fn_8004E1C0());
    last->byteC = 1;
    fn_8005B9F8(lbl_1_bss_5CDAC, (Rt*)last);
    releaseRef((Rt*)last);
    releaseRef(spC);
    releaseRef(sp10);
    releaseRef(sp14);
    releaseRef(sp18);
    releaseRef(sp1C);
}
