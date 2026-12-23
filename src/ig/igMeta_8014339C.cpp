// Engine unit .text 0x8014339C..0x801433C0: forwarder around one call
// (retail fn_8014339C, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

// fn_80142630 reads r4 (index); retail fn_8014339C never writes r4, so it passes through.
extern "C" void fn_80142630(void* self, int index);

extern "C" void fn_8014339C(void* self, int index) {
    fn_80142630(*(void**)((char*)self + 0x10), index);
}
