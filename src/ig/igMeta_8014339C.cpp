// Engine unit .text 0x8014339C..0x801433C0: forwarder around one call
// (retail fn_8014339C, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_80142630(void* p);

extern "C" void fn_8014339C(void* self) {
    fn_80142630(*(void**)((char*)self + 0x10));
}
