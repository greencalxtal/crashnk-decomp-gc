#ifndef REL_VV_INLINES_H
#define REL_VV_INLINES_H

// Types and inlines shared by the VV units in 0x1690B4..0x16A744. Names are
// local placeholders: only offsets and vtable slots come from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

struct Allocator {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(u32 size);  // 0x1C
};

struct Node {
    Node* next;  // 0x00
    Node* prev;  // 0x04
    void* data;  // 0x08
};

struct Iter {
    Node* node;

    Iter() {}
    Iter(Node* n) : node(n) {}
    ~Iter() {}
    void* operator*() const { return node->data; }
    u8 operator==(const Iter& o) const { return node == o.node; }
    u8 operator!=(const Iter& o) const { return node != o.node; }
};

// Doubly linked list over a pool: nodes[0] is the sentinel, the rest the free ring.
struct List {
    Allocator* a;  // 0x00
    Node* nodes;   // 0x04
    Node* head;    // 0x08
    Node* free;    // 0x0C
    Node* tail;    // 0x10
    u32 count;     // 0x14
    u32 size;      // 0x18

    void release(Node* n) {
        n->next->prev = n->prev;
        n->prev->next = n->next;
        n->next = free;
        n->prev = free->prev;
        free->prev->next = n;
        free->prev = n;
        free = n;
        count--;
    }
};

static inline Node* popFree(List* l) {
    Node* n = l->free;
    l->free = n->next;
    l->free->prev = n->prev;
    l->free->prev->next = l->free;
    return n;
}

static inline void pushFront(List* l, void* data) {
    Node* n = popFree(l);
    n->data = data;
    n->next = l->head;
    n->prev = l->head->prev;
    l->head->prev->next = n;
    l->head->prev = n;
    l->head = n;
    l->count++;
}

struct BitStream {
    u8 pad00[4];
    u8* data;  // 0x04
    u32 cap;   // 0x08, in bits
    u32 pos;   // 0x0C, in bits
    u32 end;   // 0x10, in bits

    // Appends the bits [src->pos, src->end) unless they do not fit.
    void append(const BitStream* src) {
        u32 start = src->pos;
        u32 n = src->end - start;
        if (end + n > cap)
            return;
        const u8* in = src->data + (start >> 3);
        u32 from = start & 7;
        u32 to = end;
        u32 left = n;
        u32 bytes = n >> 3;
        if ((to & 7) == 0 && from == 0 && bytes != 0) {
            u32 i = from >> 3;
            u32 j = to >> 3;
            left = n & 7;
            for (u32 k = 0; k < bytes; k++) {
                data[j++] = in[i++];
            }
            to = j << 3;
            from = i << 3;
        }
        while (left != 0) {
            u32 s = from & 7;
            u32 d = to & 7;
            u32 chunk = 8 - s;
            if (left < chunk)
                chunk = left;
            if (chunk >= 8 - d)
                chunk = 8 - d;
            u8 keep;
            if (chunk == 8)
                keep = 0;
            else
                keep = data[to >> 3] & ~(((1 << chunk) - 1) << d);
            data[to >> 3] = keep;
            u8 cur = data[to >> 3];
            u32 v;
            if (chunk == 8)
                v = in[from >> 3];
            else
                v = ((1 << chunk) - 1) & (in[from >> 3] >> s);
            data[to >> 3] = cur | (v << d);
            from += chunk;
            to += chunk;
            left -= chunk;
        }
        end += n;
    }
};

#endif
