// REL unit .text 0x1691E0..0x169420: opens a session, creating the server
// (unless type 3), the client (unless type 0) and the optional manager.

#include "rel/vv_inlines.h"

struct Addr;
extern "C" void fn_1_1789D0(Addr* addr);

struct Addr {
    u32 ip;    // 0x00
    u16 port;  // 0x04

    Addr() { fn_1_1789D0(this); }
};

struct Params {
    int type;          // 0x00
    u32 ip;            // 0x04
    u16 port;          // 0x08
    u32 f0C;           // 0x0C
    u32 f10;           // 0x10
    u32 f14;           // 0x14
    u8 desc[0x18];     // 0x18
    Allocator* descAlloc;  // 0x30
    u32 f34;           // 0x34
    u32 f38;           // 0x38
    u32 maxClients;    // 0x3C
    u8 local;          // 0x40
    void* factory;     // 0x44
    u32 f48;           // 0x48
    u8 hasManager;     // 0x4C
    void* initial;     // 0x50
    u32 slotCount;     // 0x54
};

struct System {
    Allocator* a;   // 0x00
    void* server;   // 0x04
    void* client;   // 0x08
    void* manager;  // 0x0C
    u32 time;       // 0x10
    u32 f14;        // 0x14
};

struct Global {
    void* f00;
    char pad04[0x9E4];
    u32 time;  // 0x9E8
    u32 f9EC;  // 0x9EC
};

extern "C" {
void* fn_1_1724E0(void* self, Allocator* a, u32 maxEntities, u32 maxRecords, u32 f10, void* factory,
                  const void* desc, Allocator* descAlloc, u32 maxClients, const Addr* addr,
                  u8 local);
void* fn_1_16A300(void* self, Allocator* a, u32 f34, u32 f38, u32 f14, u32 f48, const void* desc,
                  Allocator* descAlloc, const Addr* addr);
void* fn_1_16ED98(void* self, Allocator* a, u32 slotCount, void* initial);
}

static inline void* newServer(Allocator* a, u32 maxEntities, u32 maxRecords, u32 f10,
                              void* factory, const void* desc, Allocator* descAlloc,
                              u32 maxClients, const Addr* addr, u8 local) {
    void* mem = a->alloc(0x50);
    if (mem != 0)
        mem = fn_1_1724E0(mem, a, maxEntities, maxRecords, f10, factory, desc, descAlloc,
                          maxClients, addr, local);
    return mem;
}

static inline void* newClient(Allocator* a, u32 f34, u32 f38, u32 f14, u32 f48, const void* desc,
                              Allocator* descAlloc, const Addr* addr) {
    void* mem = a->alloc(0x40);
    if (mem != 0)
        mem = fn_1_16A300(mem, a, f34, f38, f14, f48, desc, descAlloc, addr);
    return mem;
}

static inline void* newManager(Allocator* a, u32 slotCount, void* initial) {
    void* mem = a->alloc(0x18);
    if (mem != 0)
        mem = fn_1_16ED98(mem, a, slotCount, initial);
    return mem;
}

extern "C" {
extern Global* lbl_1_bss_49064;
extern Addr lbl_1_bss_490A0;
extern Addr lbl_1_bss_490A8;

void fn_1_169420(System* self);
void fn_1_178A14(u16 port);
void fn_1_176764(void* obj, u32 a, u32 b);

int fn_1_1691E0(System* self, Params* p, u32 time, u32 f9EC) {
    fn_1_169420(self);
    fn_1_178A14(p->port);
    Global* g = lbl_1_bss_49064;
    g->time = time;
    g->f9EC = f9EC;
    fn_1_176764(g, p->f0C, p->f10);

    if (p->type != 3) {
        Addr addr;
        if (p->type == 1) {
            addr = lbl_1_bss_490A8;
        } else {
            addr = *(const Addr*)&p->ip;
        }
        self->server = newServer(self->a, p->f34, p->f38, p->f14, p->factory, p->desc,
                                 p->descAlloc, p->maxClients, &addr, p->local);
    }

    if (p->type != 0) {
        Addr addr;
        if (p->type == 3) {
            addr = *(const Addr*)&p->ip;
        } else {
            addr = lbl_1_bss_490A0;
        }
        self->client = newClient(self->a, p->f34, p->f38, p->f14, p->f48, p->desc, p->descAlloc,
                                 &addr);
    }

    if (p->hasManager != 0) {
        self->manager = newManager(self->a, p->slotCount, p->initial);
    }

    self->time = time;
    self->f14 = 0;
    return 1;
}
}
