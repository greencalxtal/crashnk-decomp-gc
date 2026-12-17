// REL unit .text 0xA7FC..0xA810: copies the word at +4 to +12, then the word
// at +8 to +4 (a two-field shift of the object's words).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_A7FC(void* p) {
    *(int*)((char*)p + 12) = *(int*)((char*)p + 4);
    *(int*)((char*)p + 4) = *(int*)((char*)p + 8);
}
