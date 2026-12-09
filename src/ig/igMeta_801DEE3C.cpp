// Engine unit .text 0x801DEE3C..0x801DEE60: forwarder around one call
// (retail fn_801DEE3C, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801CCB5C(void* p);

extern "C" void fn_801DEE3C(void* self) {
    fn_801CCB5C(*(void**)((char*)self + 0x40));
}
