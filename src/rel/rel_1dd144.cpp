// REL unit .text 0x1DD144..0x1DD184 (VV rendering: list release).
//
// The rest of the original TU stays in auto/tu_1dce6c.cpp. Names are local
// placeholders: only offsets and call targets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" {
void fn_8005A814(void* self, void* p);
void fn_80112FA0(void* self);

void fn_1_1DD144(void* self) {
    void* p = *(void**)((u8*)self + 0x40);
    if (p != 0) fn_8005A814(self, p);
    fn_80112FA0(self);
}
}
