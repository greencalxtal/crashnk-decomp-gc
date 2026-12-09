// Engine unit .text 0x8006BE44..0x8006BE68: forwarder around one call
// (retail fn_8006BE44, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8004B2E0(void* p);

extern "C" void fn_8006BE44(void* self) {
    fn_8004B2E0(*(void**)((char*)self + 0x10));
}
