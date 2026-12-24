// REL unit .text 0x138B4C..0x138B84: a failing stub that panics with its argument
// and returns 0.
#include "rel/block_heap.h"

extern "C" {
extern char lbl_1_data_18D48[];
void OSPanic(const char* file, int line, const char* msg, ...);

void* fn_1_138B4C(void* self, void* msg) {
    OSPanic((const char*)lbl_1_data_18D48, 0x3b, (const char*)msg);
    return 0;
}
}
