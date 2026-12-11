// REL unit .text 0x236F64..0x23703C (inside auto/tu_236d64): put an object on
// the free list of its size class, or hand it to the large-block callbacks.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" char lbl_1_bss_60EF8[];

extern "C" void fn_1_236F64(char* self, unsigned index) {
    if (self == 0) {
        return;
    }
    if (index <= 0x200) {
        int bucket = (signed char)lbl_1_bss_60EF8[0x78 + index];
        *(int*)(lbl_1_bss_60EF8 + 0x27C + bucket * 4) -= 1;
        *(int*)(self + 0x4) = 0x3425234;
        *(void**)self = *(void**)(lbl_1_bss_60EF8 + 0x18 + bucket * 4);
        *(void**)(lbl_1_bss_60EF8 + 0x18 + bucket * 4) = self;
    } else {
        char* manager = *(char**)lbl_1_bss_60EF8;
        if (((unsigned char (*)(void*, void*))(*(void***)manager)[0x10 / 4])(manager, self)) {
            ((void (*)(void*, void*))(*(void***)manager)[0xC / 4])(manager, self);
        } else {
            char* other = *(char**)(lbl_1_bss_60EF8 + 0x4);
            ((void (*)(void*, void*))(*(void***)other)[0xC / 4])(other, self);
        }
    }
}
