// Engine unit .text 0x8001C8EC..0x8001CA00: lazy singleton creation of three
// engine objects (3 functions). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void* fn_80054328(void* a, void* b, void* c, int size);

#define IG_LAZY_SINGLETON(NAME, SLOT, BASE, O1, O2, O3, SIZE) \
    extern "C" void* SLOT;                                   \
    extern "C" char BASE[];                                  \
    extern "C" void* NAME() {                                \
        char* base = BASE;                                   \
        if (SLOT == 0)                                       \
            SLOT = fn_80054328(base + O1, base + O2, base + O3, SIZE); \
        return SLOT;                                         \
    }

IG_LAZY_SINGLETON(fn_8001C8EC, lbl_802329B0, lbl_801F08A8, 0x60, 0x40, 0x50, 4)
IG_LAZY_SINGLETON(fn_8001C948, lbl_802329B8, lbl_801F0920, 0x60, 0x40, 0x50, 4)
IG_LAZY_SINGLETON(fn_8001C9A4, lbl_802329C0, lbl_801F0990, 0xCC, 0x8C, 0xAC, 8)
