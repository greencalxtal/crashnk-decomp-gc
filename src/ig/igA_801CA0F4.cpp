// Engine unit .text 0x801CA0F4..0x801CB2DC: CRI middleware helpers over a
// small context (CRI block docs/CENSUS.md). Every function walks 16 rows of
// 16 bytes from a source at ctx->stride bytes per row and writes them into
// the destination in a split layout: row r, byte i lands at
//   r*8 + (r >= 8 ? 0x40 : 0) + (i >= 8 ? 0x40 : 0) + (i & 7)
// i.e. four 64-byte blocks (rows 0-7/8-15 by byte halves 0-7/8-15).
//   fn_801CA0F4: out[i] = (a[i] + a[i+1] + b[i] + b[i+1] + 2) >> 2
//   fn_801CA320: out[i] = (a[i] + a[i+1]) / 2
//   fn_801CA790: out[i] = (a[i] + b[i]) / 2
//   fn_801CAC50: out[i] = a[i] (plain copy; retail dispatches on the source
//     alignment and rounds the stride down to the load size - 8/4/2 for
//     alignments 0/4/2|6, unrounded for odd alignments - kept here)
//   fn_801CB2B0: copies the 16 zero bytes at lbl_801EBC48 over ctx +0x34.
// Retail implements the averages as SWAR word tricks behind a runtime
// alignment switch on the source pointer (and reads byte 16 of each row in
// fn_801CA0F4/fn_801CA320, as below); the byte loops here are the same
// arithmetic without depending on the GameCube byte order. Retail's dcbt
// prefetches have no architectural effect and are dropped.
// Reconstructed from the retail disassembly; every offset above was traced
// in the asm. Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): byte loops instead of
// retail's alignment-dispatched word loads/stores.

#include "ig/ig_types.h"

extern "C" {
// 16 zero bytes in .rodata owned by another unit (auto_06_801E6EB8_rodata).
extern igU32 lbl_801EBC48[4];
}

struct CriCtx {
    igU8 _00[0x18];
    igU8* dst;       // 0x18
    igU8 _1C[4];
    igS32 stride;    // 0x20
    igU8* srcA;      // 0x24
    igU8* srcB;      // 0x28
    igU8 _2C[8];
    igU32 zeroed[4]; // 0x34
};

// Destination byte offset of row r, byte i (see header comment).
static igU32 dstOffset(igS32 row, igS32 i) {
    return (igU32)(row * 8 + (row >= 8 ? 0x40 : 0) + (i >= 8 ? 0x40 : 0) + (i & 7));
}

extern "C" void fn_801CA0F4(CriCtx* ctx) {
    igU8* a = ctx->srcA;
    igU8* b = ctx->srcB;
    igS32 row;
    igS32 i;
    for (row = 0; row < 16; row++) {
        for (i = 0; i < 16; i++) {
            ctx->dst[dstOffset(row, i)] =
                (igU8)((a[i] + a[i + 1] + b[i] + b[i + 1] + 2) >> 2);
        }
        a += ctx->stride;
        b += ctx->stride;
    }
}

extern "C" void fn_801CA320(CriCtx* ctx) {
    igU8* a = ctx->srcA;
    igS32 row;
    igS32 i;
    for (row = 0; row < 16; row++) {
        for (i = 0; i < 16; i++) {
            ctx->dst[dstOffset(row, i)] = (igU8)((a[i] + a[i + 1]) >> 1);
        }
        a += ctx->stride;
    }
}

extern "C" void fn_801CA790(CriCtx* ctx) {
    igU8* a = ctx->srcA;
    igU8* b = ctx->srcB;
    igS32 row;
    igS32 i;
    for (row = 0; row < 16; row++) {
        for (i = 0; i < 16; i++) {
            ctx->dst[dstOffset(row, i)] = (igU8)((a[i] + b[i]) >> 1);
        }
        a += ctx->stride;
        b += ctx->stride;
    }
}

extern "C" void fn_801CAC50(CriCtx* ctx) {
    igU8* a = ctx->srcA;
    igS32 stride = ctx->stride;
    igS32 row;
    igS32 i;
    // Retail's alignment dispatch rounds the stride down to its load size.
    switch ((igU32)a & 7) {
    case 0:
        stride &= ~7;
        break;
    case 4:
        stride &= ~3;
        break;
    case 2:
    case 6:
        stride &= ~1;
        break;
    default:
        break;
    }
    for (row = 0; row < 16; row++) {
        for (i = 0; i < 16; i++) {
            ctx->dst[dstOffset(row, i)] = a[i];
        }
        a += stride;
    }
}

extern "C" void fn_801CB2B0(CriCtx* ctx) {
    ctx->zeroed[0] = lbl_801EBC48[0];
    ctx->zeroed[1] = lbl_801EBC48[1];
    ctx->zeroed[2] = lbl_801EBC48[2];
    ctx->zeroed[3] = lbl_801EBC48[3];
}
