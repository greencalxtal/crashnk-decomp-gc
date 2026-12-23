// REL unit .text 0x16A238..0x16A744: link statistics (latency, jitter, rates)
// and the constructor of the replication client.

#include "rel/vv_inlines.h"

struct Stats {
    int ping;      // 0x00
    int jitter;    // 0x04
    u32 inRate;    // 0x08, bytes per second
    u32 outRate;   // 0x0C
    int pad10;
    int lastPing;  // 0x14
    u32 lastTime;  // 0x18
    u32 inBytes;   // 0x1C
    u32 outBytes;  // 0x20
};

struct Addr {
    u32 ip;
    u16 port;
};

struct Payload {
    u32 f00;
    void* vtable;  // 0x04
};

struct Event;

struct Client;

struct Global {
    u8 pad00[4];
    Client* client;  // 0x04
    u8 pad08[8];
    Event* event;    // 0x10
};

struct Owner {
    Allocator* a;  // 0x00
    List* list;    // 0x04
    Iter cur;      // 0x08
};

struct Client {
    Allocator* a;     // 0x00
    u32 active;       // 0x04
    u8 pad08[4];
    u32 f0C;          // 0x0C
    Owner* owner;     // 0x10
    Event* event;     // 0x14
    u32 f18;          // 0x18
    u32 rate;         // 0x1C
    u32 f20;          // 0x20
    u32 f24;          // 0x24
    u8 f28;           // 0x28
    List* entities;   // 0x2C
    void* records;    // 0x30
    u32 f34;          // 0x34
    u32 maxRecords;   // 0x38
    void* conn;       // 0x3C
};

extern "C" {
extern Global* lbl_1_bss_49064;
extern Addr lbl_1_bss_490A0;
extern char lbl_1_data_1E204[];
extern char lbl_1_data_1E228[];

Event* fn_1_16A794(Allocator* a, Payload* payload, const void* desc, Allocator* descAlloc);
Payload* fn_1_176E10(void* mem, Allocator* a, const Addr* addr);
void* fn_1_1776D0(void* mem, Allocator* a, u8 remote);
}

static inline u8 differs(const Addr* a, const Addr* b) {
    u8 r = 1;
    if (a->ip == b->ip && a->port == b->port)
        r = 0;
    return r;
}

static inline u8 same(const Addr* a, const Addr* b) {
    u8 r = 0;
    if (a->ip == b->ip && a->port == b->port)
        r = 1;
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

extern "C" {
// Folds one received packet (sent at `sent`) into the statistics.
void fn_1_16A238(Stats* s, u32 bytes, int now, int sent) {
    int ping = now - sent;
    if (ping < 0)
        ping = 0;
    s->jitter = s->jitter * 3 / 4 + (ping - s->lastPing) / 4;
    s->lastPing = ping;
    s->ping = s->ping * 3 / 4 + ping / 4;
    s->inBytes += bytes;
}

void fn_1_16A2A0(Stats* s, u32 bytes) {
    s->outBytes += bytes;
}

void fn_1_16A2B0(Stats* s, u32 now) {
    if (now > s->lastTime + 2000) {
        s->outRate = s->outBytes * 1000 / (now - s->lastTime);
        s->outBytes = 0;
        s->inRate = s->inBytes * 1000 / (now - s->lastTime);
        s->inBytes = 0;
        s->lastTime = now;
    }
}

Client* fn_1_16A300(Client* self, Allocator* a, u32 maxEntities, u32 maxRecords, u32 f18, u32 f0C,
                    const void* desc, Allocator* descAlloc, const Addr* addr) {
    self->a = a;
    self->active = 1;
    self->f0C = f0C;
    self->f18 = f18;
    self->rate = 20;
    self->f20 = 0;
    self->f24 = 0;
    self->f28 = 0;
    self->f34 = 0;
    self->maxRecords = maxRecords;
    Global* g = lbl_1_bss_49064;
    g->client = self;

    u8 remote = differs(addr, &lbl_1_bss_490A0);
    void* mem = a->alloc(0xA0);
    if (mem != 0)
        mem = fn_1_1776D0(mem, a, remote);
    self->conn = mem;
    self->owner = newOwner(a, 1);

    if (same(addr, &lbl_1_bss_490A0)) {
        Payload* p = (Payload*)a->alloc(0x98);
        if (p != 0)
            p = fn_1_176E10(p, a, addr);
        self->event = fn_1_16A794(a, p, desc, descAlloc);
    } else {
        Payload* p = (Payload*)a->alloc(0x8C);
        if (p != 0) {
            p->f00 = 0;
            p->vtable = 0;
            p->vtable = lbl_1_data_1E228;
            p->vtable = lbl_1_data_1E204;
        }
        // virtual slot 0x10 of the payload
        if (!((u8 (*)(Payload*))(*(void***)&p->vtable)[4])(p))
            self->active = 0;
        self->event = fn_1_16A794(a, p, desc, descAlloc);
        g->event = self->event;
    }

    self->entities = newList(a, maxEntities);
    self->records = a->alloc(maxRecords * 0xC);
    return self;
}
}
