// main_rel unit .text 0x1724E0..0x172D54
//
// Constructor and destructor of the server side of the replication layer (the
// object used by rel_17461c). Names are local placeholders: only offsets, call
// targets and the field layout are verified from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Allocator {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(u32 size);  // 0x1C
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void free(void* p);  // 0x2C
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

static inline u8 test(u8 v) { return v; }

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

struct Owner {
    Allocator* a;  // 0x00
    List* list;    // 0x04
    Iter cur;      // 0x08
};

struct Addr {
    u32 ip;
    u16 port;
};

struct Payload {
    u32 f00;
    void* vtable;     // 0x04
    char name[0x80];  // 0x08
    u8 named;         // 0x88

    void setName(const char* s);
};

struct Event {
    Allocator* a;
    Payload* payload;  // 0x04
};

struct Conn {
    Allocator* a;       // 0x00
    u8 pad04[0x18];     // 0x04
    char name[0x80];    // 0x1C
};

struct Server;

struct Global {
    u8 pad00[0x0C];
    Server* server;  // 0x0C
    Event* event;    // 0x10
};

struct Server {
    Allocator* a;     // 0x00
    u8 active;        // 0x04
    void* factory;    // 0x08
    Owner* clients;   // 0x0C
    u32 f10;          // 0x10
    Event* reliable;  // 0x14
    Event* event;     // 0x18
    u32 rate;         // 0x1C
    u32 lastTime;     // 0x20
    u32 lastFrame;    // 0x24
    float threshold;  // 0x28
    u8 local;         // 0x2C
    u8 f2D;           // 0x2D
    List* entities;   // 0x30
    u16* ids;         // 0x34
    u32 f38;          // 0x38
    u32 maxEntities;  // 0x3C
    void* records;    // 0x40
    u32 f44;          // 0x44
    u32 maxRecords;   // 0x48
    Conn* conn;       // 0x4C
};

extern "C" {
extern Global* lbl_1_bss_49064;
extern Addr lbl_1_bss_490A8;
extern const float lbl_1_rodata_16A00;
extern char lbl_1_data_1E204[];
extern char lbl_1_data_1E228[];

void* memcpy(void* dst, const void* src, unsigned long n);
void fn_80006E00(void* p);
Iter fn_1_169A60(List* list);
Iter fn_1_169A54(List* list);
Iter fn_1_169C58(List* list);
Iter fn_1_169C4C(List* list);
Event* fn_1_16A794(Allocator* a, Payload* payload, const void* desc, Allocator* descAlloc);
void fn_1_16AD88(void* p);
void fn_1_175C7C(Server* self, void* client, int reason);
void fn_1_1760E8(Server* self);
Payload* fn_1_176E10(void* mem, Allocator* a, const Addr* addr);
Conn* fn_1_1782E0(void* mem, Allocator* a, u8 remote);
void fn_1_178390(Conn* conn, int flags);
}

inline void Payload::setName(const char* s) {
    if (s != 0) {
        memcpy(name, s, sizeof(name));
        named = 1;
    } else {
        named = 0;
    }
}

static inline u8 differs(const Addr* a, const Addr* b) {
    u8 r = 0;
    if (a->ip != b->ip || a->port != b->port) {
        r = 1;
    }
    return r;
}

static inline List* newList(Allocator* a, u32 size) {
    List* l = (List*)a->alloc(sizeof(List));
    if (l != 0) {
        l->a = a;
        l->size = size;
        l->count = 0;
        l->nodes = (Node*)l->a->alloc((l->size + 2) * sizeof(Node));
        l->tail = l->nodes;
        l->tail->next = l->tail;
        l->tail->prev = l->tail;
        l->head = l->tail;
        for (u32 i = 1; i < l->size + 2; i++) {
            l->nodes[i].next = &l->nodes[i + 1];
            l->nodes[i].prev = &l->nodes[i - 1];
        }
        l->nodes[1].prev = &l->nodes[l->size + 1];
        l->nodes[l->size + 1].next = &l->nodes[1];
        l->free = &l->nodes[1];
    }
    return l;
}

static inline Owner* newOwner(Allocator* a, u32 size) {
    Owner* o = (Owner*)a->alloc(sizeof(Owner));
    if (o != 0) {
        o->a = a;
        o->cur.node = 0;
        o->list = newList(a, size);
    }
    return o;
}

static inline void* firstClient(Owner* o) {
    o->cur = fn_1_169A60(o->list);
    if (test(o->cur == fn_1_169A54(o->list))) return 0;
    return *o->cur;
}

extern "C" Server* fn_1_1724E0(Server* self, Allocator* a, u32 maxEntities, u32 maxRecords, u32 f10,
                               void* factory, const void* desc, Allocator* descAlloc, u32 maxClients,
                               const Addr* addr, u8 local) {
    self->a = a;
    self->active = 1;
    self->factory = factory;
    self->f10 = f10;
    self->rate = 20;
    self->lastTime = 0;
    self->lastFrame = 0;
    self->threshold = lbl_1_rodata_16A00;
    self->local = local;
    self->f2D = 0;
    self->f38 = 0;
    self->maxEntities = maxEntities;
    self->f44 = 0;
    self->maxRecords = maxRecords;
    Global* g = lbl_1_bss_49064;
    g->server = self;

    u8 remote = 1;
    if (addr->ip == lbl_1_bss_490A8.ip && addr->port == lbl_1_bss_490A8.port) {
        remote = 0;
    }

    void* mem = a->alloc(0x9C);
    if (mem != 0) {
        mem = fn_1_1782E0(mem, a, remote);
    }
    self->conn = (Conn*)mem;
    self->clients = newOwner(a, maxClients);

    if (differs(addr, &lbl_1_bss_490A8)) {
        Payload* p = (Payload*)a->alloc(0x8C);
        if (p != 0) {
            p->f00 = 0;
            p->vtable = 0;
            p->vtable = lbl_1_data_1E228;
            p->vtable = lbl_1_data_1E204;
        }
        self->reliable = fn_1_16A794(a, p, desc, descAlloc);
        g->event = self->reliable;
        self->reliable->payload->setName(self->conn->name);
    } else {
        self->reliable = 0;
    }

    Payload* p = (Payload*)a->alloc(0x98);
    if (p != 0) {
        p = fn_1_176E10(p, a, &lbl_1_bss_490A8);
    }
    self->event = fn_1_16A794(a, p, desc, descAlloc);
    self->event->payload->setName(self->conn->name);

    self->entities = newList(a, maxEntities);
    self->ids = (u16*)a->alloc(maxEntities * sizeof(u16));
    self->records = a->alloc(maxRecords * 0xC);
    return self;
}

extern "C" Server* fn_1_1729AC(Server* self, short flags) {
    if (self != 0) {
        fn_1_1760E8(self);
        for (void* c = firstClient(self->clients); c != 0; c = firstClient(self->clients)) {
            fn_1_175C7C(self, c, 3);
        }
        Global* g = lbl_1_bss_49064;
        self->a->free(self->records);
        self->a->free(self->ids);

        // Retail frees the list (and below the owner) even when the pointer is null.
        List* entities = self->entities;
        if (entities != 0) {
            Node* n = fn_1_169C58(entities).node;
            while (n != fn_1_169C4C(entities).node) {
                if (n != fn_1_169C4C(entities).node) {
                    Node* next = n->next;
                    if (n == entities->head) {
                        entities->head = next;
                    }
                    entities->release(n);
                    n = next;
                }
            }
            entities->a->free(entities->nodes);
        }
        entities->a->free(entities);

        fn_1_16AD88(self->event);
        if (self->reliable != 0) {
            fn_1_16AD88(self->reliable);
            if (g->event == self->reliable) {
                g->event = 0;
            }
        }

        Owner* clients = self->clients;
        if (clients != 0) {
            List* list = clients->list;
            if (list != 0) {
                Iter it = fn_1_169A60(list);
                while (it != fn_1_169A54(list)) {
                    if (it != fn_1_169A54(list)) {
                        Node* n = it.node;
                        it.node = n->next;
                        if (n == list->head) {
                            list->head = it.node;
                        }
                        list->release(n);
                    }
                }
                list->a->free(list->nodes);
            }
            list->a->free(list);
        }
        clients->a->free(clients);

        Conn* conn = self->conn;
        fn_1_178390(conn, -1);
        conn->a->free(conn);
        if (g->server == self) {
            g->server = 0;
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
