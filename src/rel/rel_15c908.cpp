// REL unit .text 0x15C908..0x15C980: builds the node chain through
// fn_1_15CAC0 when the inner object's +0x14 byte and its +0x68 object's
// +8 byte are both set (returning 0x19), else through fn_1_15C980
// (returning 0x1D); either way the result is installed at self->8->0x10.
#include "rel/twins.h"

extern "C" void* fn_1_15CAC0(void* allocator, void* sink);
extern "C" void* fn_1_15C980(void* allocator, void* sink);

struct Rel15C908Leaf {
    u8 pad0[8];
    u8 f8;              // 0x08
};

struct Rel15C908Inner {
    u8 pad0[0x14];
    u8 f14;             // 0x14
    u8 pad15[0x68 - 0x15];
    Rel15C908Leaf* f68; // 0x68
};

struct Rel15C908Sink {
    u8 pad0[8];
    Rel15C908Inner* f8; // 0x08
    u8 padC[4];
    void* f10;          // 0x10
};

struct Rel15C908Self {
    void* allocator;    // 0x00
    u8 pad4[4];
    Rel15C908Sink* f8;  // 0x08
};

extern "C" int fn_1_15C908(Rel15C908Self* self) {
    Rel15C908Sink* mid = self->f8;
    Rel15C908Inner* inner = mid->f8;
    if (inner->f14 != 0) {
        if (inner->f68->f8 != 0) {
            self->f8->f10 = fn_1_15CAC0(self->allocator, self->f8);
            return 0x19;
        }
    }
    self->f8->f10 = fn_1_15C980(self->allocator, self->f8);
    return 0x1D;
}
