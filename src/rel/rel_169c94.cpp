// REL unit .text 0x169C94..0x169CFC (inside auto/tu_169c94): a scene-node
// constructor with a per-object id from a global counter.
//
// Flags (cflags_rel, GC/2.7):
//     -O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_1E1A0[];
extern int lbl_1_bss_48F98;
}

extern "C" void fn_1_169C94(char* self, int arg1, char arg2, float* vec,
                            float f1, float f2) {
    *(int*)(self + 0x00) = arg1;
    *(char**)(self + 0x04) = lbl_1_data_1E1A0;
    *(char*)(self + 0x08) = arg2;
    *(char*)(self + 0x0C) = 1;
    float x = vec[0];
    float y = vec[1];
    float z = vec[2];
    *(float*)(self + 0x10) = x;
    *(float*)(self + 0x14) = y;
    *(float*)(self + 0x18) = z;
    *(float*)(self + 0x1C) = f1;
    *(float*)(self + 0x20) = f2;
    *(char*)(self + 0x24) = 0;
    *(int*)(self + 0x28) = 0;
    *(int*)(self + 0x2C) = 0;
    int id = lbl_1_bss_48F98++;
    *(short*)(self + 0x0A) = id;
}
