// Engine unit .text 0x8006EA40..0x8006EA68: forwarder around one call
// (retail fn_8006EA40, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_80074008(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7);

extern "C" void fn_8006EA40(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7) {
    fn_80074008(a1, a2, a2, a3, a4, a5, a6, a7);
}
