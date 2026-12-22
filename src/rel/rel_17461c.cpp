// REL unit .text 0x17461C..0x1749C4.
//
// Server side of the replication layer, matching. fn_1_17461C drops the clients
// not heard from for 60 s; fn_1_174754 walks the entity list for one client and
// sends the entities whose priority passes the threshold, creating the client's
// replica on first use.
// Names are local placeholders: only offsets, call targets and the field layout
// are verified from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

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

// Doubly linked list with a pool of free nodes behind `tail`.
struct List {
    u8 pad00[8];
    Node* head;  // 0x08
    Node* free;  // 0x0C
    Node* tail;  // 0x10
    s32 count;   // 0x14

    Node* take() {
        Node* n = free;
        free = n->next;
        free->prev = n->prev;
        free->prev->next = free;
        return n;
    }

    void pushFront(void* data) {
        Node* n = take();
        n->data = data;
        n->next = head;
        n->prev = head->prev;
        head->prev->next = n;
        head->prev = n;
        head = n;
        count++;
    }
};

struct BitStream {
    u8 pad00[8];
    u32 cap;    // 0x08, in bits
    u32 start;  // 0x0C, in bits
    u32 pos;    // 0x10, in bits

    u32 length() const { return pos - start; }
    u32 room() const { return cap - 0x200; }
};

struct Random {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual u32 below(u32 n);  // 0x14
};

struct Global {
    u8 pad00[4];
    void* f04;          // 0x04
    u8 pad08[0x10];
    BitStream* out;     // 0x18
    Random random;      // 0x1C
    u8 pad20[0x9C8];
    u32 now;            // 0x9E8
    u32 frame;          // 0x9EC

    BitStream* getOut() const { return out; }
    u32 getNow() const { return now; }
    u32 getFrame() const { return frame; }
};

// Networked object
struct Entity {
    u32 f00;
    u8 pad04[4];
    u8 type;       // 0x08
    u8 pad09;
    u16 id;        // 0x0A
    u8 touched;    // 0x0C
    u8 pad0D[3];
    float pos[3];  // 0x10
    u8 pad1C[8];
    u8 always;     // 0x24
};

// Per-client copy of an entity
struct Replica {
    u32 f00;
    virtual void v08();
    virtual void v0C();
    virtual void bind(Entity* e);     // 0x10
    virtual void advance(u32 delta);  // 0x14
    u8 pad08[0x10];
    u32 stamp;  // 0x18
};

struct ReplicaFactory {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual Replica* create(u8 type, u16 id);  // 0x14
};

struct Client {
    u8 pad00[0x0C];
    u32 id;               // 0x0C
    u8 pad10[4];
    u32 lastHeard;        // 0x14
    u8 pad18[0x98];
    List* replicas;       // 0xB0
};

extern "C" {
extern Global* lbl_1_bss_49064;

Iter fn_1_169A60(List* list);
Iter fn_1_169A54(List* list);
Iter fn_1_169C58(List* list);
Iter fn_1_169C4C(List* list);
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
    ReplicaFactory* factory;  // 0x08
    Clients* clients;         // 0x0C
    u8 pad10[8];
    u32 localId;              // 0x18
    u32 rate;                 // 0x1C
    u32 lastTime;             // 0x20
    u32 lastFrame;            // 0x24
    float threshold;          // 0x28
    u8 local;                 // 0x2C
    u8 pad2D[3];
    List* entities;           // 0x30
};

extern "C" {
void fn_1_175C7C(Server* self, Client* c, int reason);
void fn_1_16D458(void* p, Entity* e, int create);
float fn_1_17176C(Client* c, float* pos);
Replica* fn_1_1716EC(Client* c, u16 id);
float fn_1_169D44(Entity* e, Replica* r, u32 now, float dist);
void fn_1_1749C4(Server* self, Entity* e, BitStream* s, u32 now);
}

extern "C" void fn_1_17461C(Server* self) {
    u32 now = lbl_1_bss_49064->now;
    for (Client* c = self->clients->first(); c != 0; c = self->clients->next()) {
        if (now - c->lastHeard > 60000) {
            fn_1_175C7C(self, c, 1);
            self->clients->first();
        }
    }
}

extern "C" void fn_1_174754(Server* self, Client* c) {
    Global* g = lbl_1_bss_49064;
    BitStream* s = g->getOut();
    u32 now = g->getNow();
    u32 frame = g->getFrame();
    for (Iter it = fn_1_169C58(self->entities); test(it != fn_1_169C4C(self->entities)); ++it) {
        Entity* e = (Entity*)*it;
        if (s->length() > s->room()) break;
        if (self->local && c->id == self->localId) {
            fn_1_16D458(g->f04, e, 1);
        } else if (e->always) {
            if (e->touched || g->random.below(2000) < 1000 / self->rate) {
                fn_1_1749C4(self, e, s, now);
            }
        } else {
            float dist = fn_1_17176C(c, e->pos);
            Replica* r = fn_1_1716EC(c, e->id);
            if (r != 0) {
                r->advance(frame - self->lastFrame);
            }
            if (fn_1_169D44(e, r, now, dist) >= self->threshold) {
                if (r == 0) {
                    r = self->factory->create(e->type, e->id);
                    if (r == 0) continue;
                    c->replicas->pushFront(r);
                }
                r->bind(e);
                r->stamp = now;
                fn_1_1749C4(self, e, s, now);
            }
        }
    }
}
