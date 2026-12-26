// Engine unit .text 0x8016A4A8..0x8016A4CC: forwarder around one call
// (retail fn_8016A4A8, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8002954C(void* p, unsigned int key);

extern "C" void fn_8016A4A8(void* self, unsigned int key) {
    fn_8002954C(*(void**)((char*)self + 0x8), key);
}
