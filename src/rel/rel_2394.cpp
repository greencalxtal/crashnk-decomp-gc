// REL unit .text 0x2394..0x271C: boot registration of the engine manager
// (fn_1_2394, 0x388 bytes). It drains the 0x7178 object, selects boot mode 2,
// registers one callback pair and ten named boot tables through the
// allocator handed in by the caller, then builds four more singletons and
// finishes the boot object.
//
// Carved from auto/tu_002394.cpp. Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_002394.s); every call's arguments were
// traced in the asm. Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

extern "C" {
extern void* lbl_1_bss_7178;
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_53058;
extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_1E6F0;
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_2049C;
extern char lbl_1_data_488[];

void fn_1_20A68(void* obj);
void fn_1_8F94(s32 v);
void fn_1_A04C();
void fn_1_A094();
void fn_1_901C(void* a, void (*b)(), void (*c)(), void* d, void* e);
void fn_1_6DD8(void* obj, void* name, void* alloc, void* a, void* b, void* c,
               void* d, void* e, void* f);
void* fn_1_136A10(void* pool, s32 zero);
void fn_1_1D47C4(void* obj);
void fn_1_6988C(void* obj);
void fn_1_7D304(void* obj, void* alloc);
void fn_1_7F440(void* obj, void* alloc);
void fn_1_984C4(void* obj, void* alloc);
void fn_1_42F8C();
void fn_1_6F94(void* obj);
}

struct BootMgr {
    u8 _00[0x54];
    void* _54; // allocator source
};

// Register one named boot table: allocate from the manager's pool and hand it
// to the engine object with six zero arguments.
#define REGISTER_BOOT_TABLE(offset)                                        \
    do {                                                                  \
        void* alloc = fn_1_136A10(mgr->_54, 0);                            \
        fn_1_6DD8(lbl_1_bss_E78, (char*)lbl_1_data_488 + (offset), alloc,  \
                  0, 0, 0, 0, 0, 0);                                       \
    } while (0)

extern "C" void fn_1_2394(BootMgr* mgr) {
    if (lbl_1_bss_7178)
        fn_1_20A68(lbl_1_bss_7178);
    fn_1_8F94(2);
    fn_1_901C((char*)lbl_1_data_488 + 0x2A0, fn_1_A04C, fn_1_A094, 0, 0);
    REGISTER_BOOT_TABLE(0x2B0);
    REGISTER_BOOT_TABLE(0x2C4);
    REGISTER_BOOT_TABLE(0x2D4);
    REGISTER_BOOT_TABLE(0x2E4);
    REGISTER_BOOT_TABLE(0x2F4);
    REGISTER_BOOT_TABLE(0x304);
    REGISTER_BOOT_TABLE(0x31C);
    REGISTER_BOOT_TABLE(0x338);
    REGISTER_BOOT_TABLE(0x350);
    REGISTER_BOOT_TABLE(0x364);
    fn_1_1D47C4(lbl_1_bss_53058);
    fn_1_6988C(lbl_1_bss_16CB0);
    void* alloc = fn_1_136A10(mgr->_54, 0);
    fn_1_7D304(lbl_1_bss_1E6F0, alloc);
    alloc = fn_1_136A10(mgr->_54, 0);
    fn_1_7F440(lbl_1_bss_1ED2C, alloc);
    alloc = fn_1_136A10(mgr->_54, 2);
    fn_1_984C4(lbl_1_bss_2049C, alloc);
    fn_1_42F8C();
    fn_1_6F94(lbl_1_bss_E78);
}
