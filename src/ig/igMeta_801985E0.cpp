// Engine unit .text 0x801985E0..0x80198604: forwarder around one call
// (retail fn_801985E0, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8019C584(void* p);

extern "C" void fn_801985E0(void* self) {
    fn_8019C584(*(void**)((char*)self + 0x4));
}
