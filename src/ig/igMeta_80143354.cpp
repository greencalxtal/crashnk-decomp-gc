// Engine unit .text 0x80143354..0x80143378: forwarder around one call
// (retail fn_80143354, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_80142500(void* p);

extern "C" void fn_80143354(void* self) {
    fn_80142500(*(void**)((char*)self + 0x10));
}
