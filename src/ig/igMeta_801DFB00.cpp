// Engine unit .text 0x801DFB00..0x801DFB24: forwarder around one call
// (retail fn_801DFB00, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801AED30(void* p);

extern "C" void fn_801DFB00(void* self) {
    fn_801AED30(*(void**)((char*)self + 0xA8));
}
