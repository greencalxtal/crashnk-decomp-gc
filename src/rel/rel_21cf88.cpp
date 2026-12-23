// REL unit .text 0x21CF88..0x21D17C: instantiate and deleting destructor of the
// class of vvIEArcGroup_getMetaObject.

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
extern char lbl_1_data_200C8[];
extern char lbl_1_data_31CF0[];
void fn_800590E4(void* p);
void fn_1_17C9DC(void* self, int flag);
}

struct Obj390 {
    u8 pad0[0x390];
    s32 off;
};
extern "C" Obj390* lbl_802329D0;

struct ArcRc {
    void* vt;
    u32 rc;
};

// Counted handle released by the destructor.
struct ArcRef {
    ArcRc* p;
    void release() {
        ArcRc* o = p;
        if (o != 0) {
            o->rc--;
            if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
        }
    }
};

struct ArcGroup {
    void* vt;      // 0x00
    u32 pad4;
    u32 m8, mC, m10;
    u32 pad14[2];
    u32 m1C, m20, m24;
    u32 pad28;
    u32 m2C, m30;
    u8 pad34[0x18];
    ArcRef m4C, m50, m54, m58;
    static void* operator new(u32 sz) { return __nw__8igObjectFUlP12igMemoryPool(sz, 0); }
    ArcGroup() {
        __ct__8igObjectFv(this);
        vt = lbl_1_data_1E2F8;
        m8 = 0;
        vt = lbl_80219D14;
        mC = 0;
        m10 = 0;
        vt = lbl_80218990;
        m1C = 0;
        vt = lbl_1_data_200C8;
        m20 = 0;
        m24 = 0;
        m2C = 0;
        m30 = 0;
        vt = lbl_1_data_31CF0;
        m4C.p = 0;
        m50.p = 0;
        m54.p = 0;
        m58.p = 0;
    }
};

extern "C" ArcGroup* fn_1_21D058(ArcGroup* self, short flag);

extern "C" s32 fn_1_21CF88() {
    ArcGroup* p = new ArcGroup;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_21D058(p, 1);
    return r;
}

extern "C" ArcGroup* fn_1_21D058(ArcGroup* self, short flag) {
    if (self != 0) {
        self->vt = lbl_1_data_31CF0;
        if (&self->m58 != 0) self->m58.release();
        if (&self->m54 != 0) self->m54.release();
        if (&self->m50 != 0) self->m50.release();
        if (&self->m4C != 0) self->m4C.release();
        fn_1_17C9DC(self, 0);
        if (flag > 0) __dl__8igObjectFPv(self);
    }
    return self;
}
