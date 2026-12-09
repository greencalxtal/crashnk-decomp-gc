// Engine unit .text 0x800878C4..0x800878E8: forwarder around one call
// (retail fn_800878C4, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8005BE88(void* p);

extern "C" void fn_800878C4(void* self) {
    fn_8005BE88(*(void**)((char*)self + 0xC));
}
