// Engine unit .text 0x80096C40..0x80096C64: forwarder around one call
// (retail fn_80096C40, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_800A6E3C(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7);

extern "C" void fn_80096C40(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7) {
    fn_800A6E3C((void*)((char*)a0 + 0xC), a1, a2, a3, a4, a5, a6, a7);
}
