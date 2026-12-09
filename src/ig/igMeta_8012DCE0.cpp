// Engine unit .text 0x8012DCE0..0x8012DD04: forwarder around one call
// (retail fn_8012DCE0, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_800FA014(void* p);

extern "C" void fn_8012DCE0(void* self) {
    fn_800FA014(*(void**)((char*)self + 0x20));
}
