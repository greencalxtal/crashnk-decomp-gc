// Engine unit .text 0x80143378..0x8014339C: forwarder around one call
// (retail fn_80143378, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_801425C0(void* p);

extern "C" void fn_80143378(void* self) {
    fn_801425C0(*(void**)((char*)self + 0x10));
}
