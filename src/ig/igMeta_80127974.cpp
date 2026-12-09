// Engine unit .text 0x80127974..0x80127998: forwarder around one call
// (retail fn_80127974, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8005B9F8(void* p);

extern "C" void fn_80127974(void* self) {
    fn_8005B9F8(*(void**)((char*)self + 0x20));
}
