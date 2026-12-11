// REL unit .text 0x10267C..0x10274C (tu_10267c).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): opcode queue dispatch.
// Drains the ring buffer at self+0x2A8 (base +4, capacity +8, index +0xC,
// end +0x10) and calls one handler per opcode; unknown opcodes are ignored.

typedef unsigned int u32;

struct Self_10267c {
    char pad0[0x294];
    void** vtable294;
    char pad1[0x10];
    struct Queue* queue;
};

struct Queue {
    char pad0[4];
    u32* ops;
    u32 capacity;
    u32 index;
    u32 end;
};

extern "C" void fn_1_10476C(void*);
extern "C" void fn_1_104860(void*);
extern "C" void fn_1_1039C8(void*);
extern "C" void fn_1_103AC4(void*);

extern "C" void fn_1_10267C(Self_10267c* self) {
    void* obj = self->vtable294;
    void** vtable = *(void***)obj;
    ((void (*)(void*))vtable[0x58 / 4])(obj);
    Queue* q = self->queue;
    while (q->index != q->end) {
        u32 op = q->ops[q->index];
        q->index = (q->index + 1) % q->capacity;
        switch (op) {
        case 0:
            fn_1_10476C(self);
            break;
        case 1:
            fn_1_104860(self);
            break;
        case 2:
            fn_1_1039C8(self);
            break;
        case 3:
            fn_1_103AC4(self);
            break;
        default:
            break;
        }
    }
}
