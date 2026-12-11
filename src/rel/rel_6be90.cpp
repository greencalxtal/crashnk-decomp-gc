// REL unit .text 0x6BE90..0x6BF4C (inside auto/tu_06bd3c): state-dependent
// teardown of the sub-object, then release the bound object and clear the
// two handles.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_1D8454(void* object);
void fn_1_21B034(void* object);
void fn_1_18356C(void* object, void* owner);
void fn_800590E4(void* block);
}

extern "C" void fn_1_6BE90(char* self, char* arg) {
    switch (*(int*)(self + 0x28)) {
    case 1:
        fn_1_1D8454(*(void**)self);
        *(unsigned char*)(self + 0x30) = 0;
        *(unsigned char*)(*(char**)self + 0xE8) = 0;
        break;
    case 2:
        fn_1_21B034(*(void**)(self + 0x2C));
        break;
    }
    fn_1_18356C(*(void**)(arg + 0x1C), arg);
    char* handle = *(char**)(arg + 0x1C);
    if (handle != 0) {
        *(int*)(handle + 0x4) = *(int*)(handle + 0x4) - 1;
        if ((*(unsigned*)(handle + 0x4) & 0x7FFFFF) == 0) {
            fn_800590E4(handle);
        }
    }
    *(void**)(arg + 0x1C) = 0;
    *(void**)(self + 0x4) = 0;
    *(void**)self = 0;
}
