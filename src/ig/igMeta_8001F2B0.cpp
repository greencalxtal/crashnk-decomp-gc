// Engine unit .text 0x8001F2B0..0x8001F2F4: constructor-like helper that runs a
// base initializer and installs a vtable and a flag (1 function). Flags:
// cflags_engine in configure.py (GC/2.7).

extern "C" void fn_80054A14(void* self);
extern "C" char lbl_801F0F54[];

extern "C" void* fn_8001F2B0(void* self) {
    fn_80054A14(self);
    *(void**)self = lbl_801F0F54;
    *(unsigned short*)((char*)self + 0x14) = 1;
    return self;
}
