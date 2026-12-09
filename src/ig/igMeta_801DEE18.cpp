// Engine unit .text 0x801DEE18..0x801DEE3C: forwarder around one call
// (retail fn_801DEE18, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801CCCE4(void* p);

extern "C" void fn_801DEE18(void* self) {
    fn_801CCCE4(*(void**)((char*)self + 0x40));
}
