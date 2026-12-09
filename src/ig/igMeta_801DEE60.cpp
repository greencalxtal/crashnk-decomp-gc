// Engine unit .text 0x801DEE60..0x801DEE84: forwarder around one call
// (retail fn_801DEE60, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801CCBD8(void* p);

extern "C" void fn_801DEE60(void* self) {
    fn_801CCBD8(*(void**)((char*)self + 0x40));
}
