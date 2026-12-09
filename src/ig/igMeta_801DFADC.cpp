// Engine unit .text 0x801DFADC..0x801DFB00: forwarder around one call
// (retail fn_801DFADC, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801AED30(void* p);

extern "C" void fn_801DFADC(void* self) {
    fn_801AED30(*(void**)((char*)self + 0xA8));
}
