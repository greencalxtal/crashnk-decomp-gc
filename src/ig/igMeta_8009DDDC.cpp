// Engine unit .text 0x8009DDDC..0x8009DE00: forwarder around one call
// (retail fn_8009DDDC, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8005B9F8(void* p);

extern "C" void fn_8009DDDC(void* self) {
    fn_8005B9F8(*(void**)((char*)self + 0x8));
}
