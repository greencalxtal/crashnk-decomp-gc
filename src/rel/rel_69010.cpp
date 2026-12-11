// REL unit .text 0x69010..0x69060 (inside auto/tu_690a8): register a stream
// with the sound engine and mark it ready.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_4604;

void fn_1_11F00(char* engine, int handle);
void fn_1_6BE90(char* stream, int handle);

void fn_1_69010(char* self, char* stream);
}

void fn_1_69010(char* self, char* stream) {
    fn_1_11F00(lbl_1_bss_4604, *(int*)stream);
    fn_1_6BE90(stream, *(int*)stream);
    *(unsigned char*)(stream + 0x24) = 1;
}
