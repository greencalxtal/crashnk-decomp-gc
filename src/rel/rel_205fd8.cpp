// REL unit .text 0x205FD8..0x2061F8.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Registers the effect nodes of arg0's +0x38 intrusive list for one frame.
// lbl_1_bss_5BE20 counts invocations and lbl_1_bss_5BE24 counts nodes. With
// the +0x8C flag set the node transform block at +0xC is rebuilt by
// fn_800AD8E4 from the camera-selected source entry (arg1->0x34->0x44 index
// list indexed by lbl_80239590->0x8, pick sequence over the +0x10->0x10
// table). Without the flag, when arg0->0x7C is non-null the node +0x3C
// transform is the node +0xC position offset by that float3. Every node then
// pushes its +0x3C transform pointer into arg0->0x34's 16-byte record array at
// +0x50 (slot +0xC) and bumps the +0x4C count. Always returns 1.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
void fn_800AD8E4(void* dst, void* a, void* b);
extern s32 lbl_1_bss_5BE20;
extern s32 lbl_1_bss_5BE24;
}

// Generic indexed sequence with current index, count and fallback.
struct Seq {
    u8 pad00[0x8];
    s32 count;      // 0x08
    u8 pad0C[0x4];
    void** items;   // 0x10
    s32 fallback;   // 0x14
    s32 index;      // 0x18
};

struct Effect {
    u8 pad00[0xC];
    float f0C[3];  // 0x0C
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
    Source* src;  // 0x34
};

struct IndexHead {
    u8 pad00[0x8];
    s32 index;  // 0x08
};

extern "C" IndexHead* lbl_80239590;

struct Node {
    Node* next;    // 0x00
    u8 pad04[0x8];
    float x0C;     // 0x0C
    float y10;     // 0x10
    float z14;     // 0x14
    u8 pad18[0x24];
    void* rec3C;   // 0x3C
};

struct NodeRec {
    u8 pad00[0xC];
    float x0C;  // 0x0C
    float y10;  // 0x10
    float z14;  // 0x14
};

struct Reg {
    u8 pad00[0x4C];
    s32 count4C;  // 0x4C
    u8* arr50;    // 0x50
};

struct Head {
    Node* next;  // 0x00
};

struct Obj {
    u8 pad00[0x34];
    Reg* reg34;    // 0x34
    Head head38;   // 0x38
    u8 pad3C[0x40];
    float* off7C;  // 0x7C
    u8 pad80[0xC];
    u8 flag8C;     // 0x8C
};

static inline void* pick(Seq* s) {
    if (s->index >= 0) {
        return s->items[s->index];
    }
    if (s->count != 0) {
        return s->items[s->count - 1];
    }
    return (void*)s->fallback;
}

static inline void registerNode(Obj* self, Node* node) {
    Reg* reg = self->reg34;
    *(void**)(reg->arr50 + reg->count4C * 16 + 0xC) = node->rec3C;
    reg->count4C = reg->count4C + 1;
}

extern "C" s32 fn_1_205FD8(Obj* self, SourceOwner* owner) {
    lbl_1_bss_5BE20 = lbl_1_bss_5BE20 + 1;
    Node* end = (Node*)&self->head38;
    if (self->flag8C != 0) {
        for (Node* node = self->head38.next; node != end; node = node->next) {
            lbl_1_bss_5BE24 = lbl_1_bss_5BE24 + 1;
            Source* src = owner->src;
            s32 which = lbl_80239590->index;
            void* data = pick((Seq*)src->root->items[src->indices[which]]);
            Effect* e = (Effect*)pick((Seq*)src->root->items[src->indices[which]]);
            fn_800AD8E4((u8*)node->rec3C + 0xC, (u8*)node + 0xC, e->f0C);
            registerNode(self, node);
        }
    } else if (self->off7C != 0) {
        float* off = self->off7C;
        for (Node* node = self->head38.next; node != end; node = node->next) {
            lbl_1_bss_5BE24 = lbl_1_bss_5BE24 + 1;
            NodeRec* rec = (NodeRec*)node->rec3C;
            rec->x0C = node->x0C + off[0];
            rec->y10 = node->y10 + off[1];
            rec->z14 = node->z14 + off[2];
            registerNode(self, node);
        }
    } else {
        for (Node* node = self->head38.next; node != end; node = node->next) {
            lbl_1_bss_5BE24 = lbl_1_bss_5BE24 + 1;
            registerNode(self, node);
        }
    }
    return 1;
}
