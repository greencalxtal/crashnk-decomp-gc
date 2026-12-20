// REL unit .text 0x17D038..0x17D2AC (was auto/tu_17d038): fn_1_17D038, 628 B.
// The task card's 0x17D134 is the file offset of this function, not its VA.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
//
// Behaviour, from the retail asm (names are placeholders, offsets are retail):
//   o = arg0, req = arg1. idx = o->0x28, bits = o->0x2C, p = o->0x30.
//   fail  := idx >= bits->count || !(bits->words[idx>>5] & (1 << (idx&31)))
//            || p->count < 1
//   fail: if o->0x1C is NULL or its count (+8) is 0 return 0; otherwise
//         return (fn_801362B8(req, o) == 2) ? 2 : 0.
//   ok:   dst = p->items[idx];
//         Table *t = req->0x34;
//         src = pick(t->0x10->items[ t->0x44[lbl_80239590->count] ]);
//         if (src + 0xC != 0): copy the 16 floats src+0xC.. to dst+0x8..
//         else fn_800A66FC(dst + 8).
//         dst+0x50..0x58 = lbl_1_bss_49DB8[0..2]; dst+0x48/0x4C = lbl_1_bss_49D50[0..1].
//         return fn_80136080(req, o->0x20->items[o->0x28], &lbl_1_bss_49DB8).
//   pick(z): z->0x18 >= 0 ? z->items[z->0x18]
//            : z->count != 0 ? z->items[z->count - 1] : z->single.
//
// The retail function recomputes pick() for the copy after testing it for the
// sentinel; the value is the same (no store in between), so it is computed once.

typedef float f32;
typedef unsigned int u32;
typedef int s32;

struct PtrList {        // count at 0x8, items at 0x10
    char pad00[0x8];
    s32 count;
    char pad0C[0x4];
    void** items;
};

struct BitSet {         // words at 0x10, count at 0x14
    char pad00[0x10];
    u32* words;
    s32 count;
};

struct Owner {          // arg0
    char pad00[0x1C];
    PtrList* unk1C;
    PtrList* unk20;
    char pad24[0x4];
    s32 unk28;          // index into the bitset and the lists
    BitSet* unk2C;
    PtrList* unk30;
};

struct Table {          // arg1 -> 0x34
    char pad00[0x10];
    PtrList* objs;      // objs->items at 0x10
    char pad14[0x30];
    s32* idxs;          // at 0x44
};

struct Req {            // arg1
    char pad00[0x34];
    Table* unk34;
};

struct SrcNode {
    char pad00[0x8];
    s32 count;
    char pad0C[0x4];
    void** items;       // 0x10
    void* single;       // 0x14
    s32 index;          // 0x18
};

struct Xfm {            // source: 16 floats at 0xC
    char pad00[0xC];
    f32 m[16];
};

struct Dst {            // destination: 16 floats at 0x8, two words, three floats
    char pad00[0x8];
    f32 m[16];
    s32 a;
    s32 b;
    f32 v[3];
};

extern "C" {
void fn_800A66FC(void* p);
s32 fn_80136080(void* req, void* item, void* vec);
s32 fn_801362B8(void* req, void* owner);
extern PtrList* lbl_80239590;
extern f32 lbl_1_bss_49DB8[4];
extern s32 lbl_1_bss_49D50[2];
}

extern "C" {
s32 fn_1_17D038(void* arg0, void* arg1);
}

s32 fn_1_17D038(void* arg0, void* arg1) {
    Owner* o = (Owner*)arg0;
    Req* req = (Req*)arg1;
    s32 idx = o->unk28;
    BitSet* bits = o->unk2C;

    if (!(idx < bits->count && (bits->words[(u32)idx >> 5] & (1u << (idx & 31))) &&
          o->unk30->count >= 1)) {
        PtrList* list = o->unk1C;
        s32 n = (list != 0) ? list->count : 0;
        s32 ret = 0;
        if (n != 0) {
            if (fn_801362B8(arg1, arg0) == 2) {
                return 2;
            }
        }
        return ret;
    }

    Dst* dst = (Dst*)o->unk30->items[idx];
    Table* t = req->unk34;
    s32 g = lbl_80239590->count;
    SrcNode* z = (SrcNode*)t->objs->items[t->idxs[g]];
    Xfm* src;
    if (z->index >= 0) {
        src = (Xfm*)z->items[z->index];
    } else if (z->count != 0) {
        src = (Xfm*)z->items[z->count - 1];
    } else {
        src = (Xfm*)z->single;
    }

    if ((u32)src + 0xC != 0) {
        /* retail re-runs the same lookup for the copy source (no store between) */
        t = req->unk34;
        g = lbl_80239590->count;
        z = (SrcNode*)t->objs->items[t->idxs[g]];
        if (z->index >= 0) {
            src = (Xfm*)z->items[z->index];
        } else if (z->count != 0) {
            src = (Xfm*)z->items[z->count - 1];
        } else {
            src = (Xfm*)z->single;
        }
        dst->m[0] = src->m[0];
        dst->m[1] = src->m[1];
        dst->m[2] = src->m[2];
        dst->m[3] = src->m[3];
        dst->m[4] = src->m[4];
        dst->m[5] = src->m[5];
        dst->m[6] = src->m[6];
        dst->m[7] = src->m[7];
        dst->m[8] = src->m[8];
        dst->m[9] = src->m[9];
        dst->m[10] = src->m[10];
        dst->m[11] = src->m[11];
        dst->m[12] = src->m[12];
        dst->m[13] = src->m[13];
        dst->m[14] = src->m[14];
        dst->m[15] = src->m[15];
    } else {
        fn_800A66FC((char*)dst + 8);
    }
    dst->v[0] = lbl_1_bss_49DB8[0];
    dst->v[1] = lbl_1_bss_49DB8[1];
    dst->v[2] = lbl_1_bss_49DB8[2];
    dst->a = lbl_1_bss_49D50[0];
    dst->b = lbl_1_bss_49D50[1];

    return fn_80136080(arg1, o->unk20->items[o->unk28], lbl_1_bss_49DB8);
}
