// Engine unit .text 0x800649A4..0x800649C8: forwarder around one call
// (retail fn_800649A4, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8005B9F8(void* p);

extern "C" void fn_800649A4(void* self) {
    fn_8005B9F8(*(void**)((char*)self + 0xC));
}
