// REL unit .text 0x938C..0x9468 (inside auto/tu_00938c): release every entry
// of one of the 0x80-slot callback tables and reset its counters.
//
// Flags (cflags_rel, GC/2.7):
//     -O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_1A70[];
extern char lbl_1_bss_F18[];
}

extern "C" void fn_1_938C(int slot) {
    char* base = lbl_1_data_1A70;
    char* bss = lbl_1_bss_F18;
    *(int*)(base + 0xC8) = slot;
    void** fns = (void**)(bss + 0x1208 + (slot << 9));
    void** args = (void**)(bss + 0x608 + (slot << 9));
    void** cleared = (void**)(bss + 0x8 + (slot << 9));
    int i;
    for (i = 0; i < *(int*)(base + 0xBC + slot * 4); i++) {
        ((void (*)(void*))fns[i])(args[i]);
        args[i] = 0;
        cleared[i] = 0;
        fns[i] = 0;
    }
    for (; i < 0x80; i++) {
    }
    *(int*)(base + 0xBC + slot * 4) = 0;
    *(int*)(base + 0xD0 + slot * 4) = 0;
    base[0xDC + slot] = 0;
}
