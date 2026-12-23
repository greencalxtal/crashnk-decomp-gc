// Engine unit .text 0x801361BC..0x801361E0: forwarder around one call
// (retail fn_801361BC, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801361E0(void* p, void* value, void* fn);

extern "C" void fn_801361BC(void* self, void* value, void* fn) {
    fn_801361E0(*(void**)((char*)self + 0x1C), value, fn);
}
