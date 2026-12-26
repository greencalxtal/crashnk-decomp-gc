// REL unit .text 0x20E74..0x20EB0 (carved from auto/tu_020dc4).
//
// Dispatches through vtable slot 0x10 of the object at lbl_1_bss_7178: the
// object's +4 word is the vtable and +4 is also the receiver; the argument
// is self->[0].
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern void* lbl_1_bss_7178;

typedef int (*Slot)(void*, void*);

int fn_1_20E74(void* self) {
    char* obj = (char*)lbl_1_bss_7178;
    char* vt = (char*)*(void**)(obj + 4);
    Slot slot = (Slot)*(void**)(vt + 0x10);
    return slot(obj + 4, *(void**)self);
}
}
