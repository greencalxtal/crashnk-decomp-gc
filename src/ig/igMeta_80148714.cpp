// Engine unit .text 0x80148714..0x80148738: forwarder around one call
// (retail fn_80148714, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801490A4(void* p);

extern "C" void fn_80148714(void* self) {
    fn_801490A4(*(void**)((char*)self + 0x10));
}
