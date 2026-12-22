// REL unit .text 0x271C..0x3614 (carved from auto/tu_00271c): four boot
// scene builders (fn_1_271C, fn_1_285C, fn_1_2A68, fn_1_2D1C). Each drains the
// 0x7178 object, takes one pool block from the manager allocator and registers
// named boot tables through fn_1_6DD8 on the engine object (lbl_1_bss_E78),
// some with names built by fn_1_13A2DC (snprintf) from the track/mode state.
//
// Reconstructed from the retail disassembly (build/GCNE7D/main_rel/asm/auto/
// tu_00271c.s). Names are local placeholders. Same style as rel_2394.cpp.
//
// Flags (cflags_rel, GC/2.7): see rel_2394.cpp.

typedef unsigned char u8;
typedef signed long s32;

struct Alloc {
    virtual void v08() {}
    virtual void v0C() {}
    virtual void v10() {}
    virtual void v14() {}
    virtual void v18() {}
    virtual void* alloc(s32 size) = 0; // retail vtable offset 0x1C
};

struct BootMgr {
    u8 _00[0x54];
    void* _54; // allocator source
    void* _58;
    void* _5C;
    void* _60;
    u8 _64[0x1C];
    void* _80;
};

struct Engine {
    void* _0;
    void* _4;
};

struct ModeInfo {
    u8 _00[0x80];
    u8 flag80;
    u8 _81[0xFB];
    s32 name;   // 0x17C
    s32 kind;   // 0x180
    s32 sub;    // 0x184
};

struct TrackInfo {
    u8 _00[0x50];
    s32 name;  // 0x50
    s32 kind;  // 0x54
    s32 sub;   // 0x58
};

extern "C" {
extern void* lbl_1_bss_7178;
extern Engine* lbl_1_bss_E78;
extern void* lbl_1_bss_453FC;
extern void* lbl_1_bss_60E68;
extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_43CDC;
extern ModeInfo* lbl_1_bss_28B0;
extern TrackInfo* lbl_1_bss_27C0;
extern void* lbl_1_bss_3AEC0;
extern void* lbl_1_bss_46584;
extern void* lbl_1_bss_3ECE4;
extern u8 lbl_1_bss_D270;
extern char lbl_1_data_488[];

void fn_1_20A68(void* obj);
void* fn_1_136A10(void* pool, s32 flag);
void fn_1_6DD8(void* obj, void* name, void* alloc, void* a, void* b, void* c,
               void* d, void* e, s32 f);
void fn_1_8F94(s32 v);
void fn_1_901C(void* a, void* b, void* c, void* d, void* e);
void fn_1_13538();
void fn_1_135B0();
void fn_1_AA1EC();
void fn_1_6F94(void* obj);
void fn_1_1C898C();
void* fn_1_10A1B0(void* mem, void* alloc);
void fn_1_10A4D0(void* obj, s32 v);
void fn_1_230B40(void* alloc, void* arg);
void* fn_1_230868(void* mem, void* alloc);
void fn_1_105FF4(void* obj);
void fn_1_40270();
void fn_1_69890(void* obj);
void* fn_1_3B5C8();
void fn_1_1C5B1C();
void fn_1_1C87D8();
void fn_1_102A24(void* obj);
void* fn_1_3888(void* mgr);
void fn_1_13A2DC(void* dst, s32 size, const char* fmt, ...);
void* fn_1_3EFB8();
void* fn_1_AE5EC(s32 id);
void fn_1_4E0E8();
void fn_1_1C886C();
void fn_1_6665C(BootMgr*);
void fn_1_7BEB4(BootMgr*);
void fn_1_758EC(BootMgr*);
void fn_1_E4E48(void* obj);
void fn_1_10FD40(void* obj);
void fn_1_F8E48(void* obj);
void fn_1_FB228();
void fn_1_699EC(void* obj);
void fn_1_102B0C(void* obj);
void fn_1_E594();
}

#pragma opt_propagation off
#define D(off) (dbase + (off))

// Registration of one named table with the given alloc and a/b arguments.
#define REG(name, al, a, b) \
    fn_1_6DD8(lbl_1_bss_E78, (name), (al), (a), (b), 0, 0, 0, 0)
#define REG1(name, al) \
    fn_1_6DD8(lbl_1_bss_E78, (name), (al), 0, 0, 0, 0, 0, 1)
#define REG0(name, al) REG(name, al, 0, 0)

// Create the 0x453FC singleton from the pool block if not present.
static inline void* make453FC(void* pool) {
    if (!lbl_1_bss_453FC) {
        Alloc* a = (Alloc*)pool;
        void* p = a->alloc(0x20);
        if (p)
            p = fn_1_10A1B0(p, pool);
        lbl_1_bss_453FC = p;
    }
    return lbl_1_bss_453FC;
}

extern "C" void fn_1_271C(BootMgr* mgr) {
    char* dbase = lbl_1_data_488;
    fn_1_20A68(lbl_1_bss_7178);
    REG0(D(0x378), fn_1_136A10(mgr->_54, 1));
    REG0(D(0x388), fn_1_136A10(mgr->_54, 1));
    void* p58 = mgr->_58;
    REG(D(0x3A0), fn_1_136A10(mgr->_54, 1), p58, p58);
    fn_1_8F94(0);
    fn_1_901C(D(0x3B4), (void*)fn_1_13538, (void*)fn_1_135B0, mgr->_58,
              mgr->_58);
    fn_1_1C898C();
    fn_1_6F94(lbl_1_bss_E78);
}

extern "C" void fn_1_285C(BootMgr* mgr) {
    char* dbase = lbl_1_data_488;
    fn_1_20A68(lbl_1_bss_7178);
    void* pool = fn_1_136A10(mgr->_54, 1);
    void* p58 = mgr->_58;
    make453FC(pool);
    fn_1_10A4D0(lbl_1_bss_453FC, 1);
    fn_1_230B40(pool, lbl_1_bss_E78->_4);
    if (!lbl_1_bss_60E68) {
        void* p = ((Alloc*)pool)->alloc(0x80);
        if (p)
            p = fn_1_230868(p, pool);
        lbl_1_bss_60E68 = p;
    }
    REG(D(0x3C4), pool, p58, p58);
    REG(D(0x3E0), pool, p58, p58);
    REG(D(0x3F4), pool, p58, p58);
    REG0(D(0x408), pool);
    fn_1_105FF4(lbl_1_bss_43CDC);
    fn_1_40270();
    fn_1_6F94(lbl_1_bss_E78);
    fn_1_69890(lbl_1_bss_16CB0);
}

extern "C" void fn_1_2A68(BootMgr* mgr) {
    char* dbase = lbl_1_data_488;
    char buf[0x40];
    lbl_1_bss_D270 = 0;
    fn_1_20A68(lbl_1_bss_7178);
    void* pool = fn_1_136A10(mgr->_54, 1);
    void* p58 = mgr->_58;
    make453FC(pool);
    fn_1_10A4D0(lbl_1_bss_453FC, 1);
    Engine* eng = lbl_1_bss_E78;
    REG0((void*)fn_1_3B5C8(), pool);
    (void)eng;
    REG(D(0x420), pool, p58, p58);
    REG(D(0x438), pool, p58, p58);
    fn_1_1C5B1C();
    REG(D(0x3A0), pool, p58, p58);
    REG0(D(0x44C), pool);
    fn_1_8F94(0);
    fn_1_901C(D(0x460), (void*)fn_1_13538, (void*)fn_1_135B0, p58, p58);
    fn_1_1C87D8();
    fn_1_69890(lbl_1_bss_16CB0);
    fn_1_102A24(lbl_1_bss_43CDC);
    fn_1_13A2DC(buf, 0x40, D(0x470), fn_1_3888(mgr));
    REG0(buf, pool);
    void* p80 = mgr->_80;
    REG(D(0x484), fn_1_136A10(mgr->_54, 0), p80, p80);
    fn_1_6F94(lbl_1_bss_E78);
}

extern "C" void fn_1_2D1C(BootMgr* mgr) {
    char* dbase = lbl_1_data_488;
    char b10[0x100], b110[0x100], b210[0x100], b310[0x100], b410[0x100];
    char b510[0x100], b610[0x100], b710[0x100], b810[0x100];
    fn_1_20A68(lbl_1_bss_7178);
    void* pool = fn_1_136A10(mgr->_54, 1);
    if (!lbl_1_bss_453FC) {
        Alloc* a = (Alloc*)pool;
        void* p = a->alloc(0x20);
        if (p)
            p = fn_1_10A1B0(p, pool);
        lbl_1_bss_453FC = p;
    }
    fn_1_10A4D0(lbl_1_bss_453FC, 0);
    fn_1_230B40(pool, lbl_1_bss_E78->_4);
    fn_1_4E0E8();
    fn_1_8F94(0);
    fn_1_901C(D(0x49C), (void*)fn_1_13538, (void*)fn_1_135B0, mgr->_58,
              mgr->_58);
    fn_1_1C886C();
    REG(D(0x3A0), pool, mgr->_58, mgr->_58);
    REG0(D(0x4AC), pool);
    fn_1_13A2DC(b810, 0x100, D(0x4C0), fn_1_AE5EC(lbl_1_bss_28B0->name));
    REG1(b810, pool);
    fn_1_13A2DC(b810, 0x100, D(0x4D4), fn_1_AE5EC(lbl_1_bss_28B0->name));
    REG0(D(0x4E8), pool);
    REG0(D(0x4FC), pool);
    REG0(D(0x514), pool);
    REG0(D(0x530), pool);
    REG0(D(0x550), pool);
    REG0(D(0x568), pool);
    REG0(D(0x584), pool);
    REG0(D(0x5A4), pool);
    REG0(D(0x5C4), pool);
    REG0(D(0x5D8), pool);
    REG0(D(0x5F0), pool);
    fn_1_13A2DC(b710, 0x100, D(0x604), fn_1_AE5EC(lbl_1_bss_28B0->name));
    REG1(b710, pool);
    fn_1_13A2DC(b610, 0x100, D(0x61C), fn_1_AE5EC(lbl_1_bss_28B0->name));
    fn_1_6DD8(lbl_1_bss_E78, b610, pool, 0, 0, (void*)fn_1_AA1EC, pool, 0, 1);
    fn_1_13A2DC(b510, 0x100, D(0x634), fn_1_AE5EC(lbl_1_bss_28B0->name));
    REG0(b510, pool);
    REG0(fn_1_3EFB8(), pool);
    fn_1_13A2DC(b410, 0x100, D(0x648), fn_1_AE5EC(lbl_1_bss_28B0->name));
    REG(b410, pool, mgr->_60, mgr->_60);
    const char* sfx = D(0x65C);
    if (lbl_1_bss_28B0->kind == 0 && lbl_1_bss_28B0->sub == 4)
        sfx = D(0x660);
    else if (lbl_1_bss_28B0->kind == 0 && lbl_1_bss_28B0->sub == 5)
        sfx = D(0x668);
    fn_1_13A2DC(b310, 0x100, D(0x670), sfx, fn_1_AE5EC(lbl_1_bss_28B0->name));
    REG(b310, pool, mgr->_60, mgr->_60);
    if (lbl_1_bss_28B0->flag80) {
        if (lbl_1_bss_27C0->kind == 0 && lbl_1_bss_27C0->sub == 4)
            fn_1_6665C(mgr);
        fn_1_7BEB4(mgr);
        fn_1_758EC(mgr);
        REG0(D(0x690), pool);
        fn_1_13A2DC(b210, 0x100, D(0x6A8), fn_1_AE5EC(lbl_1_bss_27C0->name));
        REG1(b210, pool);
        fn_1_13A2DC(b110, 0x100, D(0x6C4), fn_1_AE5EC(lbl_1_bss_27C0->name));
        REG1(b110, pool);
    }
    fn_1_13A2DC(b10, 0x100, D(0x6DC), fn_1_AE5EC(lbl_1_bss_28B0->name));
    REG1(b10, pool);
    REG0(D(0x6F8), pool);
    fn_1_E4E48(lbl_1_bss_3AEC0);
    fn_1_10FD40(lbl_1_bss_46584);
    fn_1_F8E48(lbl_1_bss_3ECE4);
    fn_1_FB228();
    fn_1_699EC(lbl_1_bss_16CB0);
    fn_1_102B0C(lbl_1_bss_43CDC);
    REG0(D(0x408), pool);
    fn_1_E594();
    fn_1_6F94(lbl_1_bss_E78);
}
