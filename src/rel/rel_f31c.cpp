// REL unit .text 0xF31C..0xF3C4 (inside auto/tu_00f0bc): rebind the current
// resource, keeping the changed flag when the identity differs.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
int fn_1_E864(void* resource);
void fn_1_EB6C(void* resource);
void fn_1_F3C4(void* self);
}

extern "C" void fn_1_F31C(char* self, void* resource) {
    unsigned char changed = 1;
    if (*(void**)(self + 4) != 0) {
        int id = fn_1_E864(resource);
        if (fn_1_E864(*(void**)(self + 4)) == id)
            changed = 0;
    }
    *(void**)(self + 4) = resource;
    if (*(unsigned*)((char*)resource + 0x11944) != 0 &&
        (changed || *(unsigned*)(self + 8) == 0))
        *(unsigned char*)(self + 0x10) = 1;
    fn_1_EB6C(resource);
    fn_1_F3C4(self);
}
