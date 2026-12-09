// Engine unit .text 0x80198758..0x8019877C: forwarder around one call
// (retail fn_80198758, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8019C64C(void* p);

extern "C" void fn_80198758(void* self) {
    fn_8019C64C(*(void**)((char*)self + 0x4));
}
