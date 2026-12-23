// REL unit .text 0x21D904..0x21D9C8: instantiate of the class of
// vvEArcVertexPool_getMetaObject (allocate, construct, read the class-size
// word, destroy).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, int pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_802155B8[];
extern char lbl_80218628[];
extern char lbl_1_data_31E18[];
void fn_1_21C85C(void* self, int flag);
}

struct Obj390 {
    u8 pad0[0x390];
    s32 off;
};
extern "C" Obj390* lbl_802329D0;

struct ArcPool {
    void* vt;      // 0x00
    u32 pad4;
    u32 m8, mC, m10;
    u32 pad14[2];
    u32 m1C, m20;
    u32 pad24;
    u32 m28;
    u8 pad2C[8];
    static void* operator new(u32 sz) { return __nw__8igObjectFUlP12igMemoryPool(sz, 0); }
    ArcPool() {
        __ct__8igObjectFv(this);
        vt = lbl_1_data_1E2F8;
        m8 = 0;
        vt = lbl_80219D14;
        mC = 0;
        m10 = 0;
        vt = lbl_80218990;
        m1C = 0;
        vt = lbl_802155B8;
        m20 = 0;
        vt = lbl_80218628;
        m28 = 0;
        vt = lbl_1_data_31E18;
    }
};

extern "C" s32 fn_1_21D904() {
    ArcPool* p = new ArcPool;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_21C85C(p, 1);
    return r;
}
