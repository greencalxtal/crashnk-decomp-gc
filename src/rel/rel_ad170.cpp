// REL unit .text 0xAD170..0xAD1B4 (inside auto/tu_0acfd4): release the object
// at +0 and the refcounted object at +4 through vtable slot 0xA0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_801672C8(void* object);

extern "C" unsigned char fn_1_AD170(char* self) {
    fn_801672C8(*(void**)self);
    void** object = *(void***)(self + 0x4);
    void** vtable = (void**)object[0];
    return ((unsigned char (*)(void*))vtable[0xA0 / 4])(object);
}
