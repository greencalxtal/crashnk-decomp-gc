// Engine unit .text 0x80198710..0x80198734: forwarder around one call
// (retail fn_80198710, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8019C638(void* p);

extern "C" void fn_80198710(void* self) {
    fn_8019C638(*(void**)((char*)self + 0x4));
}
