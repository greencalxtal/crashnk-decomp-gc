// REL unit .text 0x13B304..0x13B388 (inside auto/tu_13b304): release every
// element of the list and free it when the caller asks for it.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_80006E00(void* self);

extern "C" void* fn_1_13B304(char* self, short arg1) {
    if (self != 0) {
        for (int i = 0; i < *(int*)(self + 4); i++) {
            char* object = *(char**)(self + 0x20 + i * 4);
            void (*release)(void*) =
                *(void (**)(void*))((char*)*(void**)(object + 4) + 0xC);
            release(object);
        }
        if (arg1 > 0)
            fn_80006E00(self);
    }
    return self;
}
