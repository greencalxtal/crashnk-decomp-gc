// REL unit .text 0x8..0x324 (boot entry and engine start-up).
//
// fn_1_8 is the function _prolog calls after the static initializers: it
// carves the GameCube arena for the engine heap, initialises the engine, runs
// fn_1_208, then builds the boot memory manager (fn_1_344) in the allocator
// arena at lbl_1_bss_894, runs fn_1_760 on it (the REL boot step that calls
// fn_1_4030, "initIGMemPools") and tears it down again.
//
// fn_1_208 initialises the engine memory subsystem and ends with the two
// calls that create lbl_1_bss_894: fn_1_3DB0 (start time) and fn_1_3DEC
// (allocator arena). That is why lbl_1_bss_894 has no writer of its own: it is
// lbl_1_bss_760 + 0x134, written by fn_1_3DEC.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct VObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);   // 0x1C
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(void* p);        // 0x2C
};

extern "C" {
extern char lbl_1_data_0[];
extern u32 lbl_1_data_548;
extern void* lbl_1_bss_730;
extern VObj* lbl_1_bss_894;
extern u8 lbl_1_bss_48BB8;
extern u8 lbl_801FAC9A;
extern u8 lbl_801FAC9D;
extern void* lbl_801FBB98;
extern void* lbl_802333A8;
extern void* lbl_80233368;

void* OSGetArenaLo();
void* OSGetArenaHi();
void OSSetArenaLo(void* lo);
void* OSInitAlloc(void* lo, void* hi, int align);
void* OSCreateHeap(void* start, void* end);
void fn_800795F4(const char* fmt, ...);
void OSSetCurrentHeap(void* heap);
void fn_1_215688(u32 a, u32 b);
void fn_1_4CC64(void* a, void* b);
void fn_80052560(void* p);
void fn_8001CC74(void* p);
void fn_1_23D760(int v);
void fn_8001CA00(int v);
void fn_1_208();
void fn_1_324();
void fn_8001CAD8();
void fn_1_5E8(void* p, int v);
void* fn_1_344(void* self, VObj* alloc);
void fn_1_760(void* mgr, void* a, void* b);
void fn_1_0();

void* fn_8004E1C0();
void* fn_8005DC80();
void* fn_80046988(u32 size);
void* fn_8004679C(void* p);
void* fn_800468DC(void* table, void* key);
void fn_80054CEC(void* obj, char** value);
void fn_80056D64(void* p, void* obj);
void fn_800590E4(void* p);
void fn_8006BD54(void* p, void* chunk);
void fn_1_3DB0();
void fn_1_3DEC();

void fn_1_8(void* a, void* b) {
    char* data = lbl_1_data_0;
    void* arenaLo = OSGetArenaLo();
    void* arenaHi = OSGetArenaHi();
    fn_800795F4(data + 0x3C4, arenaLo, arenaHi);

    void* newLo = (u8*)arenaLo + 0x8000;
    if (newLo < arenaHi) {
        OSSetArenaLo(newLo);
        void* heap = OSInitAlloc(arenaLo, newLo, 1);
        heap = OSCreateHeap(heap, newLo);
        fn_800795F4(data + 0x3F4, heap, newLo);
        if (heap == (void*)-1) {
            fn_800795F4(data + 0x41C);
        } else {
            OSSetCurrentHeap(heap);
        }
    } else {
        fn_800795F4(data + 0x438, (u8*)arenaHi - (u8*)arenaLo);
    }

    fn_1_215688(0x4000, 0x300000);
    fn_1_4CC64(a, b);

    lbl_801FAC9A = 0;
    lbl_801FAC9D = 0;
    lbl_801FBB98 = (void*)fn_1_0;

    fn_80052560(data + 0x470);
    fn_8001CC74(*(void**)(data + 0x3C0));
    fn_1_23D760(0);
    fn_8001CA00(3000);
    fn_1_208();

    VObj* alloc = lbl_1_bss_894;
    if (lbl_1_bss_730 == 0) {
        void* mgr = alloc->alloc(0xA78);
        if (mgr != 0) {
            mgr = fn_1_344(mgr, alloc);
        }
        lbl_1_bss_730 = mgr;
    }
    fn_1_760(lbl_1_bss_730, a, b);

    if (lbl_1_bss_730 != 0) {
        VObj* obj = *(VObj**)lbl_1_bss_730;
        fn_1_5E8(lbl_1_bss_730, -1);
        obj->v9(lbl_1_bss_730);
        lbl_1_bss_730 = 0;
    }
    fn_1_324();
    fn_8001CAD8();
}

struct ObjRef {
    void* p;
    ObjRef(void* o) : p(o) {}
    ~ObjRef() {
        if (p != 0) {
            u32* ref = (u32*)((u8*)p + 4);
            *ref = *ref - 1;
            if ((*(volatile u32*)ref & 0x7FFFFF) == 0) {
                fn_800590E4(p);
            }
        }
    }
};

struct StrHeader {
    void* block;
    u32 count;
};

struct StrRef {
    char* p;
    StrRef(void* s) : p((char*)s) {}
    ~StrRef() {
        if (p != 0) {
            StrHeader* h = (StrHeader*)(p - 8);
            if (--h->count == 0) {
                fn_8006BD54(h->block, h);
            }
        }
    }
};

static inline void* internString(void* key) {
    if (key == 0) {
        return 0;
    }
    if (lbl_802333A8 == 0) {
        void* p = fn_80046988(0x10);
        if (p != 0) {
            p = fn_8004679C(p);
        }
        lbl_802333A8 = p;
    }
    return fn_800468DC(lbl_802333A8, key);
}

void fn_1_208() {
    fn_8004E1C0();
    {
    ObjRef obj(fn_8005DC80());
    {
    StrRef value(internString(&lbl_1_data_548));
    fn_80054CEC(obj.p, &value.p);
    }
    ((u8*)obj.p)[0x25] = 1;
    ((u8*)obj.p)[0x26] = 0;
    fn_80056D64(lbl_80233368, obj.p);
    }
    lbl_1_bss_48BB8 = 0;
    fn_1_3DB0();
    fn_1_3DEC();
}

} // extern "C"
