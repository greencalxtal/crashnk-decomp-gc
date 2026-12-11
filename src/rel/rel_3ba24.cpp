// REL unit .text 0x3BA24..0x3BAC8 (inside auto/tu_03ba24): destructor of a
// resource holder; releases the +4 object through its vtable slot 0x2C,
// resets the subsystems, then frees the object when the mode is positive.
//
// Flags (cflags_rel, GC/2.7):
//     -O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_4ABAC(void);
void fn_1_1B1AB0(int, int);
void fn_1_1D366C(void);
void fn_1_1D47A0(void*);
void fn_1_1C4D6C(void);
void fn_1_1BBBE8(void);
void fn_80006E00(void*);
extern int lbl_1_bss_53058;
}

extern "C" void* fn_1_3BA24(char** self, short mode) {
    if (self != 0) {
        fn_1_4ABAC();
        char* obj = *self;
        void (*fn)(char*, char*) = *(void (**)(char*, char*))(*(char**)obj + 0x2C);
        fn(obj, self[1]);
        self[1] = 0;
        fn_1_1B1AB0(0, 1);
        fn_1_1D366C();
        fn_1_1D47A0((void*)lbl_1_bss_53058);
        fn_1_1C4D6C();
        fn_1_1BBBE8();
        fn_1_1B1AB0(0, 0);
        if (mode > 0)
            fn_80006E00(self);
    }
    return self;
}
