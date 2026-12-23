// REL unit .text 0x1690B4..0x169144: constructor of the VV system facade; the
// first one built also creates the global object at lbl_1_bss_49064.

#include "rel/vv_inlines.h"

struct System {
    Allocator* a;  // 0x00
    void* server;  // 0x04
    void* client;  // 0x08
    void* manager; // 0x0C
};

extern "C" {
extern void* lbl_1_bss_49064;
void* fn_1_1764A8(void* mem, Allocator* a);

System* fn_1_1690B4(System* self, Allocator* a) {
    self->a = a;
    self->server = 0;
    self->client = 0;
    self->manager = 0;
    if (lbl_1_bss_49064 == 0) {
        void* mem = a->alloc(0x9F0);
        if (mem != 0)
            mem = fn_1_1764A8(mem, a);
        lbl_1_bss_49064 = mem;
    }
    return self;
}
}
