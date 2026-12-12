// REL unit .text 0x1DCE6C..0x1DCFE8 (fn_1_1DCE6C): initialises the ripple
// texture object at lbl_1_bss_54DE0 when the manager probes
// "gfx/sfx/wripple.png" successfully: creates the object through
// fn_80097A64, runs virtual slots 0x74/0x78/0x7C/0x80 over it, clears +0x2C,
// sets +0x3C and hands it to fn_80097578. The manager handle is released
// on exit.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and slots;
// GC/2.7 keeps the manager handle in r31 where retail spills it to a stack
// slot, and schedules the global store one instruction later.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" void fn_800590E4(void* p);

// Slots 0x74 (index 27), 0x78 (28), 0x7C (29) and 0x80 (30) are used.
struct Rt {
    virtual u8 v0();
    virtual u8 v1();
    virtual u8 v2();
    virtual u8 v3();
    virtual u8 v4();
    virtual u8 v5();
    virtual u8 v6();
    virtual u8 v7();
    virtual u8 v8();
    virtual u8 v9();
    virtual u8 v10();
    virtual u8 v11();
    virtual u8 v12();
    virtual u8 v13();
    virtual u8 v14();
    virtual u8 v15();
    virtual u8 v16();
    virtual u8 v17();
    virtual u8 v18();
    virtual u8 v19();
    virtual u8 v20();
    virtual u8 v21();
    virtual u8 v22();
    virtual u8 v23();
    virtual u8 v24();
    virtual u8 v25();
    virtual u8 v26();
    virtual void slot74(int arg, void** slot);
    virtual u8 slot78(void* arg);
    virtual void slot7C(int arg);
    virtual void slot80(int arg);
    u32 rc;  // 0x4
    u8 pad08[0x2C - 8];
    u32 f2C;  // 0x2C
    u8 pad30[0x3C - 0x30];
    u32 f3C;  // 0x3C
};

struct Holder {
    u8 pad00[0x64];
    void* at64;  // 0x64
};

extern "C" {
Rt* fn_800CC6E4(void* p);
Rt* fn_80097A64(void* p);
void fn_80097578(Rt* a, Rt* b, int c, void** slot);
extern Holder* lbl_1_bss_730;
extern Rt* lbl_1_bss_54DE0;
extern char lbl_1_data_28860[];

void fn_1_1DCE6C() {
    Rt* mgr = fn_800CC6E4(lbl_1_bss_730->at64);
    if (mgr->slot78(lbl_1_data_28860) != 0) {
        Rt* obj = fn_80097A64(lbl_1_bss_730->at64);
        lbl_1_bss_54DE0 = obj;
        obj->slot74(0, (void**)&lbl_1_bss_54DE0);
        lbl_1_bss_54DE0->slot78((void*)2);
        lbl_1_bss_54DE0->slot7C(0);
        lbl_1_bss_54DE0->slot80(0);
        lbl_1_bss_54DE0->f2C = 0;
        lbl_1_bss_54DE0->slot74(1, (void**)&lbl_1_bss_54DE0);
        lbl_1_bss_54DE0->slot78((void*)1);
        lbl_1_bss_54DE0->f3C = 1;
        fn_80097578(lbl_1_bss_54DE0, mgr, 0, (void**)&lbl_1_bss_54DE0);
    }
    if (mgr != 0) {
        mgr->rc = mgr->rc - 1;
        if ((mgr->rc & 0x7FFFFF) == 0)
            fn_800590E4(mgr);
    }
}
}
