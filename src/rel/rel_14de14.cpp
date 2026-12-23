// main_rel unit .text 0x14DE14-0x14DE80: calls the chain builder fn_1_14DE80 with
// self->0 (allocator) and self->8 (arg), stores its result at arg+0x10, then returns
// 0x19 when arg->f8 has a set byte at +0x14 and its +0x68 object has a set byte at +8,
// else 0x1D. Same shape as fn_1_14DD50 with the other return codes.
#include "rel/twins.h"

extern "C" void* fn_1_14DE80(void* allocator, void* arg);

struct Rel14DE14Self {
    void* allocator;   // 0x00
    u8 pad04[4];
    void* arg;         // 0x08
};

struct Rel14DE14Arg {
    u8 pad00[8];
    void* f8;          // 0x08
    u8 pad0C[4];
    void* f10;         // 0x10
};

extern "C" int fn_1_14DE14(void* self) {
    Rel14DE14Self* s = (Rel14DE14Self*)self;
    void* result = fn_1_14DE80(s->allocator, s->arg);
    ((Rel14DE14Arg*)s->arg)->f10 = result;
    u8* inner = (u8*)((Rel14DE14Arg*)s->arg)->f8;
    if (inner[0x14] != 0) {
        u8* obj = *(u8**)(inner + 0x68);
        if (obj[8] != 0) {
            return 0x19;
        }
    }
    return 0x1D;
}
