// REL unit .text 0x13A638..0x13A6D8 (inside auto/tu_13a3b0): allocate a
// 0x44-byte object through vtable slot 0x1C, build its three sub-objects,
// initialise it from the arguments and store the tail pointer.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_163A0(void* object);
void fn_1_13A790(void* object, void* a, void* b, void* c, void* d);
}

extern "C" char* fn_1_13A638(char* self, void* a, void* b, void* c, void* d, void* e) {
    char* result = (char*)((void* (*)(void*, int))(*(void***)self)[0x1C / 4])(self, 0x44);
    if (result != 0) {
        *(void**)result = self;
        fn_1_163A0(result + 0x4);
        fn_1_163A0(result + 0x10);
        fn_1_163A0(result + 0x1C);
        fn_1_13A790(result, a, b, c, d);
        *(void**)(result + 0x40) = e;
    }
    return result;
}
