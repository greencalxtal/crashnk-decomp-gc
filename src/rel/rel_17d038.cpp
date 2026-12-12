// REL unit .text 0x17D038..0x17D2AC.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Effect-slot emission for the object selected by the active camera. The
// object (arg0) carries a flag bitset at +0x2C and a pool of per-slot records
// at +0x30; when the +0x28 slot is set and the pool is non-empty the record is
// filled from the effect entry picked out of arg1->0x34 (its +0x44 index table
// is indexed by lbl_80239590->0x8, the pointer list at +0x10->0x10), 16
// floats are copied from the entry (+0xC..+0x48) or cleared with fn_800A66FC,
// the current camera position in lbl_1_bss_49DB8 and the 8-byte key in
// lbl_1_bss_49D50 are stored, and fn_80136080 is called with the +0x20 list
// element. Otherwise, when +0x1C has a non-zero count, fn_801362B8 decides
// between 0 and 2.
// The "pick" helper is retail's inline sequence for a +0x18 current index, a
// +0x8 count and a +0x14 fallback value; the +0xC address test is the
// original source's member-pointer check.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

// Generic indexed sequence with current index, count and fallback.
struct Seq {
    u8 pad00[0x8];
    s32 count;      // 0x08
    u8 pad0C[0x4];
    void** items;   // 0x10
    s32 fallback;   // 0x14
    s32 index;      // 0x18
};

struct Guard {
    u8 pad00[0x10];
    u8* bits;       // 0x10
    s32 count;      // 0x14
};

struct Pool {
    u8 pad00[0x8];
    s32 count;      // 0x08
    u8 pad0C[0x4];
    void** items;   // 0x10
};

// The per-slot record written by this function.
struct Slot {
    u8 pad00[0x8];
    float f08[16];  // 0x08..0x44
    u32 key0;       // 0x48
    u32 key4;       // 0x4C
    float f50;      // 0x50
    float f54;      // 0x54
    float f58;      // 0x58
};

// Source entry: its +0xC..+0x48 are the 16 floats copied into the slot.
struct Effect {
    u8 pad00[0xC];
    float f0C[16];  // 0x0C..0x48
};

struct EffectRoot {
    u8 pad00[0x10];
    void** items;   // 0x10
};

struct Source {
    u8 pad00[0x10];
    EffectRoot* root;  // 0x10
    u8 pad14[0x30];
    s32* indices;      // 0x44
};

struct SourceOwner {
    u8 pad00[0x34];
    Source* src;    // 0x34
};

struct IndexHead {
    u8 pad00[0x8];
    s32 index;      // 0x08
};

struct Obj {
    u8 pad00[0x1C];
    Seq* seq1C;     // 0x1C
    Pool* list20;   // 0x20
    u8 pad24[0x4];
    s32 index28;    // 0x28
    Guard* guard2C; // 0x2C
    Pool* pool30;   // 0x30
};

extern "C" {
void fn_800A66FC(void* dst);
s32 fn_80136080(void* a, void* b, void* c);
s32 fn_801362B8(void* a, void* b);
extern IndexHead* lbl_80239590;
extern u32 lbl_1_bss_49D50[2];
extern float lbl_1_bss_49DB8[4];

static inline void* pick(Seq* s) {
    if (s->index >= 0) {
        return s->items[s->index];
    }
    if (s->count != 0) {
        return s->items[s->count - 1];
    }
    return (void*)s->fallback;
}

s32 fn_1_17D038(Obj* self, SourceOwner* owner) {
    s32 i = self->index28;
    if (i >= self->guard2C->count ||
        !(*(u32*)(self->guard2C->bits + ((i >> 3) & 0x1FFFFFFC)) & (1u << (i & 0x1F))) ||
        self->pool30->count < 1) {
        Seq* seq = self->seq1C;
        s32 n = seq != 0 ? seq->count : 0;
        if (n == 0) {
            return 0;
        }
        if (fn_801362B8(owner, self) != 2) {
            return 0;
        }
        return 2;
    }
    Source* src = owner->src;
    Slot* slot = (Slot*)self->pool30->items[i];
    s32 which = lbl_80239590->index;
    void* data = pick((Seq*)src->root->items[src->indices[which]]);
    if ((u32)data + 0xC != 0) {
        Effect* e = (Effect*)pick((Seq*)src->root->items[src->indices[which]]);
        slot->f08[0] = e->f0C[0];
        slot->f08[1] = e->f0C[1];
        slot->f08[2] = e->f0C[2];
        slot->f08[3] = e->f0C[3];
        slot->f08[4] = e->f0C[4];
        slot->f08[5] = e->f0C[5];
        slot->f08[6] = e->f0C[6];
        slot->f08[7] = e->f0C[7];
        slot->f08[8] = e->f0C[8];
        slot->f08[9] = e->f0C[9];
        slot->f08[10] = e->f0C[10];
        slot->f08[11] = e->f0C[11];
        slot->f08[12] = e->f0C[12];
        slot->f08[13] = e->f0C[13];
        slot->f08[14] = e->f0C[14];
        slot->f08[15] = e->f0C[15];
    } else {
        fn_800A66FC(&slot->f08[0]);
    }
    slot->key0 = lbl_1_bss_49D50[0];
    slot->key4 = lbl_1_bss_49D50[1];
    slot->f50 = lbl_1_bss_49DB8[0];
    slot->f54 = lbl_1_bss_49DB8[1];
    slot->f58 = lbl_1_bss_49DB8[2];
    return fn_80136080(owner, self->list20->items[self->index28], lbl_1_bss_49DB8);
}
}
