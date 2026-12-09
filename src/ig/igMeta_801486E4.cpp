// Engine unit .text 0x801486E4..0x80148708: forwarder around one call
// (retail fn_801486E4, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_80149050(void* p);

extern "C" void fn_801486E4(void* self) {
    fn_80149050(*(void**)((char*)self + 0x10));
}
