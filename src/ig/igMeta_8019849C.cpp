// Engine unit .text 0x8019849C..0x801984C0: forwarder around one call
// (retail fn_8019849C, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8019E588(void* p);

extern "C" void fn_8019849C(void* self, void* a) {
    fn_8019E588(a);
}
