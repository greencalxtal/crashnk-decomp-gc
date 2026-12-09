// Engine unit .text 0x80198478..0x8019849C: forwarder around one call
// (retail fn_80198478, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8019E588(void* p);

extern "C" void fn_80198478(void* self, void* a) {
    fn_8019E588(a);
}
