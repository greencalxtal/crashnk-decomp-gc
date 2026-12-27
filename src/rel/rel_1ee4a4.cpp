// REL unit .text 0x1EE4A4..0x1EE958: pooled-value wiring through
// fn_80166BCC, the front-pop loop over the +0xC object's +0x1C list
// into a fn_8015039C list, the fn_80166B24 pass, the four-slot
// recreation at +0x14/+0x224/+0x234, and the teardown releasing all
// three slots per index. Verified against the retail disassembly.
// Type and member names are placeholders.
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

struct List {
    u8 pad00[8];
    s32 count;        // +0x08
    s32 cap;          // +0x0C
    void** items;     // +0x10
};

struct Obj1C {
    u8 pad00[8];
    List* f8;         // +0x08
};

struct ObjC {
    u8 pad00[0x1C];
    Obj1C* f1C;       // +0x1C
};

struct SelfA4 {
    u8 pad00[0xC];
    ObjC* fC;         // +0x0C
    void* pad10;      // +0x10
    Rt* arr14[4];     // +0x14
    u8 pad24[0x224 - 0x24];
    Rt* arr224[4];    // +0x224
    Rt* arr234[4];    // +0x234
    u8 pad244[0x248 - 0x244];
    void* f248;       // +0x248
    void* f24C;       // +0x24C
    void* f250;       // +0x250
    void* f254;       // +0x254
};

extern "C" {
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
void* fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, void* item);
List* fn_8015039C(int pool);
void fn_80166B74(void* a, void* b);
void fn_80166B24(void* a, void* b);
void fn_80166BCC(void* a, void* b, void* c);
void fn_8002943C(void* out, void* a, s32 b);
Rt* fn_8009D340(void* a);
Rt* fn_8008829C(void* a);
u32 fn_80046988(s32 a);
u32 fn_8004679C(u32 a);
void* fn_800468DC(u32 a, void* b);
extern void* lbl_1_bss_58FB8;
extern u32 lbl_802333A8;
extern char lbl_1_data_2B0C8[];
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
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
    if (ptr == 0)
        return 0;
    if (lbl_802333A8 == 0) {
        u32 v = fn_80046988(0x10);
        if (v != 0)
            v = fn_8004679C(v);
        lbl_802333A8 = v;
    }
    return fn_800468DC(lbl_802333A8, ptr);
}

extern "C" void fn_1_1EE4A4(SelfA4* arg0) {
    void* sp18 = pooledValue(lbl_1_data_2B0C8);
    void* sp14 = pooledValue(lbl_1_data_2B0C8 + 0xC);
    void* sp10 = pooledValue(lbl_1_data_2B0C8 + 0x18);
    fn_80166BCC(arg0->fC, sp18, arg0->f248);
    fn_80166BCC(arg0->fC, arg0->f248, arg0->f24C);
    fn_80166BCC(arg0->fC, arg0->f24C, sp14);
    fn_80166BCC(arg0->fC, sp14, arg0->f250);
    fn_80166BCC(arg0->fC, arg0->f250, arg0->f254);
    fn_80166BCC(arg0->fC, arg0->f254, sp10);
    List* spC = fn_8015039C((int)fn_8005A8B4(arg0));
    for (;;) {
        Obj1C* obj = arg0->fC->f1C;
        if ((u32)obj->f8->count == 0)
            break;
        void* first = *obj->f8->items;
        fn_8005B9F8(spC, first);
        fn_80166B74(arg0->fC, first);
        void* sp8;
        fn_8002943C(&sp8, obj, 0);
    }
    for (int i = 0; i < spC->count; i++)
        fn_80166B24(arg0->fC, spC->items[i]);
    for (int i = 0; i < 4; i++) {
        void* created = fn_8005A8B4(arg0);
        releaseRef(arg0->arr14[i]);
        arg0->arr14[i] = fn_8009D340(created);
        created = fn_8005A8B4(arg0);
        releaseRef(arg0->arr224[i]);
        arg0->arr224[i] = fn_8008829C(created);
        created = fn_8005A8B4(arg0);
        releaseRef(arg0->arr234[i]);
        arg0->arr234[i] = fn_8008829C(created);
    }
    lbl_1_bss_58FB8 = arg0;
    releaseRef((Rt*)spC);
    releaseStr(sp10);
    releaseStr(sp14);
    releaseStr(sp18);
}

extern "C" void fn_1_1EE874(SelfA4* arg0) {
    for (int i = 0; i < 4; i++) {
        releaseRef(arg0->arr14[i]);
        arg0->arr14[i] = 0;
        releaseRef(arg0->arr224[i]);
        arg0->arr224[i] = 0;
        releaseRef(arg0->arr234[i]);
        arg0->arr234[i] = 0;
    }
    lbl_1_bss_58FB8 = 0;
}
