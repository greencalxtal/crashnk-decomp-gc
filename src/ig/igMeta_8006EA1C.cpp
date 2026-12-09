// Engine unit .text 0x8006EA1C..0x8006EA40: forwarder around one call
// (retail fn_8006EA1C, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_80073644(void* p);

extern "C" void fn_8006EA1C(void* self, void* a) {
    fn_80073644(a);
}
