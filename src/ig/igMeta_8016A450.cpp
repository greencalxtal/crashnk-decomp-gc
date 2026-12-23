// Engine unit .text 0x8016A450..0x8016A474: forwarder around one call
// (retail fn_8016A450, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_80028F0C(void* p, void* value, void* fn);

// r4/r5 are never written in retail: they pass through to fn_80028F0C unchanged.
extern "C" void fn_8016A450(void* self, void* value, void* fn) {
    fn_80028F0C(*(void**)((char*)self + 0x8), value, fn);
}
