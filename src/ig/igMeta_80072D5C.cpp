// Engine unit .text 0x80072D5C..0x80072DA0: constructor-like helper that runs a
// base initializer and installs a vtable and a flag (fn_80072D5C).
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_80054A14(void* self);
extern "C" char lbl_801FDC5C[];

extern "C" void* fn_80072D5C(void* self) {
    fn_80054A14(self);
    *(void**)self = lbl_801FDC5C;
    *(unsigned short*)((char*)self + 0x14) = 2;
    return self;
}
