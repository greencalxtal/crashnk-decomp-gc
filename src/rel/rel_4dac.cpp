// REL unit .text 0x4DAC..0x4E8C (inside auto/tu_004c14): destroy the child at
// +0x3C, release the global manager and optionally free the object.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_48F78;
void fn_1_5028(char*);
void fn_1_169144(void* manager, int arg);
void fn_80006E00(void* object);
}

extern "C" char* fn_1_4DAC(char* self, short flags) {
    if (self != 0) {
        fn_1_5028(self);
        char* child = *(char**)(self + 0x3C);
        if (child != 0) {
            char* inner = *(char**)child;
            ((void (*)(void*, void*))(*(void***)inner)[0x2C / 4])(inner, *(void**)(child + 0x4));
        }
        char* inner = *(char**)child;
        ((void (*)(void*, void*))(*(void***)inner)[0x2C / 4])(inner, child);
        char* manager = lbl_1_bss_48F78;
        if (manager != 0) {
            char* owner = *(char**)manager;
            fn_1_169144(manager, -1);
            ((void (*)(void*, void*))(*(void***)owner)[0x2C / 4])(owner, manager);
            lbl_1_bss_48F78 = 0;
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
