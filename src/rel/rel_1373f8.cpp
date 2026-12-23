// REL unit .text 0x1373F8..0x137FB0: free-list heap (allocate with alignment,
// allocate at an address, reallocate, free, ownership probe, free bytes).
#include "rel/block_heap.h"

extern "C" void* memcpy(void* dst, const void* src, u32 n);

static inline s32 LowestBit(s32 value) {
    if (value == 0) {
        return 1;
    }
    for (s32 i = 0; i < 32; i++) {
        if ((1 << i) == ((1 << i) & value)) {
            return i;
        }
    }
    return -1;
}

static inline s32 Max(s32 a, s32 b) {
    return a > b ? a : b;
}

static inline Block* Header(void* ptr) {
    return (Block*)(((u32)ptr & ~3) - 4);
}

extern "C" void* fn_1_1373F8(Heap* self, s32 size, s32 align) {
    if (self->IsClosed()) {
        return 0;
    }
    if (LowestBit(align) == -1) {
        return 0;
    }
    if (size <= 0) {
        return 0;
    }
    self->Lock();
    u32 mask = ~(align - 1);
    s32 end = self->End();
    for (u8* p = self->mFirst; (s32)p < end; p = (u8*)((Block*)p)->Next()) {
        Block* b = (Block*)p;
        if (b->free.isFree) {
            u32 data = mask & ((u32)b + align + 3);
            s32 newEnd = (data + (size + 3)) & ~3;
            s32 blockEnd = (s32)b->Next();
            if (newEnd <= blockEnd) {
                u32 rest = blockEnd - newEnd;
                if (rest >= 4) {
                    ((Block*)newEnd)->SetFree(rest);
                    b->SetFree(newEnd - (s32)b);
                }
                if (data - (u32)b >= 8) {
                    Block* pad = b;
                    b = (Block*)(data - 4);
                    pad->SetFree((u8*)b - (u8*)pad);
                    b->SetFree(newEnd - (s32)b);
                }
                Block old = *b;
                b->used.isFree = 0;
                b->used.align = align;
                b->used.size = old.free.size;
                self->mUsed += b->used.size;
                self->mPeakUsed = Max(self->mPeakUsed, self->mUsed);
                u8* result = (u8*)b + 4;
                self->mCount++;
                self->mPeakCount = Max(self->mPeakCount, self->mCount);
                self->Unlock();
                return result;
            }
        }
    }
    self->Unlock();
    return 0;
}

extern "C" void* fn_1_1376A4(Heap* self, u8* addr, s32 size) {
    if (self->IsClosed()) {
        return 0;
    }
    if (size <= 0) {
        return 0;
    }
    if (addr < self->mMem || addr + size > self->mMem + self->mSize) {
        return 0;
    }
    if ((u32)addr & 4) {
        return 0;
    }
    self->Lock();
    s32 addrEnd = (s32)addr + size;
    s32 end = self->End();
    for (u8* p = self->mFirst; (s32)p < end; p = (u8*)((Block*)p)->Next()) {
        Block* b = (Block*)p;
        if ((s32)(p + 4) > (s32)addr) {
            break;
        }
        s32 blockEnd = (s32)b->Next();
        if (blockEnd >= (s32)addr) {
            if (blockEnd >= addrEnd && b->free.isFree) {
                u32 lead = (u32)addr - (u32)b;
                if (lead <= 4 || lead >= 8) {
                    s32 newEnd = (addrEnd + 3) & ~3;
                    u32 rest = blockEnd - newEnd;
                    if (rest >= 4) {
                        ((Block*)newEnd)->SetFree(rest);
                        b->SetFree(newEnd - (s32)b);
                    }
                    if ((u32)addr - (u32)b >= 8) {
                        Block* pad = b;
                        b = (Block*)(addr - 4);
                        pad->SetFree((u8*)b - (u8*)pad);
                        b->SetFree(newEnd - (s32)b);
                    }
                    Block old = *b;
                    b->used.isFree = 0;
                    b->used.align = 0;
                    b->used.size = old.free.size;
                    self->mUsed += b->used.size;
                    self->mPeakUsed = Max(self->mPeakUsed, self->mUsed);
                    self->mCount++;
                    self->mPeakCount = Max(self->mPeakCount, self->mCount);
                    self->Unlock();
                    return addr;
                }
            }
            break;
        }
    }
    self->Unlock();
    return 0;
}

extern "C" void* fn_1_137948(Heap* self, void* ptr, s32 size) {
    if (self->IsClosed()) {
        return 0;
    }
    if (size <= 0) {
        return ptr;
    }
    if (ptr == 0) {
        return self->Alloc(size);
    }
    self->Lock();
    Block* b = Header(ptr);
    if (b->free.isFree) {
        self->Unlock();
        return 0;
    }
    s32 newEnd = ((u32)ptr + (size + 3)) & ~3;
    s32 blockEnd = (s32)b->Next();
    if (blockEnd >= newEnd) {
        self->mUsed -= b->used.size;
        Block* next = b->Next();
        if ((s32)next < self->End() && next->free.isFree) {
            next = next->Next();
            ((Block*)newEnd)->SetFree((s32)next - newEnd);
            b->used.size = newEnd - (s32)b;
        } else {
            u32 rest = blockEnd - newEnd;
            if (rest >= 4) {
                ((Block*)newEnd)->SetFree(rest);
                b->used.size = newEnd - (s32)b;
            }
        }
        self->mUsed += b->used.size;
        self->mPeakUsed = Max(self->mPeakUsed, self->mUsed);
        self->Unlock();
        return ptr;
    }
    Block* next = b->Next();
    if ((s32)next < self->End() && next->free.isFree) {
        s32 nextEnd = (s32)next->Next();
        if (nextEnd >= newEnd) {
            u32 rest = nextEnd - newEnd;
            self->mUsed -= b->used.size;
            if (rest >= 4) {
                ((Block*)newEnd)->SetFree(rest);
                b->used.size = newEnd - (s32)b;
            } else {
                b->used.size = nextEnd - (s32)b;
            }
            self->mUsed += b->used.size;
            self->mPeakUsed = Max(self->mPeakUsed, self->mUsed);
            self->Unlock();
            return ptr;
        }
    }
    self->Unlock();
    void* moved = self->Alloc(size);
    if (moved == 0) {
        // retail releases the old block even when the move fails
        self->Free(ptr);
        return 0;
    }
    memcpy(moved, ptr, size);
    self->Free(ptr);
    return moved;
}

extern "C" void fn_1_137D08(Heap* self, void* ptr) {
    if (ptr == 0) {
        return;
    }
    self->Lock();
    Block* b = Header(ptr);
    if (b->free.isFree) {
        self->Unlock();
        return;
    }
    self->mUsed -= b->used.size;
    Block old = *b;
    b->SetFree(old.used.size);
    Block* next = b->Next();
    while ((s32)next < self->End() && next->free.isFree) {
        next = next->Next();
        b->SetFree((u8*)next - (u8*)b);
    }
    // join adjacent free blocks below the released one
    for (Block* p = (Block*)self->mFirst; (s32)p < (s32)b; p = p->Next()) {
        Block* q = p->Next();
        if (p->free.isFree && q->free.isFree) {
            p->SetFree((u8*)q->Next() - (u8*)p);
        }
    }
    self->mCount--;
    self->Unlock();
}

extern "C" s32 fn_1_137F1C(Heap* self, void* ptr) {
    self->Lock();
    if (Header(ptr)->free.isFree) {
        // retail has no return here, so a free block unlocks twice
        self->Unlock();
    }
    self->Unlock();
    return 0;
}

extern "C" s32 fn_1_137FA0(Heap* self) {
    return self->mSize - self->mUsed;
}
