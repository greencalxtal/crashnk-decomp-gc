// REL unit .text 0x264330..0x2643C8 (fn_1_264330).
//
// Havok singleton getter: the first call clears the instance pointer, then the
// instance is allocated (0x70 bytes, alignment 0x13), its +4 size word is
// stored before the null test (as retail does), it is constructed and
// registered with fn_1_2372CC next to its storage slot. Returns the instance.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct HavokSingleton {
    void* vt;  // 0x00
    u32 f4;    // 0x04
    u8 pad8[0x68];
};

extern "C" {
extern void* lbl_1_bss_66B44;
extern char lbl_1_bss_66B48;
extern void* fn_1_236D64(u32 size, int align);
extern void fn_1_265FBC(void* obj);
extern void fn_1_2372CC(void* obj, void** slot);
}

extern "C" void* fn_1_264330(void) {
    if (!lbl_1_bss_66B48) {
        lbl_1_bss_66B44 = 0;
        lbl_1_bss_66B48 = 1;
    }
    if (!lbl_1_bss_66B44) {
        HavokSingleton* o = (HavokSingleton*)fn_1_236D64(0x70, 0x13);
        o->f4 = 0x70;
        if (o != 0) {
            fn_1_265FBC(o);
        }
        lbl_1_bss_66B44 = o;
        fn_1_2372CC(o, &lbl_1_bss_66B44);
    }
    return lbl_1_bss_66B44;
}
