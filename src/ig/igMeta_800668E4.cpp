// Engine unit .text 0x800668E4..0x80066928: constructor-like helper that runs a
// base initializer and installs a vtable and a flag (fn_800668E4).
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_80054A14(void* self);
extern "C" char lbl_801FBF1C[];

extern "C" void* fn_800668E4(void* self) {
    fn_80054A14(self);
    *(void**)self = lbl_801FBF1C;
    *(unsigned short*)((char*)self + 0x14) = 2;
    return self;
}
