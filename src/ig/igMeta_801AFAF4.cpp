// Engine unit .text 0x801AFAF4..0x801AFB20: forwarder around one call
// (retail fn_801AFAF4, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801AEB7C(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7);

extern "C" void fn_801AFAF4(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7) {
    fn_801AEB7C(*(void**)((char*)a0 + 0x58), *(void**)((char*)a0 + 0x5C), a2, a3, a4, a5, a6, a7);
}
