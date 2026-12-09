// Engine unit .text 0x80198734..0x80198758: forwarder around one call
// (retail fn_80198734, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8019C644(void* p);

extern "C" void fn_80198734(void* self) {
    fn_8019C644(*(void**)((char*)self + 0x4));
}
