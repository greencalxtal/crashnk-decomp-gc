// Engine unit .text 0x80148738..0x8014875C: forwarder around one call
// (retail fn_80148738, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801490F8(void* p);

extern "C" void fn_80148738(void* self) {
    fn_801490F8(*(void**)((char*)self + 0x10));
}
