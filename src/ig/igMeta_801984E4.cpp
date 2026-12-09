// Engine unit .text 0x801984E4..0x80198508: forwarder around one call
// (retail fn_801984E4, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8019C518(void* p);

extern "C" void fn_801984E4(void* self) {
    fn_8019C518(*(void**)((char*)self + 0x4));
}
