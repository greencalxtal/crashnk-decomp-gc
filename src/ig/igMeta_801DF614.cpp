// Engine unit .text 0x801DF614..0x801DF638: forwarder around one call
// (retail fn_801DF614, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801AFB20(void* p);

extern "C" void fn_801DF614(void* self) {
    fn_801AFB20(*(void**)((char*)self + 0xA8));
}
