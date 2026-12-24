// REL unit .text 0x138698..0x138924: pool heap creation and its free-list
// helpers (lists at Heap +0x20 and +0x24).
#include "rel/block_heap.h"

extern "C" {
extern char lbl_1_data_18CC0[];
void fn_1_136D48(Heap* self, void* mem, u32 size, u32 flag);

// Creates a pool heap of count blocks of size bytes. Retail stores into the
// new heap without a null check, and so does this.
Heap* fn_1_138698(Heap* self, u32 size, u32 count) {
    Heap* heap = (Heap*)self->Alloc(0x30);
    if (heap != 0) {
        fn_1_136B4C(heap, self);
        *(char**)heap = lbl_1_data_18CC0;
        heap->mCount = 0;
        heap->mPeakUsed = 0;
    }
    heap->mPeakCount = (s32)size;
    heap->f2C = size + 8;
    u32 total = heap->f2C * count;
    heap->Init(self->Alloc(total), total, 1);
    return heap;
}

// Threads count blocks of stride f2C through mem: word 0 is the previous block,
// word 4 the next one; the last next is 0.
void fn_1_138760(Heap* self, u8* mem, s32 size, u32 flag) {
    s32 stride = (s32)self->f2C;
    s32 count = size / stride;
    u8* prev = mem;
    u8* cur = mem + stride;
    self->mUsed = (s32)mem;
    *(s32*)mem = 0;
    *(s32*)(mem + 4) = (s32)cur;
    for (s32 i = 1; i < count; i++) {
        *(s32*)cur = (s32)prev;
        prev = cur;
        *(s32*)(cur + 4) = (s32)(cur + stride);
        cur += stride;
    }
    *(s32*)(prev + 4) = 0;
    self->mCount = (s32)mem;
    fn_1_136D48(self, mem, (u32)size, flag);
}

void fn_1_1387F0(Heap* self) {
    if (*((u8*)self + 0x18) & 0x20)
        HEAP_VCALL(void (*)(void*, u32), self, 0x18)(self, 1);
    HEAP_VCALL(void (*)(void*, s32), self, 0x08)(self, -1);
    self->mOwner->Free((void*)(u32)self->mUsed);
    self->mOwner->Free(self);
}

// Splices the list at +0x24 onto the front of the list at +0x20 (only when flag's
// low byte is set); the +0x24 list is left empty.
void fn_1_138880(Heap* self, u32 flag) {
    BlockLink* tail = HEAP_LIST(self, 0x24);
    if (tail == 0) return;
    if ((u8)flag == 0) return;
    while (tail->next != 0) tail = tail->next;
    tail->next = HEAP_LIST(self, 0x20);
    HEAP_LIST(self, 0x20)->prev = tail;
    HEAP_LIST(self, 0x20) = HEAP_LIST(self, 0x24);
    HEAP_LIST(self, 0x24) = 0;
}

// Pops the head of the +0x20 list onto the +0x24 list and returns its payload.
void* fn_1_1388CC(Heap* self) {
    BlockLink* n = HEAP_LIST(self, 0x20);
    if (n == 0) return 0;
    HEAP_LIST(self, 0x20) = n->next;
    if (HEAP_LIST(self, 0x20) != 0) HEAP_LIST(self, 0x20)->prev = 0;
    n->next = HEAP_LIST(self, 0x24);
    HEAP_LIST(self, 0x24) = n;
    if (n->next != 0) n->next->prev = n;
    return (u8*)n + 8;
}
}
