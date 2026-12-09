// Engine unit .text 0x8008C560..0x8008C58C: forwarder around one call
// (retail fn_8008C560, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_800E472C(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7);

extern "C" void fn_8008C560(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7) {
    fn_800E472C(a1, *(void**)((char*)a0 + 0xC), a2, a3, a4, a5, a6, a7);
}
