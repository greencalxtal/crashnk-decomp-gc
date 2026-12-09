// Engine unit .text 0x801986C8..0x801986EC: forwarder around one call
// (retail fn_801986C8, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8019C5C4(void* p);

extern "C" void fn_801986C8(void* self) {
    fn_8019C5C4(*(void**)((char*)self + 0x4));
}
