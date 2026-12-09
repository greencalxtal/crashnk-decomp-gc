// Engine unit .text 0x8006EB0C..0x8006EB30: forwarder around one call
// (retail fn_8006EB0C, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void free(void* p);

extern "C" void fn_8006EB0C(void* self, void* a) {
    free(a);
}
