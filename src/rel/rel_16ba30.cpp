// REL unit .text 0x16BA30..0x16BEF0.
//
// Client side of the replication layer: leaving the server.
// Names are local placeholders: only offsets, call targets and the field layout
// are verified from retail. Helpers are the same as in rel_1755c8.cpp.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

// Converts a value to the little-endian order of the bit stream.
static inline void toLittle(u32& v) {
#ifndef PORT
    u32 x = v;
    v = (x >> 24) + ((x >> 8) & 0xFF00) + ((x << 8) & 0xFF0000) + (x << 24);
#endif
}

static inline u32 min(u32 a, u32 b) { return a < b ? a : b; }

struct BitStream {
    u8 pad00[4];
    u8* data;   // 0x04
    u32 cap;    // 0x08, in bits
    u32 start;  // 0x0C, in bits
    u32 pos;    // 0x10, in bits

    u32 length() const { return pos - start; }

    void copyBits(u32 dstPos, const u8* src, u32 srcPos, u32 left) {
        u32 n = left;
        if ((dstPos & 7) == 0 && (srcPos & 7) == 0) {
            srcPos >>= 3;
            dstPos >>= 3;
            for (u32 i = 0; i < n >> 3; i++) {
                data[dstPos++] = src[srcPos++];
            }
            dstPos <<= 3;
            srcPos <<= 3;
            left = n & 7;
        }
        while (left != 0) {
            u32 so = srcPos & 7;
            u32 d = dstPos & 7;
            u32 srcLeft = 8 - so;
            u32 dstLeft = 8 - d;
            u32 cnt = min(min(left, srcLeft), dstLeft);
            data[dstPos >> 3] = cnt == 8 ? 0 : data[dstPos >> 3] & ~(((1 << cnt) - 1) << d);
            data[dstPos >> 3] |=
                (cnt == 8 ? src[srcPos >> 3] : ((1 << cnt) - 1) & (src[srcPos >> 3] >> so)) << d;
            srcPos += cnt;
            dstPos += cnt;
            left -= cnt;
        }
    }

    void write(u32 value, u32 n) {
        int v = value;
        if (pos + n <= cap) {
            toLittle(*(u32*)&v);
            copyBits(pos, (const u8*)&v, 0, n);
            pos += n;
        }
    }

    void skip(u32 n) {
        if (pos + n <= cap) {
            pos += n;
        }
    }

    void align() {
        if (pos & 7) {
            skip(8 - (pos & 7));
        }
    }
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
    Iter& operator++() {
        node = node->next;
        return *this;
    }
    u8 operator==(const Iter& o) const { return node == o.node; }
    u8 operator!=(const Iter& o) const { return node != o.node; }
};

// The extra u8 layer makes mwcc materialise the comparison as retail does.
static inline u8 test(u8 v) { return v; }

// Doubly linked list with a pool of free nodes at `free`.
struct List {
    u8 pad00[8];
    Node* head;  // 0x08
    Node* free;  // 0x0C
    Node* tail;  // 0x10
    s32 count;   // 0x14

    // Unlinks the node at `it`, returns it to the pool and advances `it`.
    void erase(Node*& it) {
        Node* n = it;
        it = n->next;
        if (n == head) {
            head = it;
        }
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

struct Allocator {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void release(void* p);  // 0x2C
};

struct Client {
    Allocator* alloc;
};

struct Factory {
    virtual void v08();
    virtual void v0C();
    virtual void releaseClient(Client* c);  // 0x10
};

struct Global {
    u8 pad00[0x18];
    BitStream* out;  // 0x18
};

extern "C" {
extern Global* lbl_1_bss_49064;

Iter fn_1_169A60(List* list);
Iter fn_1_169A54(List* list);
void fn_1_16B4CC(BitStream* s);
void fn_1_17020C(Client* c, int flag);
void fn_1_170B24(Client* c, BitStream* out, u8 force, int arg);
}

struct Clients {
    u32 f00;
    List* list;  // 0x04
    Iter cur;    // 0x08

    Client* first() {
        cur = fn_1_169A60(list);
        if (test(cur == fn_1_169A54(list))) return 0;
        return (Client*)*cur;
    }
};

struct Session {
    u32 f00;
    u32 connected;     // 0x04
    u32 reason;        // 0x08
    Factory* factory;  // 0x0C
    Clients* clients;  // 0x10
};

extern "C" void fn_1_16CD24(Session* self);

// Tells the server why this side is leaving (sent three times) and drops it.
extern "C" void fn_1_16BA30(Session* self, u32 reason) {
    if (self->connected == 0) {
        return;
    }
    Client* c = self->clients->first();
    if (c != 0) {
        BitStream* out = lbl_1_bss_49064->out;
        for (int i = 0; i < 3; i++) {
            fn_1_16B4CC(out);
            out->write(3, 8);
            out->write(reason, 8);
            out->align();
            fn_1_170B24(c, out, 0, 0);
        }
        fn_1_16CD24(self);
        self->factory->releaseClient(c);
        List* list = self->clients->list;
        for (Iter it = fn_1_169A60(list); it != fn_1_169A54(list);) {
            if (*it == c) {
                if (!test(it == fn_1_169A54(list))) {
                    list->erase(it.node);
                }
            } else {
                ++it;
            }
        }
        fn_1_17020C(c, -1);
        c->alloc->release(c);
        self->reason = reason;
    }
    self->connected = 1;
}
