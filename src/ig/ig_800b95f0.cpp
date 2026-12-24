// Engine unit .text 0x800B95F0..0x800B964C: fn_800B95F0 checks that a 12-byte
// record table holds 0, 1, .., n-1 in its first word; fn_800B962C returns the
// third word of record idx when idx < count. Reconstructed from the retail
// disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igS32 s32;

extern "C" s32 fn_800B95F0(const char* tbl, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (*(const s32*)(tbl + i * 12) != i) {
            return 0;
        }
    }
    return 1;
}

extern "C" s32 fn_800B962C(s32 idx, const char* tbl, s32 count) {
    if (idx >= count) {
        return 0;
    }
    return *(const s32*)(tbl + idx * 12 + 8);
}
