// Engine unit .text 0x800214F0..0x80021534: constructor-like helper that runs a
// base initializer and installs a vtable and a flag (1 function). Twin of
// igMeta_8001F2B0.cpp with its own symbols.
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_80054A14(void* self);
extern "C" char lbl_801F13EC[];

extern "C" void* fn_800214F0(void* self) {
    fn_80054A14(self);
    *(void**)self = lbl_801F13EC;
    *(unsigned short*)((char*)self + 0x14) = 1;
    return self;
}
