// REL unit .text 0x1A13F0..0x1A17D8 (GUI, front-end screens): two functions.
//
// fn_1_1A13F0 (700 B): read a count from the stream; for a positive count
// create the node (self->node, 0x14 bytes with n*16 bytes of entries), then
// per item read a kind word and its payload (the 13-way switch of the retail
// code) and hand the kind to the node's virtual slot +0xC.
// fn_1_1A16AC (300 B): append a 16-byte item unless the comparator (vtable
// slot +8) finds an equal one.
//
// EQUIVALENT, not matching: same calls, argument values, offsets, vtable slots
// and branch structure as build/GCNE7D/main_rel/asm/auto/tu_1a13f0.s. The
// retail vtable stores (lbl_1_data_24924, 24930, 24940) are all written, and
// the kind switch keeps the retail alloc calls. Register allocation and frame differ.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
extern char lbl_1_data_24924[];
extern char lbl_1_data_24930[];
extern char lbl_1_data_24940[];
void* memcpy(void*, const void*, unsigned long);
void* fn_1_1B8D58(u32 size);
void* fn_1_1B8D78(u32 size);
void* fn_1_1B8E40(u32 size);
u32 fn_1_1B0520(void* reader);
void fn_1_1BB384(void* buf);
}

// Stream reader: the cursor lives at +0xC.
struct Reader {
    u8 pad0[0xC];
    u8* cur;
};

// Node: count +0, entries +4, vtable +8, kind +0xC, used +0x10 (0x14 bytes).
struct Node {
    u32 n;
    void* data;
    void* vt;
    u32 kind;
    u32 used;
};

// Owner: the node pointer lives at +8.
struct Owner {
    u8 pad0[8];
    Node* node;
};

static void read_bytes(Reader* r, void* dst, u32 n) {
    memcpy(dst, r->cur, n);
    r->cur += n;
}

// fn_1_1A13F0 (0x1A13F0, 700 bytes).
extern "C" void fn_1_1A13F0(Reader* r, Owner* self) {
    u32 n;
    read_bytes(r, &n, 4);
    if ((s32)n > 0) {
        Node* p = (Node*)fn_1_1B8D58(0x14);
        if (p != 0) {
            p->vt = (void*)lbl_1_data_24924;
            p->n = n;
            p->kind = 1;
            switch (p->kind) {
            case 0:
                p->data = fn_1_1B8D78(n << 4);
                break;
            case 1:
                p->data = fn_1_1B8D58(n << 4);
                break;
            case 2:
                p->data = fn_1_1B8E40(n << 4);
                break;
            }
            p->vt = (void*)lbl_1_data_24930;
            p->used = 0;
            p->vt = (void*)lbl_1_data_24940;
        }
        self->node = p;
    }

    // buf holds a 12-byte payload; buf[0] is the value slot, buf[1] the 4-byte
    // slot at the same time as the retail r1+0x14 (the two overlap).
    u32 buf[3];
    u32 kind;
    for (u32 i = 0; i < n; i++) {
        read_bytes(r, &kind, 4);
        switch (kind) {
        case 0:
            read_bytes(r, buf, 12);
            fn_1_1BB384(buf);
            break;
        case 1:
        case 2:
        case 9:
            read_bytes(r, buf, 4);
            break;
        case 3:
            read_bytes(r, buf, 8);
            break;
        case 4:
        case 5:
        case 12:
            buf[0] = fn_1_1B0520(r);
            break;
        case 6:
        case 7:
        case 10:
        case 11:
            buf[0] = fn_1_1B0520(r);
            read_bytes(r, &buf[1], 4);
            break;
        default:
            break;
        }
        Node* v = self->node;
        typedef void (*Slot)(void*, void*);
        Slot slot = (Slot)(*(void**)((u8*)v->vt + 0xC));
        slot(v, &kind);
    }
}

// fn_1_1A16AC (0x1A16AC, 300 bytes). obj: cap +0, items +4, vtable +8,
// used +0x10 (items are 16 bytes). Returns 1 when src was appended.
struct Item16 {
    u32 w[4];
};

struct Table16 {
    u32 cap;
    Item16* items;
    void* vt;
    u32 pad;
    u32 used;
};

extern "C" u32 fn_1_1A16AC(Table16* obj, Item16* src) {
    if (src == 0) {
        return 0;
    }
    if (obj->cap <= obj->used) {
        return 0;
    }
    u8 fresh = 1;
    typedef u32 (*Cmp)(void*, void*, void*);
    Cmp cmp = (Cmp)(*(void**)((u8*)obj->vt + 8));
    for (u32 i = 0; i < obj->used; i++) {
        Item16* elem = (Item16*)((u8*)obj->items + i * 16);
        if ((u8)cmp(obj, src, elem)) {
            fresh = 0;
            break;
        }
    }
    if (!fresh) {
        return 0;
    }
    Item16* dst = (Item16*)((u8*)obj->items + obj->used * 16);
    *dst = *src;
    obj->used += 1;
    return 1;
}
