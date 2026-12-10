// REL unit .text 0x13BB20..0x13BB68 (carved from auto/tu_13bb20).
//
// Calls the handler at self[index].+0x54 with (index, a, b, self[index].+0x58)
// when it is set.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_13BB20(void* self, int index, void* a, void* b) {
    char* entry = (char*)self + index * 8;
    void (*handler)(int, void*, void*, void*) = *(void (**)(int, void*, void*, void*))(entry + 0x54);
    if (handler != 0)
        handler(index, a, b, *(void**)(entry + 0x58));
}
