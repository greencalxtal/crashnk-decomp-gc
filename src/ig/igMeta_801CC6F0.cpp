// Engine unit .text 0x801CC6F0..0x801CC718: forwarder around one call
// (retail fn_801CC6F0, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void ADXT_SetOutVol(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7);

extern "C" void fn_801CC6F0(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7) {
    ADXT_SetOutVol(*(void**)((char*)*(void**)((char*)a0 + 0x1B74) + 0x0), a1, a2, a3, a4, a5, a6, a7);
}
