// Engine unit .text 0x8012DC70..0x8012DC94: forwarder around one call
// (retail fn_8012DC70, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_800F9F40(void* p);

extern "C" void fn_8012DC70(void* self) {
    fn_800F9F40(*(void**)((char*)self + 0x20));
}
