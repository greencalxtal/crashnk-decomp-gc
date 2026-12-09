// Engine unit .text 0x800930C0..0x800930EC: forwarder around one call
// (retail fn_800930C0, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_800E3180(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7);

extern "C" void fn_800930C0(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7) {
    fn_800E3180(a1, *(void**)((char*)a0 + 0xC), a2, a3, a4, a5, a6, a7);
}
