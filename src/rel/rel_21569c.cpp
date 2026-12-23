// REL unit .text 0x21569C..0x215AD0: GameCube sound manager, stream thread and
// ARAM heap.
//   fn_1_21569C: init; the ARAM heap covers the range set by fn_1_215688.
//   fn_1_2156E8: opens the streams and the command queue, starts the thread.
//   fn_1_21584C: drains the queue, stops and joins the thread, frees the rest.
//   fn_1_2159F4: ARQ callback, transfer done.
//   fn_1_215A04 / fn_1_215A34: bump allocation in ARAM / reset of the heap.
//   fn_1_215A44: blocking upload from main memory to ARAM.
//
// Names are local placeholders except the SDK ones: only offsets, slots and
// call targets are verified from retail.

#include "ig/ig_object.h"

struct Stream {
    igU8 _00[0x17C];
};

class StreamList : public igContainer {
public:
    Stream* items;          // 0x10
};

struct AramHeap {
    igU32 cur;
    igU32 end;
};

struct ArqRequest {         // ARQRequest
    igU32 words[8];
};

typedef int (*ThreadFunc)();

class Thread : public igObject {
public:
    virtual void v50();
    virtual igResult join(Thread* thread);              // 0x54
    virtual igResult sleep(igS32 sec, igS32 nsec);      // 0x58
    virtual void exit(igS32 code);                      // 0x5C
    virtual void v60();
    virtual void v64();
    virtual igResult yield();                           // 0x68
    virtual igResult start();                           // 0x6C
    virtual void v70();
    virtual bool running();                             // 0x74
    virtual igResult setFunction(ThreadFunc function);  // 0x78
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual igResult setStackSize(igS32 size);          // 0x90
};

class ThreadManager : public igObject {
public:
    virtual Thread* current();                          // 0x50
};

struct ThreadManagerRef {
    ThreadManager* _p;
};

class Manager : public igObject {
public:
    igU8 _08[0x14];
    igContainer* channels;  // 0x1C
    void* pool;             // 0x20
    igU8 _24[0x8];
    AramHeap heap;          // 0x2C
    Thread* thread;         // 0x34
    StreamList* streams;    // 0x38
    igU8 queue[4];          // 0x3C
};

extern "C" {
extern ThreadManagerRef lbl_80233C80;
extern igU32 lbl_1_data_308A8;          // ARAM base
extern igU32 lbl_1_data_308AC;          // ARAM size
extern volatile igU8 lbl_1_bss_5D568;   // stop request
extern volatile igU8 lbl_1_bss_5D569;   // ARAM transfer done

void DCFlushRange(void* p, igU32 size);
void ARQPostRequest(ArqRequest* request, igU32 owner, igU32 type, igU32 priority, igU32 src,
                    igU32 dst, igU32 length, void (*callback)(igU32));
void* fn_8005A8B4(void* object);
Thread* fn_80070574(void* pool);

void fn_1_213B7C(Manager* self);
int fn_1_215128();
void fn_1_215AD0();
void fn_1_215B1C();
bool fn_1_215E58(Stream* stream, void* pool, AramHeap* heap);
void fn_1_215F38(Stream* stream, void* pool, AramHeap* heap);
void fn_1_216B60(void* queue);
void fn_1_216B84(void* queue);
void fn_1_216B88(void* queue);
bool fn_1_216BCC(void* queue);

static inline bool succeeded(igResult result) {
    return result.value == lbl_802339D8.value;
}

void fn_1_21569C(Manager* self) {
    fn_1_213B7C(self);
    igU32 base = lbl_1_data_308A8;
    self->heap.cur = base;
    self->heap.end = base + lbl_1_data_308AC;
}

bool fn_1_2156E8(Manager* self) {
    if (self->channels->_08 == 0)
        return true;
    lbl_1_bss_5D568 = 0;
    fn_1_215AD0();
    igS32 n = self->streams->_08;
    Stream* stream;
    for (igS32 i = 0; i < n; i++) {
        stream = &self->streams->items[i];
        if (!fn_1_215E58(stream, fn_8005A8B4(self), &self->heap))
            return false;
    }
    fn_1_216B60(self->queue);
    fn_1_216B88(self->queue);
    void* pool = self->pool;
    if (self->thread)
        self->thread->release();
    self->thread = fn_80070574(pool);
    self->thread->setFunction(fn_1_215128);
    self->thread->setStackSize(0x1000);
    return succeeded(self->thread->start());
}

void fn_1_21584C(Manager* self) {
    if (self->channels->_08 == 0)
        return;
    while (!fn_1_216BCC(self->queue))
        lbl_80233C80._p->current()->yield();
    lbl_1_bss_5D568 = 1;
    while (self->thread->running())
        lbl_80233C80._p->current()->yield();
    Thread* thread = self->thread;
    Thread* current = lbl_80233C80._p->current();
    current->join(thread);
    if (self->thread)
        self->thread->release();
    self->thread = 0;
    igS32 n = self->streams->_08;
    Stream* stream;
    for (igS32 i = 0; i < n; i++) {
        stream = &self->streams->items[i];
        fn_1_215F38(stream, fn_8005A8B4(self), &self->heap);
    }
    fn_1_215B1C();
    fn_1_216B84(self->queue);
}

void fn_1_2159F4(igU32) {
    lbl_1_bss_5D569 = 1;
}

igU32 fn_1_215A04(AramHeap* heap, igU32 size) {
    igU32 p = heap->cur;
    igU32 next = p + ((size + 31) & ~31);
    if (next > heap->end)
        return 0;
    heap->cur = next;
    return p;
}

void fn_1_215A34(AramHeap* heap) {
    heap->cur = 0x1C100;
}

void fn_1_215A44(AramHeap*, igU32 dst, void* src, igU32 size) {
    ArqRequest request;
    DCFlushRange(src, size);
    lbl_1_bss_5D569 = 0;
    ARQPostRequest(&request, 0, 0, 1, (igU32)src, dst, size, fn_1_2159F4);
    while (!lbl_1_bss_5D569) {}
}

}
