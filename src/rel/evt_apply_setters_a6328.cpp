// REL: per-event "apply" setter stubs (each 0x20 B, .text, leaf + blr).
//
// Status (F4): all six functions byte-identical to retail (RAW, no
// masked words beyond none — the objects have no relocations that hide
// anything except the @ha/@l immediates, which are symbol-identical).
// Verified against orig/GCNE7D/sys/main.rel, REL .text offset 0xFC + addr.
//
// Each function initialises an 8-byte record through the caller's pointer:
//     rec->f0 = &lbl_1_data_104C4;   // shared per-event base pointer
//     rec->f0 = &lbl_1_data_<evt>;   // per-event table blob (overwrites f0!)
//     rec->f4 = arg;                 // s32 arg (event id from the handler)
// The second store is intentionally redundant in the source; mwcc keeps both
// stores (no DSE across the same base reg without a call). This is the
// source order the retail compiler reproduced.
//
// The `(s32)((u64)arg & 0xFFFFFFFFFFFFFFFFu)` no-op on arg is REQUIRED:
// with a plain `arg` the allocator splits the first lis/addi pair
// (addi r0,r6 instead of the fused addi r6,r6 and stw r6). The u64 mask
// routes arg through a different value pipeline, which reproduces the
// retail register assignment. Verified 32/32 bytes RAW per function.
//
// REL .text:0xA6328 (evt_conditionalsandworm's apply fn). One file per dtk auto unit.

typedef signed long s32;
typedef unsigned long long u64;

struct EvtData {
    void* evtSet;   // +0x00: receives two successive stores
    s32   field4;   // +0x04: the s32 argument
};

extern void* lbl_1_data_104C4;   // REL .data:0x104C4 (shared)
extern void* lbl_1_data_10510;   // REL .data:0x10510 (sandworm)
extern void* lbl_1_data_10560;   // REL .data:0x10560 (spinout)
extern void* lbl_1_data_10588;   // REL .data:0x10588 (boost)
extern void* lbl_1_data_105D8;   // REL .data:0x105D8 (falling)
extern void* lbl_1_data_10798;   // REL .data:0x10798 (shocked)
extern void* lbl_1_data_10830;   // REL .data:0x10830 (hitwallharsh)


// unit auto_00_000A6328 — evt_conditionalsandworm's apply fn
extern "C" extern s32 fn_1_A6328(struct EvtData* p, s32 arg) {
    p->evtSet = &lbl_1_data_104C4;
    p->evtSet = &lbl_1_data_10510;
    p->field4 = (s32)((u64)arg & 0xFFFFFFFFFFFFFFFFu);
    return (s32)p; // retail leaves r3 (p) untouched; evt_conditionalsandworm uses it
}
