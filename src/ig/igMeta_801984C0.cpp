// Engine unit .text 0x801984C0..0x801984E4: forwarder around one call
// (retail fn_801984C0, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8019C4CC(void* p);

extern "C" void fn_801984C0(void* self) {
    fn_8019C4CC(*(void**)((char*)self + 0x4));
}
