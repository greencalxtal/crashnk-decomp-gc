// Engine unit .text 0x80198604..0x80198628: forwarder around one call
// (retail fn_80198604, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8019C58C(void* p);

extern "C" void fn_80198604(void* self) {
    fn_8019C58C(*(void**)((char*)self + 0x4));
}
