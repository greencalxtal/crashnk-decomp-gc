// REL unit .text 0x168A9C..0x168B30: walks the intrusive list rooted
// at self+0x10 (iterators through fn_1_168870/fn_1_168864), calling
// virtual slot 0x10 on each node's +8 object until the end node, and
// clears self+8/self+0xC first.
// Names are placeholders: only offsets and callees are verified from
// the retail code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern void fn_1_168870(void** out, void* list);
extern void fn_1_168864(void** out, void* list);
}

struct Rel168A9CNode {
    Rel168A9CNode* next;   // 0x00
    void* pad4;
    void* obj;             // 0x08
};

struct Rel168A9COther {
    u8 pad0[8];
    void* f8;
    void* fC;
};

typedef void (*Rel168A9CSlot10)(void*);

extern "C" void fn_1_168A9C(Rel168A9COther* self) {
    void* first;
    void* end;
    Rel168A9CNode* cur;
    self->f8 = 0;
    self->fC = 0;
    fn_1_168870(&first, (char*)self + 0x10);
    cur = (Rel168A9CNode*)first;
    for (;;) {
        fn_1_168864(&end, (char*)self + 0x10);
        if (cur == (Rel168A9CNode*)end) {
            break;
        }
        void* obj = cur->obj;
        ((Rel168A9CSlot10)(*(void***)((char*)obj + 4))[0x10 / 4])(obj);
        cur = cur->next;
    }
}
