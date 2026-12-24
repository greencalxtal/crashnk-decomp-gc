// REL unit .text 0x13862C..0x138638: retail returns this through cr0 only;
// the bool here is that compare.
#include "rel/block_heap.h"

extern "C" {
bool fn_1_13862C(Heap* self) {
    return self->mMem != 0;
}
}
