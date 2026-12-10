//@ reference: fn_1_E91FC
// loads the pointer at +0x20, then its word at +8.
#include "rel/twins.h"
struct TwinInner8 {
    u8 pad0[8];
    void* word;             // 0x08
};
struct TwinOuter20b {
    u8 pad0[0x20];
    TwinInner8* inner;      // 0x20
};
extern "C" void* ${name}(TwinOuter20b* self) {
    return self->inner->word;
}
