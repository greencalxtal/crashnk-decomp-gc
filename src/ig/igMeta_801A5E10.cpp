// Engine unit .text 0x801A5E10..0x801A5E34: forwarder around one call
// (retail fn_801A5E10, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801A5E54(void* p);

extern "C" void fn_801A5E10(void* self) {
    fn_801A5E54(*(void**)((char*)self + 0xC));
}
