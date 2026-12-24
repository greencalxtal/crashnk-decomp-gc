// main_rel unit .text 0x69890-0x699EC
//
// fn_1_69890: one-time setup of the record table. The first call sets the
// done flag at lbl_1_bss_D270 and registers six named records through
// fn_1_68BBC (name from the pool at +0x160..+0x1D8, key +0xE8, flag a3 = 1);
// every call then runs the fn_1_11310 teardown on the engine global.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_69890: same six registrations, arguments, done-flag test and
//   teardown call; mwcc keeps the argument registers in other places.
//
// Arguments and pool offsets were read from the retail disassembly.

typedef unsigned char u8;
typedef signed int s32;

#define POOL(off) ((const char*)lbl_1_data_D130 + (off))

// engine globals
extern "C" u8 lbl_1_data_D130[];
extern "C" u8 lbl_1_bss_D270;
extern "C" void* lbl_1_bss_4604;

// callees (other units or SDK)
extern "C" s32 fn_1_68BBC(void* self, const char* name, const char* key, s32 a3, s32 a4,
                         u8 a5, s32 a6, s32 a7, s32 a8);
extern "C" void fn_1_11310(void* p);

extern "C" void fn_1_69890(void* self) {
    if (lbl_1_bss_D270 == 0) {
        fn_1_68BBC(self, POOL(0x160), POOL(0xE8), 1, 0, 0, 0, 0, 0);
        fn_1_68BBC(self, POOL(0x178), POOL(0xE8), 1, 0, 0, 0, 0, 0);
        fn_1_68BBC(self, POOL(0x190), POOL(0xE8), 1, 0, 0, 0, 0, 0);
        fn_1_68BBC(self, POOL(0x1A8), POOL(0xE8), 1, 0, 0, 0, 0, 0);
        fn_1_68BBC(self, POOL(0x1C0), POOL(0xE8), 1, 0, 0, 0, 0, 0);
        fn_1_68BBC(self, POOL(0x1D8), POOL(0xE8), 1, 0, 0, 0, 0, 0);
    }
    fn_1_11310(lbl_1_bss_4604);
}
