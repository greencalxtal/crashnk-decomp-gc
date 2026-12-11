// REL unit .text 0xB9F50..0xB9F9C (weapons: release).
//
// fn_1_B9F50 calls the base release and clears +0xB0 when it still holds the
// released argument. The destructor after it is a twin unit.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0b9f50.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" {
void fn_1_B6164(void* self, void* p);

void fn_1_B9F50(void* self, void* p) {
    fn_1_B6164(self, p);
    if (p == *(void**)((u8*)self + 0xB0))
        *(void**)((u8*)self + 0xB0) = 0;
}
}
