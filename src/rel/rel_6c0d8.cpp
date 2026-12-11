// REL unit .text 0x6C0D8..0x6C160 (inside auto/tu_06bd3c): bind the pending
// object to the manager, accumulate the two size fields and release the lock.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_84C0;
extern char* lbl_1_bss_16CB0;
void fn_1_68BB4(void* manager);
void fn_1_68BB8(void* manager);
void fn_1_6C754(void* object, void* owner, void* arg);
}

extern "C" void fn_1_6C0D8(char* self) {
    char* manager = lbl_1_bss_16CB0;
    char* inner = *(char**)(*(char**)(lbl_1_bss_84C0 + 0x4) + 0x8);
    fn_1_68BB4(manager);
    if (*(void**)(self + 0x4) != 0) {
        fn_1_6C754(*(void**)(self + 0x4), self, inner);
    }
    char* source = *(char**)self;
    *(int*)(self + 0x44) = *(int*)(source + 0xE4) + *(int*)(source + 0xDC);
    fn_1_68BB8(manager);
}
