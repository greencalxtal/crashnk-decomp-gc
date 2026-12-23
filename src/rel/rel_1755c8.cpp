// REL unit .text 0x1755C8..0x176478.
//
// Server side of the replication layer: dropping entities and clients.
// Names are local placeholders: only offsets, call targets and the field layout
// are verified from retail.

typedef unsigned char u8;
typedef unsigned short u16;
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

struct Entity {
    u8 pad00[0x0A];
    u16 id;  // 0x0A
};

struct Replica;
struct Message;

struct Client {
    Allocator* allocator;  // 0x00
    u8 pad04[0x24];
    u8 synced;             // 0x28
    u8 pad29[0x17];
    BitStream* slots[16];  // 0x40
    u8 pad80[2];
    u16 sequence;          // 0x82
    u8 pad84[0x2C];
    List* replicas;        // 0xB0
};

struct Factory {
    virtual void v08();
    virtual void v0C();
    virtual void releaseClient(Client* c);    // 0x10
    virtual void v14();
    virtual void releaseReplica(void* r);     // 0x18
    virtual void releaseMessage(Message* m);  // 0x1C
};

struct Global {
    u8 pad00[0x18];
    BitStream* out;  // 0x18
};

extern "C" {
extern Global* lbl_1_bss_49064;

Iter fn_1_169A60(List* list);
Iter fn_1_169A54(List* list);
Iter fn_1_169C58(List* list);
Iter fn_1_169C4C(List* list);
Iter fn_1_16AFA4(List* list);
Iter fn_1_16AF98(List* list);
void fn_1_16B4CC(BitStream* s);
void fn_1_17020C(Client* c, int flag);
void fn_1_170B24(Client* c, BitStream* out, u8 force, int arg);
void* fn_1_1716EC(Client* c, u16 id);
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
    Client* next() {
        if (test(cur == fn_1_169A54(list))) return 0;
        ++cur;
        if (test(cur == fn_1_169A54(list))) return 0;
        return (Client*)*cur;
    }
};

struct Server {
    u8 pad00[8];
    Factory* factory;    // 0x08
    Clients* clients;    // 0x0C
    u8 pad10[0x20];
    List* entities;      // 0x30
    u16* removed;        // 0x34
    u32 removedCount;    // 0x38
    u8 pad3C[4];
    Message** messages;  // 0x40
    u32 messageCount;    // 0x44
};

static inline void removeReplica(List* list, void* r) {
    for (Node* it = fn_1_16AFA4(list).node; it != fn_1_16AF98(list).node;) {
        if (it->data == r) {
            if (it != fn_1_16AF98(list).node) {
                list->erase(it);
            }
        } else {
            it = it->next;
        }
    }
}

extern "C" void fn_1_176294(Server* self);
extern "C" void fn_1_176308(Server* self, Client* c);

extern "C" void fn_1_1755C8(Server* self, Entity* e) {
    List* list = self->entities;
    for (Node* it = fn_1_169C58(list).node; it != fn_1_169C4C(list).node;) {
        if (it->data == e) {
            if (it != fn_1_169C4C(list).node) {
                list->erase(it);
            }
        } else {
            it = it->next;
        }
    }
    self->removed[self->removedCount++] = e->id;
}

// Tells one client about the removed entities and drops its replicas of them.
extern "C" void fn_1_1756DC(Server* self, Client* c) {
    if (self->removedCount == 0) {
        return;
    }
    BitStream* s = c->slots[c->sequence % 16];
    s->write(5, 8);
    s->write(self->removedCount, 8);
    for (u32 i = 0; i < self->removedCount; i++) {
        void* r = fn_1_1716EC(c, self->removed[i]);
        if (r != 0) {
            removeReplica(c->replicas, r);
            self->factory->releaseReplica(r);
        }
        s->write(self->removed[i], 16);
    }
    s->align();
}

// Disconnects a client.
extern "C" void fn_1_175C7C(Server* self, Client* c, int reason) {
    BitStream* out = lbl_1_bss_49064->out;
    for (int i = 0; i < 3; i++) {
        fn_1_16B4CC(out);
        out->write(3, 8);
        out->write(reason, 8);
        out->align();
        fn_1_170B24(c, out, 0, 0);
    }
    if (c->synced) {
        self->factory->releaseClient(c);
    }
    fn_1_176308(self, c);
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
    c->allocator->release(c);
}

// Disconnects every client and forgets the entities and messages.
extern "C" void fn_1_1760E8(Server* self) {
    for (Client* c = self->clients->first(); c != 0; c = self->clients->next()) {
        fn_1_176308(self, c);
    }
    List* list = self->entities;
    for (Node* it = fn_1_169C58(list).node; it != fn_1_169C4C(list).node;) {
        if (it != fn_1_169C4C(list).node) {
            list->erase(it);
        }
    }
    fn_1_176294(self);
}

// Retail calls these two instead of inlining them.
#pragma auto_inline off
extern "C" void fn_1_176294(Server* self) {
    for (u32 i = 0; i < self->messageCount; i++) {
        self->factory->releaseMessage(self->messages[i]);
    }
    self->messageCount = 0;
}

// Drops all the replicas of one client.
extern "C" void fn_1_176308(Server* self, Client* c) {
    List* list = c->replicas;
    for (Iter it = fn_1_16AFA4(list); it != fn_1_16AF98(list);) {
        Iter next = it;
        ++next;
        removeReplica(c->replicas, *it);
        self->factory->releaseReplica(*it);
        it = next;
    }
}
#pragma auto_inline reset
