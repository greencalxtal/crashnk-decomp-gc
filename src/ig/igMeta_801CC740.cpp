// Engine unit .text 0x801CC740..0x801CC768: forwarder around one call
// (retail fn_801CC740, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void ADXT_SetOutPan(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7);

extern "C" void fn_801CC740(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7) {
    ADXT_SetOutPan(*(void**)((char*)*(void**)((char*)a0 + 0x1B74) + 0x0), a1, a2, a3, a4, a5, a6, a7);
}
