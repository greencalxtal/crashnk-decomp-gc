// Engine unit .text 0x801486B4..0x801486D8: forwarder around one call
// (retail fn_801486B4, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_80148FFC(void* p);

extern "C" void fn_801486B4(void* self) {
    fn_80148FFC(*(void**)((char*)self + 0x10));
}
