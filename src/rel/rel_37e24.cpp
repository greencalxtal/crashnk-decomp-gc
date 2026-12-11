// REL unit .text 0x37E24..0x37F70 (inside auto/tu_037e24): a handle holder's
// constructor, destructor and the per-frame scale update.
//
// Flags (cflags_rel, GC/2.7):
//     -O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_27C0;
extern char* lbl_1_bss_1ED2C;
extern char* lbl_1_bss_84C0;
extern char* lbl_1_bss_B130;
extern float lbl_1_rodata_142AC;
void* fn_1_9A1D0(void*);
void fn_1_9A224(void*);
void fn_80006E00(void*);
void fn_1_231134(void*, float, float);
}

extern "C" char* fn_1_37E24(char* self, void* handle) {
    *(void**)self = handle;
    if (*(int*)(lbl_1_bss_27C0 + 0x54) != 4 ||
        *(int*)(lbl_1_bss_27C0 + 0x58) != 0xF ||
        *(unsigned char*)(*(char**)(lbl_1_bss_1ED2C + 0x28) + 0x10) == 0)
        *(void**)(self + 8) = fn_1_9A1D0(handle);
    *(int*)(self + 0xC) = 0;
    return self;
}

extern "C" char* fn_1_37EA8(char* self, short mode) {
    if (self != 0) {
        if (*(void**)(self + 8) != 0)
            fn_1_9A224(*(void**)(self + 8));
        if (mode > 0)
            fn_80006E00(self);
    }
    return self;
}

extern "C" void fn_1_37F04(void) {
    float scale = lbl_1_rodata_142AC;
    fn_1_231134(*(void**)(lbl_1_bss_B130 + 4),
                scale * (float)*(int*)(*(char**)(lbl_1_bss_84C0 + 4) + 8),
                scale);
}
