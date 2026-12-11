// REL unit .text 0xF540..0xF5C8 (inside auto/tu_fb20): release the two
// +8/+0xC objects through their vtables and clear them.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef void (*VoidCharFn)(char*);

extern "C" {
extern char* lbl_1_bss_12C5C;

void fn_1_4E350(char* a, char* b);

void fn_1_F540(char* self);
}

void fn_1_F540(char* self) {
    if (*(char**)(self + 8) != 0) {
        char* a = *(char**)(self + 0xC);
        fn_1_4E350(lbl_1_bss_12C5C, a);
        *(int*)(*(char**)(self + 8) + 0x1C) = 0;
        a = *(char**)(self + 0xC);
        VoidCharFn release = (VoidCharFn)(*(void**)((char*)*(void**)(a + 4) + 0xC));
        release(a);
        char* b = *(char**)(self + 8);
        VoidCharFn destroy = (VoidCharFn)(*(void**)((char*)*(void**)(b + 4) + 0x18));
        destroy(b);
        *(char**)(self + 8) = 0;
        *(char**)(self + 0xC) = 0;
    }
}
