// REL unit .text 0x7164..0x71AC (carved from auto/tu_007164).
//
// When the object at self+0x5DCC is ready, runs fn_1_138CF0 and fn_1_138D58
// on it.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" {
u8 fn_1_138CE8(void*);
void fn_1_138CF0(void*);
void fn_1_138D58(void*);

void fn_1_7164(char* self) {
    if (!fn_1_138CE8(*(void**)(self + 0x5DCC)))
        return;
    fn_1_138CF0(*(void**)(self + 0x5DCC));
    fn_1_138D58(*(void**)(self + 0x5DCC));
}
}
