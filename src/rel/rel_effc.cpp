// REL unit .text 0xEFFC..0xF0BC (inside auto/tu_00effc): flush the pending
// state, then dispatch the next entry from the queue at +4 and notify the
// listener at +8.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_F540(char*);
void fn_1_F408(void* self);
void* fn_1_E9F4(void* queue, void* out1, void* out2);
void fn_1_F0BC(void* self, void* entry, int arg);
}

extern "C" void fn_1_EFFC(char* self) {
    if (*(unsigned char*)(self + 0x10) != 0) {
        *(unsigned char*)(self + 0x10) = 0;
        fn_1_F540(self);
        fn_1_F408(self);
    }
    int out1 = 0;
    unsigned int out2 = 0;
    char* entry = (char*)fn_1_E9F4(*(void**)(self + 0x4), &out1, &out2);
    if (entry != 0) {
        if (*(void**)(self + 0x8) == 0) {
            fn_1_F540(self);
            fn_1_F408(self);
        }
        fn_1_F0BC(self, entry, out1);
        if (out2 != 0) {
            char* listener = *(char**)(self + 0x8);
            ((void (*)(void*, int))(*(void***)(listener + 4))[0x14 / 4])(listener, out2);
        }
    }
}
