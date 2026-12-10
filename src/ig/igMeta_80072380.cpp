// Engine unit .text 0x80072380..0x800723C4: constructor-like helper that runs a
// base initializer and installs a vtable and a flag (fn_80072380).
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_80054A14(void* self);
extern "C" char lbl_801FDA20[];

extern "C" void* fn_80072380(void* self) {
    fn_80054A14(self);
    *(void**)self = lbl_801FDA20;
    *(unsigned short*)((char*)self + 0x14) = 8;
    return self;
}
