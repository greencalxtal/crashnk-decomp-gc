// Engine unit .text 0x80148768..0x8014878C: forwarder around one call
// (retail fn_80148768, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8014914C(void* p, const float* v);

extern "C" void fn_80148768(void* self, const float* v) {
#ifdef PORT
    if (!self) return;
#endif
    fn_8014914C(*(void**)((char*)self + 0x10), v);
}
