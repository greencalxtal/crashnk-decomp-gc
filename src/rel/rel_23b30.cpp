// REL unit .text 0x23B30..0x23C28 (was auto/tu_023b30). Three functions:
//   fn_1_23B30  (116 B): loads a handle from fn_1_6EE4 into self+0x154, calls
//                        a virtual method (vtable +0x128) on the manager at
//                        lbl_1_bss_730+0x80, then fn_1_23D30(self+0x159, ...).
//   fn_1_23BA4 (100 B):  calls the manager's vtable +0xE4 with self+0x154,
//                        clears self+0x154, then fn_1_23D30(self+0x159, 0, 0).
//   fn_1_23C08  (32 B):  zeroes five words and one byte of the object.
//
// Names are local placeholders. Offsets, vtable slots and call arguments
// follow the retail asm (build/GCNE7D/main_rel/asm/auto/tu_023b30.s).
//
// Notes on the retail code:
//  - lbl_1_bss_730 is loaded as a value (P); the manager is *(P + 0x80).
//  - fn_1_23D30 overwrites r3 (the self+0x159 pointer) before reading it,
//    so the first argument is dead; it is passed here for the signature only.
//  - fn_1_6EE4 receives lbl_1_bss_E78 in r3 and lbl_1_data_322C in r4.

typedef unsigned int u32;
typedef unsigned char u8;

// The manager's vtable: mwcc puts the slot at vtable offset O at the
// virtual declared at index (O - 8) / 4 (see rel_1366c8.cpp).
// Slot 0xE4 is index 55, slot 0x128 is index 72.
struct VMgr {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void m55(void* a);                      // 0xE4
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void d61();
    virtual void d62();
    virtual void d63();
    virtual void d64();
    virtual void d65();
    virtual void d66();
    virtual void d67();
    virtual void d68();
    virtual void d69();
    virtual void d70();
    virtual void d71();
    virtual void* m72(void* a);                     // 0x128
};


extern "C" {
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_E78;
extern char lbl_1_data_322C[];

void* fn_1_6EE4(void* g, char* name);
void fn_1_23D30(void* unused, void* a, void* b);
}

extern "C" void fn_1_23B30(char* self) {
    *(void**)(self + 0x154) = fn_1_6EE4(lbl_1_bss_E78, lbl_1_data_322C);

    VMgr* obj = *(VMgr**)((char*)lbl_1_bss_730 + 0x80);
    void* ret = obj->m72(*(void**)(self + 0x154));

    fn_1_23D30(self + 0x159, *(void**)(self + 0x154), ret);
}

extern "C" void fn_1_23BA4(char* self) {
    VMgr* obj = *(VMgr**)((char*)lbl_1_bss_730 + 0x80);
    obj->m55(*(void**)(self + 0x154));

    *(void**)(self + 0x154) = 0;
    fn_1_23D30(self + 0x159, 0, 0);
}

extern "C" void fn_1_23C08(char* p) {
    *(u32*)(p + 0x00) = 0;
    *(u32*)(p + 0x08) = 0;
    *(u32*)(p + 0x0C) = 0;
    *(u32*)(p + 0x14) = 0;
    *(u32*)(p + 0x18) = 0;
    *(u8*)(p + 0x1D) = 0;
}
