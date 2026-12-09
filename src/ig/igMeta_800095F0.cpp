// Engine unit .text 0x800095F0..0x80009614: forwarder around one call
// (retail TRKDestructEvent, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8000A588(void* p);

extern "C" void TRKDestructEvent(void* self) {
    fn_8000A588(*(void**)((char*)self + 0x8));
}
