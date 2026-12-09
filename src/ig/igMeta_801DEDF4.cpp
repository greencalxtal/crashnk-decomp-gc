// Engine unit .text 0x801DEDF4..0x801DEE18: forwarder around one call
// (retail fn_801DEDF4, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801CCC58(void* p);

extern "C" void fn_801DEDF4(void* self) {
    fn_801CCC58(*(void**)((char*)self + 0x40));
}
