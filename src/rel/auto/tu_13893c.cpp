// REL unit .text 0x13893C..0x138998: moves a block from the +0x24 list to the
// front of the +0x20 list (the reverse of fn_1_1388CC).
#include "rel/block_heap.h"

extern "C" {
void fn_1_13893C(Heap* self, void* payload) {
    BlockLink* n = (BlockLink*)((u8*)payload - 8);
    if (n->prev != 0) n->prev->next = n->next;
    else HEAP_LIST(self, 0x24) = n->next;
    if (n->next != 0) n->next->prev = n->prev;
    n->next = HEAP_LIST(self, 0x20);
    HEAP_LIST(self, 0x20) = n;
    if (n->next != 0) n->next->prev = n;
}
}
