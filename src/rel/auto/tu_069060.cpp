// main_rel unit .text 0x69060-0x69124
//
// fn_1_69060: walks the record table of 0x54-byte entries and re-opens every
// unnamed-free record whose key (+0x54) matches, through fn_1_69230, then runs
// the fn_1_69688 refresh. fn_1_69100 is the one-record form of fn_1_69230
// with flag 1.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_69060: same record test, same calls and order; mwcc keeps the loop
//   counters in other registers.
// - fn_1_69100: same call with flag 1; a tail call in retail, a normal call here.
//
// Offsets read from the retail disassembly.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;

#define OFS(T, p, off) (*(T*)((u8*)(p) + (off)))

extern "C" s32 fn_1_69230(void* self, s32 idx, s32 flag);
extern "C" void fn_1_69688(void* self);

extern "C" void fn_1_69060(void* self, s32 key) {
    u8* base = (u8*)self;
    for (s32 i = 0; i < OFS(s32, base, 0x1F8C); i++) {
        u8* e = base + i * 0x54;
        if (OFS(s8, e, 0xC) != 0 && OFS(s32, e, 0x50) == 0 && OFS(s32, e, 0x54) == key &&
            OFS(u8, e, 0x58) == 0) {
            fn_1_69230(self, i, 1);
        }
    }
    fn_1_69688(self);
}

// returns fn_1_69230's result (1), as the retail tail-forwarded r3 does
extern "C" s32 fn_1_69100(void* self, s32 idx) {
    return fn_1_69230(self, idx, 1);
}
