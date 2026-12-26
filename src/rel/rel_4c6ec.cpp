// REL unit .text 0x4C6EC..0x4C764 (inside auto/tu_04c6ec): boot step that
// arms the audio/stream command block when the loader state is 4.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
int fn_1_38ABC(void* state);
void fn_1_396DC(void* self);
void fn_1_9550(void* handle, void* block, ...);
extern void* lbl_1_bss_B834;
extern char lbl_1_bss_28B0[];
extern int lbl_1_data_AAA4[];
}

extern "C" void fn_1_4C6EC(void) {
    if (fn_1_38ABC(lbl_1_bss_B834) == 4) {
        if (*(int*)((char*)lbl_1_bss_B834 + 0xF0) == 0) {
            fn_1_396DC(lbl_1_bss_B834);
            return;
        }
        char* block = *(char**)lbl_1_bss_28B0 + 0x5C;
        *(int*)(block + 8) = lbl_1_data_AAA4[0];
        fn_1_9550(*(void**)(block + 0x10), block);
    }
}
