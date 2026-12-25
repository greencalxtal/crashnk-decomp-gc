// REL unit .text 0x6C4C..0x6CD0 (inside auto/tu_6bd4): destructor of the boot
// object: release the +0x5DCC child through its vtable, notify and delete self
// when the flags are positive.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef void (*ReleaseFn)(char* vtable, char* object);

extern "C" {
void fn_1_7164(char*);
void fn_1_138C70(char* obj, int mode);
void fn_1_17A8F4();
void fn_1_6BDC();
void fn_1_12B4C();
void fn_80006E00(char* self);

char* fn_1_6C4C(char* self, int flags);
}

char* fn_1_6C4C(char* self, int flags) {
    if (self != 0) {
        fn_1_7164(self);
        char* obj = *(char**)(self + 0x5DCC);
        fn_1_138C70(obj, -1);
        ReleaseFn release = (ReleaseFn)(*(void**)(**(char***)obj + 0x2C));
        release(*(char**)obj, obj);
        fn_1_17A8F4();
        fn_1_6BDC();
        fn_1_12B4C();
        if ((short)flags > 0)
            fn_80006E00(self);
    }
    return self;
}
