// Engine unit .text 0x801A5DCC..0x801A5DF0: forwarder around one call
// (retail fn_801A5DCC, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8019E588(void* p);

extern "C" void fn_801A5DCC(void* self, void* a) {
    fn_8019E588(a);
}
