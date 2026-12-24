// main_rel unit .text 0x2AA68-0x2AFFC
// Constructor of the slot manager, and two singleton teardown helpers.

#include "rel/slot_mgr.h"

extern "C" {
extern void* lbl_1_bss_B1F0;
extern void* lbl_1_bss_1B510;
extern void* lbl_1_bss_1E0A4;
extern void* lbl_1_bss_22108;
extern void* lbl_1_bss_9A2C;
extern void* lbl_1_bss_36990;
extern void* lbl_1_bss_36DB4;
extern void* lbl_1_bss_23338;
extern void* lbl_1_bss_37DF4;
extern void* lbl_1_bss_1E6F0[];
extern void* lbl_1_bss_84C0[];

Allocator* fn_1_138698(Allocator* a, int b, int c);
void* fn_1_37E24(void* mem, Allocator* a);
void* fn_1_75864(void* mem, Allocator* a);
void* fn_1_7B338(void* mem, Allocator* a);
void* fn_1_9EB70(void* mem, Allocator* a);
void* fn_1_30260(void* mem, Allocator* a);
void* fn_1_D5344(void* mem, Allocator* a);
void* fn_1_D7D4C(void* mem, Allocator* a);
void* fn_1_A12B4(void* mem, Allocator* a);
void fn_1_7DA04(void* self);
void fn_1_2D414(SlotMgr* self);
void fn_1_C1EA4(void);
void* fn_1_258D8(void*);
void fn_1_26140(void* p);
void fn_1_A1538(void* p);
}

struct Pool {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual void init(int arg);   // +0x5C
};

static inline List* MakeList(Allocator* a) {
    List* q = (List*)a->alloc(0x1c);
    if (q != 0) {
        q->allocator = a;
        q->capacity = 0x80;
        q->count = 0;
        q->nodes = (Node*)q->allocator->alloc((q->capacity + 2) * sizeof(Node));
        q->sentinel = q->nodes;
        q->sentinel->next = q->sentinel;
        q->sentinel->prev = q->sentinel;
        q->head = q->sentinel;
        for (u32 i = 1; i < q->capacity + 2; i++) {
            q->nodes[i].next = &q->nodes[i] + 1;
            q->nodes[i].prev = &q->nodes[i] - 1;
        }
        q->nodes[1].prev = &q->nodes[q->capacity + 1];
        q->nodes[q->capacity].next = &q->nodes[1];
        q->freeHead = &q->nodes[1];
    }
    return q;
}

#define SINGLETON(var, size, ctor)          \
    if (var == 0) {                         \
        void* m = a->alloc(size);           \
        if (m != 0) {                       \
            m = ctor(m, a);                 \
        }                                   \
        var = m;                            \
    }

extern "C" SlotMgr* fn_1_2AA68(SlotMgr* self, Allocator* a) {
    self->allocator = a;
    self->unk12C = 0;
    ListHolder* holder = (ListHolder*)a->alloc(8);
    if (holder != 0) {
        holder->allocator = a;
        holder->list = MakeList(a);
    }
    self->holder = holder;
    for (int i = 0; i < 8; i++) {
        self->slots[i].used = 0;
    }
    self->pool = fn_1_138698(a, 0x14, 8);
    ((Pool*)self->pool)->init(0);
    SINGLETON(lbl_1_bss_B1F0, 0x10, fn_1_37E24)
    self->unkC = lbl_1_bss_B1F0;
    SINGLETON(lbl_1_bss_1B510, 0x20, fn_1_75864)
    self->unk4 = lbl_1_bss_1B510;
    SINGLETON(lbl_1_bss_1E0A4, 0x58, fn_1_7B338)
    self->unk8 = lbl_1_bss_1E0A4;
    SINGLETON(lbl_1_bss_22108, 0x34, fn_1_9EB70)
    self->unk10 = lbl_1_bss_22108;
    SINGLETON(lbl_1_bss_9A2C, 0x44, fn_1_30260)
    self->unk14 = lbl_1_bss_9A2C;
    FLD(u8, lbl_1_bss_1E6F0[0], 0x40) = 0;
    fn_1_7DA04(lbl_1_bss_1E6F0[0]);
    SINGLETON(lbl_1_bss_36990, 0x18, fn_1_D5344)
    self->unk120 = lbl_1_bss_36990;
    SINGLETON(lbl_1_bss_36DB4, 0x24, fn_1_D7D4C)
    self->unk124 = lbl_1_bss_36DB4;
    self->unk130 = 0;
    fn_1_2D414(self);
    fn_1_C1EA4();
    fn_1_26140(fn_1_258D8(lbl_1_bss_84C0[0]));
    SINGLETON(lbl_1_bss_23338, 0x24, fn_1_A12B4)
    fn_1_A1538(lbl_1_bss_23338);
    lbl_1_bss_37DF4 = 0;
    return self;
}

struct SingletonE0A4 {
    Allocator* allocator;
    u32 unk4;
    u32 unk8;
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void destroy(int flag);   // +0x18
};

struct Singleton1B510 {
    Allocator* allocator;
    virtual void destroy(int flag);   // +0x08
};

extern "C" void fn_1_2AF04(void) {
    SingletonE0A4* obj = (SingletonE0A4*)lbl_1_bss_1E0A4;
    if (obj != 0) {
        Allocator* a = obj->allocator;
        obj->destroy(-1);
        a->free(lbl_1_bss_1E0A4);
        lbl_1_bss_1E0A4 = 0;
    }
}

extern "C" void fn_1_2AF80(void) {
    Singleton1B510* obj = (Singleton1B510*)lbl_1_bss_1B510;
    if (obj != 0) {
        Allocator* a = obj->allocator;
        obj->destroy(-1);
        a->free(lbl_1_bss_1B510);
        lbl_1_bss_1B510 = 0;
    }
}
