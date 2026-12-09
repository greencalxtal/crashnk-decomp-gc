// Engine unit .text 0x801986EC..0x80198710: forwarder around one call
// (retail fn_801986EC, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8019C5CC(void* p);

extern "C" void fn_801986EC(void* self) {
    fn_8019C5CC(*(void**)((char*)self + 0x4));
}
