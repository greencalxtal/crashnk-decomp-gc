// Engine unit .text 0x80166BCC..0x80166BF0: forwarder around one call
// (retail fn_80166BCC, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_80028F0C(void* p, void* value, void* fn);

extern "C" void fn_80166BCC(void* self, void* value, void* fn) {
    fn_80028F0C(*(void**)((char*)self + 0x1C), value, fn);
}
