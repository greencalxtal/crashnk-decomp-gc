// main_rel unit .text 0x2C544-0x2CB00
// Slot manager: allocate a slot, find a slot, query a slot's object.

#include "rel/slot_mgr.h"

extern "C" {
extern void* lbl_1_bss_8904[];
extern void* lbl_1_bss_48F78[];
extern void* lbl_1_bss_27C0[];
extern void* lbl_1_bss_22108[];
extern void* lbl_1_bss_730[];
extern void* lbl_1_bss_950[];
extern char lbl_1_data_1D70[];
extern char lbl_1_data_1E1B0[];
extern char lbl_1_data_12588[];
extern char lbl_1_data_36EC[];
extern const float lbl_1_rodata_14158;

void* fn_1_30DEC(void* mem, Allocator* a, void* arg);
u32 fn_1_27308(void* self, s32 idx);
void fn_1_9F060(void* a, int b, int c, void* d, void* e);
void fn_1_27264(void* self, s32 a, s32 b, int c);
Allocator* fn_1_136A10(void* a, s32 b);
void* fn_1_67D9C(void* mem, Allocator* a, int type, int c, int d, float* pos, float* quat,
                 void* e, void* f, int g);
void fn_1_169840(void* self, void* data);
void fn_1_2CB00(float* out, const float* in);
void fn_1_1698D0(void* manager, void* object);
void* fn_1_330C4(void* mem, Allocator* a, u32 b, Object* c, s32 d, s32 e);
}

extern "C" void* fn_1_2C544(SlotMgr* self, u8 kind, void* arg) {
    switch (kind) {
    case 5: {
        Allocator* a = self->pool;
        void* m = a->alloc(0x14);
        if (m != 0) {
            m = fn_1_30DEC(m, a, arg);
        }
        return m;
    }
    default:
        return 0;
    }
}

extern "C" s32 fn_1_2C5C4(SlotMgr* self, s32 a, s32 b) {
    for (s32 i = 0; i < 8; i++) {
        if (self->slots[i].used && self->slots[i].a == a && self->slots[i].b == b) {
            return i;
        }
    }
    return -1;
}

extern "C" u32 fn_1_2C618(SlotMgr* self, Object* object) {
    for (s32 i = 0; i < 8; i++) {
        if (self->slots[i].used && self->slots[i].object == object) {
            return fn_1_27308(lbl_1_bss_8904[0], self->slots[i].a);
        }
    }
    return 0;
}

struct Rng {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int roll(int n);   // +0x14
};

struct Vec4 {
    float v[4];
};

struct Event {
    Allocator* allocator;   // 0x00
    char* vtable;           // 0x04
    unsigned short type;    // 0x08
    float pos[3];           // 0x0C
    float unk18;            // 0x18
    u32 unk1C;
    float quat[4];          // 0x20
    u8 unk30;
};

extern "C" s32 fn_1_2C680(SlotMgr* self, s32 b, s32 a, s32 spawn, int kind) {
    void* effects = lbl_1_bss_48F78[0];
    u32 model = fn_1_27308(lbl_1_bss_8904[0], a);
    s32 index = -1;
    for (s32 i = 0; i < 8; i++) {
        if (!self->slots[i].used) {
            index = i;
            break;
        }
    }
    Object* object;
    if (spawn != 0) {
        s32 place = index;
        char* game = (char*)lbl_1_bss_27C0[0];
        if (FLD(s32, game, 0x54) == 0 && FLD(s32, game, 0x58) == 1) {
            place = 7;
        }
        Vec4 pos;
        float quat[8];
        fn_1_9F060(lbl_1_bss_22108[0], place, kind, &pos, quat);
        u32 allowed = FLD(u32, lbl_1_bss_27C0[0], 0x60);
        Rng* rng = (Rng*)((char*)lbl_1_bss_730[0] + 0x98);
        while (!(allowed & (1 << kind))) {
            if (allowed == 0) {
                kind = 0;
                break;
            }
            kind = rng->roll(6);
        }
        fn_1_27264(lbl_1_bss_8904[0], a, b, kind);
        Allocator* heap = fn_1_136A10(FLD(void*, lbl_1_bss_730[0], 0x54), 1);
        void* m = heap->alloc(0x278);
        if (m != 0) {
            m = fn_1_67D9C(m, heap, (u8)spawn, place, kind, pos.v, quat, 0, 0, 0);
        }
        object = (Object*)m;
        List* list = self->holder->list;
        Node* node = list->freeHead;
        list->freeHead = node->next;
        list->freeHead->prev = node->prev;
        list->freeHead->prev->next = list->freeHead;
        node->object = object;
        node->next = list->head;
        node->prev = list->head->prev;
        list->head->prev->next = node;
        list->head->prev = node;
        list->head = node;
        list->count++;
        fn_1_169840(effects, object);
        if (FLD(u8, lbl_1_bss_950[0], 0x369) != 0 && FLD(s32, lbl_1_bss_27C0[0], 0x54) == 7) {
            float rot[4];
            fn_1_2CB00(rot, quat);
            float x = pos.v[0];
            float y = pos.v[1];
            float z = pos.v[2];
            Allocator* events = fn_1_136A10(FLD(void*, lbl_1_bss_730[0], 0x54), 1);
            Event* e = (Event*)events->alloc(0x34);
            if (e != 0) {
                e->allocator = events;
                e->vtable = lbl_1_data_1D70;
                e->type = 0xd;
                e->vtable = lbl_1_data_1E1B0;
                e->pos[0] = x;
                e->pos[1] = y;
                e->pos[2] = z;
                e->unk18 = lbl_1_rodata_14158;
                e->vtable = lbl_1_data_12588;
                e->unk1C = 0;
                e->quat[0] = rot[0];
                e->quat[1] = rot[1];
                e->quat[2] = rot[2];
                e->quat[3] = rot[3];
                e->unk30 = 0;
                e->vtable = lbl_1_data_36EC;
            }
            fn_1_1698D0(lbl_1_bss_48F78[0], e);
        }
    } else {
        Iterator it = fn_1_2D79C(self, 4, 0xff);
        object = it.cur.node->object;
    }
    self->slots[index].used = 1;
    self->slots[index].a = a;
    self->slots[index].b = b;
    self->slots[index].current = 0;
    self->slots[index].object = spawn != 0 ? object : 0;
    Allocator* alloc = self->allocator;
    void* fx = alloc->alloc(0x20);
    if (fx != 0) {
        fx = fn_1_330C4(fx, alloc, model, object, b, index);
    }
    self->slots[index].fx = fx;
    self->slots[index].time = 0;
    fn_1_2D890(self, object, index, 0);
    return index;
}
