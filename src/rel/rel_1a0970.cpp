// REL unit .text 0x1A0970..0x1A09B0 (carved from auto/tu_1a07c4).
//
// Calls vtable slot 0xC of the object at lbl_1_bss_4B0A0's +8 word with a
// two-word stack argument block {arg, self}.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern void* lbl_1_bss_4B0A0;

void fn_1_1A0970(void* self, void* arg) {
    void* args[2];
    args[0] = arg;
    args[1] = self;
    void* obj = lbl_1_bss_4B0A0;
    (*(void (**)(void*, void**))((char*)*(void**)((char*)obj + 8) + 0xC))(obj, args);
}
}
