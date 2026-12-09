// Engine unit .text 0x801DF65C..0x801DF680: forwarder around one call
// (retail fn_801DF65C, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801AFB60(void* p);

extern "C" void fn_801DF65C(void* self) {
    fn_801AFB60(*(void**)((char*)self + 0xA8));
}
