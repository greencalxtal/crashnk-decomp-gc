// Heap objects of the VV core: the free-list heap (0x1373F8..0x138060) and the
// linear heap derived from the same base (0x138148..).
#ifndef REL_BLOCK_HEAP_H
#define REL_BLOCK_HEAP_H

typedef unsigned char u8;
typedef unsigned long u32;
typedef long s32;

struct Heap;

extern "C" {
void fn_1_138EF0(void* mutex); // lock
void fn_1_138F28(void* mutex); // unlock
void fn_1_136B4C(void* self, void* owner);
}

// mwcc vtable: two header words, then one word per virtual (slot n at 8 + 4n).
struct Heap {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void Init(void* mem, u32 size, u32 flag); // 0x14
    virtual void v18();
    virtual void* Alloc(u32 size);                    // 0x1C
    virtual void v20(void* a, u32 r);                // 0x20
    virtual void v24();
    virtual void v28();
    virtual void Free(void* ptr);                     // 0x2C
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual bool IsClosed();                          // 0x3C
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual u32 v6C();                                // 0x6C

    Heap* mNext;          // 0x04
    Heap* mOwner;         // 0x08
    u8* mMem;             // 0x0C
    u32 mSize;            // 0x10
    u32 mMutex;           // 0x14
    u8 mLockEnabled : 1;  // 0x18
    s32 mUsed;            // 0x1C
    s32 mCount;           // 0x20 (linear heap: next free address)
    s32 mPeakUsed;        // 0x24
    s32 mPeakCount;       // 0x28
    u32 f2C;              // 0x2C
    u8* mFirst;           // 0x30
    u32 f34;              // 0x34

    s32 End() const { return (s32)mMem + mSize; }
    void Lock() {
        if (mLockEnabled) {
            fn_1_138EF0(&mMutex);
        }
    }
    void Unlock() {
        if (mLockEnabled) {
            fn_1_138F28(&mMutex);
        }
    }
};

// Block header word; sizes include it. A free block has a 31-bit size, a used
// block a 5-bit alignment and a 26-bit size.
union Block {
    struct {
        u32 isFree : 1;
        u32 size : 31;
    } free;
    struct {
        u32 isFree : 1;
        u32 align : 5;
        u32 size : 26;
    } used;

    u32 Size() const { return free.isFree ? free.size : used.size; }
    Block* Next() { return (Block*)((u8*)this + Size()); }
    void SetFree(u32 size) {
        free.isFree = 1;
        free.size = size;
    }
};

// Free-list link at the start of a block (payload = block + 8).
struct BlockLink {
    BlockLink* prev; // +0x00
    BlockLink* next; // +0x04
};

// Head of the list at +off in a Heap (0x20 and 0x24 are the two free lists).
#define HEAP_LIST(h, off) (*(BlockLink**)((u8*)(h) + (off)))

// Virtual call through the object's vtable at byte offset off (retail slot offset).
#define HEAP_VCALL(T, obj, off) ((T)(((void**)*(void**)(obj))[(off) / 4]))

#endif
