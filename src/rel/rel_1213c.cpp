// REL unit .text 0x1213C..0x121C4 (inside auto/tu_12014): check whether the
// +8 object can be reused; otherwise reset the sound state and return 0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char (*UCharFn)(char*);

extern "C" {
extern char* lbl_1_bss_28B0;
extern unsigned char lbl_1_data_21D9;

unsigned char fn_1_AD170(char* wrapper);
void fn_1_9550(char* list, char* item);

int fn_1_1213C(char* self);
}

int fn_1_1213C(char* self) {
    char* wrapper = *(char**)(self + 8);
    char* obj = *(char**)(wrapper + 4);
    UCharFn query = (UCharFn)(*(void**)((char*)*(void**)obj + 0xA0));
    if (query(obj) != 0) {
        if (fn_1_AD170(wrapper) != 0)
            return 1;
    }
    char* p = lbl_1_bss_28B0 + 0x70;
    *(unsigned char*)(p + 5) = lbl_1_data_21D9;
    fn_1_9550(*(char**)(p + 8), p);
    return 0;
}
