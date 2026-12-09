// Engine unit .text 0x801DFB24..0x801DFB48: forwarder around one call
// (retail fn_801DFB24, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801AEE24(void* p);

extern "C" void fn_801DFB24(void* self) {
    fn_801AEE24(*(void**)((char*)self + 0xA8));
}
