// Engine unit .text 0x8019865C..0x80198680: forwarder around one call
// (retail fn_8019865C, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8019C5AC(void* p);

extern "C" void fn_8019865C(void* self) {
    fn_8019C5AC(*(void**)((char*)self + 0x4));
}
