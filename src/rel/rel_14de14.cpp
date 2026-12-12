// REL unit .text 0x14DE14..0x14DE80: builds the node chain through
// fn_1_14DE80 (the equiv_14de80 chain builder), installs it at
// self->8->0x10 and returns 0x19 when the inner object's +0x14 byte and
// its +0x68 object's +8 byte are both set, else 0x1D.
#include "rel/twins.h"

extern "C" void* fn_1_14DE80(void* allocator, void* arg);

struct Rel14DE14Leaf {
    u8 pad0[8];
    u8 f8;              // 0x08
};

struct Rel14DE14Inner {
    u8 pad0[0x14];
    u8 f14;             // 0x14
    u8 pad15[0x68 - 0x15];
    Rel14DE14Leaf* f68; // 0x68
};

struct Rel14DE14Sink {
    u8 pad0[8];
    Rel14DE14Inner* f8; // 0x08
    u8 padC[4];
    void* f10;          // 0x10
};

struct Rel14DE14Self {
    void* allocator;    // 0x00
    u8 pad4[4];
    Rel14DE14Sink* f8;  // 0x08
};

extern "C" int fn_1_14DE14(Rel14DE14Self* self) {
    void* node = fn_1_14DE80(self->allocator, self->f8);
    self->f8->f10 = node;
    Rel14DE14Inner* inner = self->f8->f8;
    if (inner->f14 != 0) {
        if (inner->f68->f8 != 0) {
            return 0x19;
        }
    }
    return 0x1D;
}
