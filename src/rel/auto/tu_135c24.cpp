// main_rel unit .text 0x135C24-0x135D50
//
// _prolog / _epilog: run the .ctors / .dtors function tables. _unresolved:
// OSPanic for an unresolved import. fn_1_135D08 registers the fragment once
// (state word == -2 means unset).

typedef signed int s32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

typedef void (*InitFn)(void);

extern "C" InitFn _ctors[];
extern "C" InitFn _dtors[];
extern "C" char dtk_pad2[];
extern "C" s32 lbl_1_data_18898;
extern "C" char lbl_1_data_18868[];
extern "C" char lbl_1_data_1887C[];

extern "C" void fn_1_8(void* a, void* b);
extern "C" void OSPanic(const char* file, int line, const char* msg, ...);
extern "C" s32 __register_fragment(void* info, char* TOC);

extern "C" void _prolog(void) {
    for (InitFn* p = _ctors; *p != 0; p++)
        (*p)();
    fn_1_8(0, 0);
}

extern "C" void _epilog(void) {
    for (InitFn* p = _dtors; *p != 0; p++)
        (*p)();
}

extern "C" void _unresolved(void) {
    OSPanic(lbl_1_data_18868, 0x61, lbl_1_data_1887C);
}

// Returns r2 (the TOC the loader sets). C cannot read r2, and _SDA2_BASE_ does
// not link in the REL, so this returns the pad symbol instead.
// shortcut: stand-in for the loader TOC, upgrade when the REL TOC value is known
extern "C" void* fn_1_135D00(void) {
    return dtk_pad2;
}

extern "C" void fn_1_135D08(void) {
    if (lbl_1_data_18898 == -2) {
        char* toc = (char*)fn_1_135D00();
        lbl_1_data_18898 = __register_fragment(dtk_pad2 + 0x24F0, toc);
    }
}
