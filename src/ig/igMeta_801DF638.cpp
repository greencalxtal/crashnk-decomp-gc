// Engine unit .text 0x801DF638..0x801DF65C: forwarder around one call
// (retail fn_801DF638, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801AFAF4(void* p);

extern "C" void fn_801DF638(void* self) {
    fn_801AFAF4(*(void**)((char*)self + 0xA8));
}
