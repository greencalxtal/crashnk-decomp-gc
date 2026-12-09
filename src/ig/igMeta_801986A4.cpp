// Engine unit .text 0x801986A4..0x801986C8: forwarder around one call
// (retail fn_801986A4, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8019C5BC(void* p);

extern "C" void fn_801986A4(void* self) {
    fn_8019C5BC(*(void**)((char*)self + 0x4));
}
