// REL unit .text 0x1DB2B8..0x1DB4C0: install the timer callback
// fn_1_1DB3A0 through fn_801361BC and capture the callback at
// lbl_1_bss_53F00 from the table of the object at lbl_80242120.
// fn_1_1DB3A0 timestamps the valid argument: it saves the flag byte at
// +0x18, reads the 64-bit stamp (vtable +0x5C), computes 1000000 * the
// context tick at lbl_1_bss_84C0->+4->+0xC, stores that 64-bit product at
// the valid object's +0x58, runs the captured callback, restores the
// stamp (vtable +0x60) and the flag byte, and returns the callback result.
// Type and member names are local placeholders.

typedef unsigned char u8;
typedef unsigned long u32;
typedef unsigned long long u64;
typedef signed long s32;

struct Rt {
    void** vt;
    u32 rc;
};

struct State {
    u8 pad00[8];
    u32 unk8;       // +0x08
    u8 pad0C[0x18];
    u32 state;      // +0x24
};

struct Table {
    u8 pad00[0x10];
    void** items;   // +0x10
};

struct Holder {
    u8 pad00[0x1C];
    Table* table;   // +0x1C
};

struct VtObj {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual u64 slot5C();                         // +0x5C
    virtual void slot60(u32 a, u64 b);            // +0x60
};

struct Target {
    u8 pad00[0x18];
    u8 flag;        // +0x18
};

struct Valid {
    u8 pad00[0x58];
    u64 value;      // +0x58
};

extern "C" {
void fn_800590E4(void* p);
unsigned char fn_8005A5AC(void* object, void* meta);
void* fn_80100948(int arg);
void fn_801361BC(void* a, void* meta, void* probe, void** slot);
void fn_1_1DAEAC();
void fn_8012FF28();
s32 fn_1_1DB3A0(Target* self, void* arg1);
extern State* lbl_1_bss_53BAC;
extern State* lbl_80242120;
extern u64 (*lbl_1_bss_53F00)(void* a, void* b, void** c);
extern void* lbl_1_bss_84C0;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

extern "C" void fn_1_1DB2B8() {
    Rt* t = (Rt*)fn_80100948(0);
    if (lbl_1_bss_53BAC == 0 || (lbl_1_bss_53BAC->state & 4) == 0)
        fn_1_1DAEAC();
    fn_801361BC(t, lbl_1_bss_53BAC, (void*)fn_1_1DB3A0, (void**)&lbl_1_bss_53BAC);
    if (lbl_80242120 == 0 || (lbl_80242120->state & 4) == 0)
        fn_8012FF28();
    lbl_1_bss_53F00 = (u64 (*)(void*, void*, void**))((Holder*)t)->table->items[lbl_80242120->unk8];
    releaseRef(t);
}

extern "C" s32 fn_1_1DB3A0(Target* self, void* arg1) {
    Valid* valid;
    if (arg1 != 0 && fn_8005A5AC(arg1, lbl_1_bss_53BAC) != 0) {
        valid = (Valid*)arg1;
    } else {
        valid = 0;
    }
    u8 saved = self->flag;
    u64 stamp = ((VtObj*)self)->slot5C();
    u32 tick = *(u32*)((char*)*(void**)((char*)lbl_1_bss_84C0 + 4) + 0xC);
    u64 delta = (u64)1000000 * tick;
    self->flag = 1;
    ((VtObj*)self)->slot60((u32)(delta >> 32), delta);
    valid->value = delta;
    u64 res = lbl_1_bss_53F00(self, arg1, (void**)&lbl_1_bss_53F00);
    ((VtObj*)self)->slot60((u32)res, stamp);
    self->flag = saved;
    return (s32)(res >> 32);
}
