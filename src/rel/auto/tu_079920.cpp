// main_rel unit .text 0x79920-0x7A16C
// Periodic update: moves the two cars chosen last time back to the first list,
// picks a car by weighted random over its place relative to the leader, then
// the next weighted one below it, and takes both out of the three lists.
#include "dolphin/types.h"

struct Car {
    u8 pad0[0x158];
    u32 unk158;     // 0x158
    u8 pad15C[0x7C];
    f32 unk1D8;     // 0x1D8
    u8 pad1DC[0x18];
    f32 unk1F4;     // 0x1F4
    u8 pad1F8[0xD];
    u8 unk205;      // 0x205
};

struct Node {
    Node* next;   // 0x00
    Node* prev;   // 0x04
    Car* object;  // 0x08
};

struct List;

extern "C" void fn_1_77848(void* out, void* list);  // end iterator, hidden return
extern "C" void fn_1_77854(void* out, void* list);  // begin iterator, hidden return
static inline Node* listEnd(List* l) { Node* it; fn_1_77848(&it, l); return it; }
static inline Node* listBegin(List* l) { Node* it; fn_1_77854(&it, l); return it; }

struct List {
    u8 pad0[8];
    Node* head;  // 0x08
    Node* free;  // 0x0C, spare nodes
    u8 pad10[4];
    s32 count;   // 0x14

    void pushFront(Car* car) {
        Node* node = free;
        free = node->next;
        free->prev = node->prev;
        free->prev->next = free;
        node->object = car;
        node->next = head;
        node->prev = head->prev;
        head->prev->next = node;
        head->prev = node;
        head = node;
        count++;
    }

    void remove(Car* car) {
        Node* it = listBegin(this);
        while (it != listEnd(this)) {
            if (it->object == car) {
                if (it != listEnd(this)) {
                    Node* node = it;
                    it = it->next;
                    if (node == head) {
                        head = it;
                    }
                    node->next->prev = node->prev;
                    node->prev->next = node->next;
                    node->next = free;
                    node->prev = free->prev;
                    free->prev->next = node;
                    free->prev = node;
                    free = node;
                    count--;
                }
            } else {
                it = it->next;
            }
        }
    }
};

struct Random {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual f32 next(f32 range);  // 0x20
};

struct Difficulty {
    u8 pad0[0x14];
    u32 nextTime;    // 0x14
    u8 pad18[4];
    u32 step;        // 0x1C
    Random* random;  // 0x20
    Car* first;      // 0x24
    Car* second;     // 0x28
    f32 weights[17]; // 0x2C, by place difference to the leader + 8
    u8 pad70[8];
    f32 lastLap;     // 0x78
};

struct Game {
    u8 pad0[0x4C];
    s32 laps;  // 0x4C
};

extern "C" {
extern Game* lbl_1_bss_27C0;

Car* fn_1_7A1FC(Difficulty* self);
s32 fn_1_7A1B0(Difficulty* self);
f32 fn_1_7A16C(Difficulty* self);
void* fn_1_57480(Car* car);
f32 fn_1_57534(Car* car);
s32 fn_1_57474(Car* car);
void fn_1_6554C(Car* car);
void fn_1_64784(Car* car);

void fn_1_79920(Difficulty* self, List* list, List* list2, List* list3) {
    Car* leader = fn_1_7A1FC(self);
    if (leader != 0) {
        s32 laps = lbl_1_bss_27C0->laps;
        if (laps <= (s32)fn_1_57480(leader) && self->lastLap <= fn_1_57534(leader)) {
            self->nextTime += 4000000;
            return;
        }
    }
    self->nextTime += self->step;
    if (self->first != 0) {
        list->pushFront(self->first);
        self->first = 0;
    }
    if (self->second != 0) {
        list->pushFront(self->second);
        self->second = 0;
    }

    s32 leaderPlace = fn_1_7A1B0(self);
    f32 total = 0.0f;
    Car* cars[17];
    for (s32 n = 16; n >= 0; n--) {
        cars[n] = 0;
    }
    for (Node* it = listBegin(list); it != listEnd(list); it = it->next) {
        if (it->object->unk158 == 0) {
            s32 slot = fn_1_57474(it->object) - leaderPlace + 8;
            cars[slot] = it->object;
            total += self->weights[slot];
        }
    }

    f32 scale = fn_1_7A16C(self);
    f32 pick = self->random->next(total);
    for (s32 i = 16; i >= 0; i--) {
        if (cars[i] == 0) {
            continue;
        }
        pick -= self->weights[i];
        if (pick < 0.0000005f) {
            self->first = cars[i];
            self->first->unk1D8 = 0.0f;
            if (self->first->unk205 == 0) {
                fn_1_6554C(self->first);
            }
            self->first->unk1F4 = scale;
            fn_1_64784(self->first);
            Car* car = self->first;
            list->remove(car);
            list2->remove(car);
            list3->remove(car);
            for (s32 j = i - 1; j >= 0; j--) {
                if (cars[j] != 0) {
                    self->second = cars[j];
                    if (self->second->unk1D8 < 0.0f) {
                        self->second->unk1D8 = -1.0f;
                        if (self->second->unk205 == 0) {
                            fn_1_6554C(self->second);
                        }
                    } else {
                        self->second->unk1D8 = 1.0f;
                        if (self->second->unk205 == 0) {
                            fn_1_6554C(self->second);
                        }
                    }
                    self->second->unk1F4 = 20.0f;
                    Car* other = self->second;
                    list->remove(other);
                    list2->remove(other);
                    list3->remove(other);
                    return;
                }
            }
            return;
        }
    }
}
}
