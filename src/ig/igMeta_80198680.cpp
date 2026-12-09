// Engine unit .text 0x80198680..0x801986A4: forwarder around one call
// (retail fn_80198680, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8019C5B4(void* p);

extern "C" void fn_80198680(void* self) {
    fn_8019C5B4(*(void**)((char*)self + 0x4));
}
