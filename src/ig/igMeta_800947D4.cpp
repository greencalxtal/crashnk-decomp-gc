// Engine unit .text 0x800947D4..0x80094800: forwarder around one call
// (retail fn_800947D4, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_800E051C(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7);

extern "C" void fn_800947D4(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7) {
    fn_800E051C(a1, *(void**)((char*)a0 + 0xC), a2, a3, a4, a5, a6, a7);
}
