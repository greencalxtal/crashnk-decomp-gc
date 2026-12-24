// main_rel unit .text 0x2CBAC-0x2D284
// Slot manager: cycle a slot to the next object, release by object, and swap a
// slot's object between its player-driven and computer-driven class.

#include "rel/slot_mgr.h"

extern "C" {
extern void* lbl_1_bss_84C0[];
extern void* lbl_1_bss_8904[];
extern void* lbl_1_bss_48F78[];
extern void* lbl_1_bss_2C320[];
extern void* lbl_1_bss_1E0A4[];
extern const float lbl_1_rodata_14140;
extern const float lbl_1_rodata_1415C;
extern const float lbl_1_rodata_14160;

void fn_1_27220(void* mgr, s32 a, s32 b, u8 flag);
u32 fn_1_27308(void* self, s32 idx);
void fn_1_169B58(void* unused, void* obj, void* data);
void fn_1_AE978(void* list, void* arg);
void fn_1_1698AC(void* a, void* b);
void fn_1_7C498(void* self, void* obj);
void fn_1_978CC(void* self, s32 id);
void* fn_1_5748C(void* self);
void* fn_1_63FAC(void* mem, Allocator* a, int type, void* c, void* d, float* pos, float* quat,
                 void* e, void* f, int g);
void* fn_1_67D9C(void* mem, Allocator* a, int type, void* c, void* d, float* pos, float* quat,
                 void* e, void* f, int g);
void fn_1_7C344(void* self, void* obj);
void fn_1_6554C(void* o);
void fn_1_57348(void* obj, void* arg);
void fn_1_57984(void* obj, s32 a, s32 b);
void fn_1_2D6E8(SlotMgr* a, void* b);
void fn_1_2CDF4(SlotMgr* self, s32 index, u8 computer, s32 type);
}

struct Destroyed {
    u32 unk0;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void destroy();   // +0x24
};

extern "C" void fn_1_2CBAC(SlotMgr* self, s32 index) {
    Slot* slot = &self->slots[index];
    if (!slot->used) {
        return;
    }
    u32 now = FLD(u32, FLD(void*, lbl_1_bss_84C0[0], 0xc), 0xc);
    if (now - slot->time < 1000) {
        return;
    }
    slot->time = now;
    u8 found = 0;
    Iterator it = fn_1_2D79C(self, 4, 0xff);
    while (!Test(it.cur == fn_1_2B4A0(it.list))) {
        if (it.cur.node->object == slot->current) {
            found = 1;
        } else if (found) {
            fn_1_2D890(self, it.cur.node->object, index, 0);
            return;
        }
        it.next();
    }
    Iterator first = fn_1_2D79C(self, 4, 0xff);
    fn_1_2D890(self, first.cur.node->object, index, 0);
}

extern "C" void fn_1_2CD50(SlotMgr* self, Object* object, s32 flag) {
    for (s32 i = 0; i < 8; i++) {
        if (self->slots[i].used && self->slots[i].object == object) {
            fn_1_2CDF4(self, i, 0, flag);
            fn_1_27220(lbl_1_bss_8904[0], self->slots[i].a, self->slots[i].b, flag);
            break;
        }
    }
}

extern "C" void fn_1_2CDF4(SlotMgr* self, s32 index, u8 computer, s32 type) {
    Slot* slot = &self->slots[index];
    if (!slot->used) {
        return;
    }
    char* old = (char*)slot->object;
    u8 isComputer = (FLD(u32, old, 0x38) & 2) == 0;
    if (isComputer == computer && (u8)type == 0xff) {
        return;
    }
    int newType = (u8)type == 0xff ? FLD(u8, old, 0x8) : type;
    void* effects = lbl_1_bss_48F78[0];
    float pos[4];
    pos[0] = FLD(float, old, 0x10);
    pos[1] = FLD(float, old, 0x14);
    pos[2] = FLD(float, old, 0x18);
    pos[3] = lbl_1_rodata_1415C;
    char* m = FLD(char*, FLD(char*, FLD(char*, FLD(char*, slot->object, 0x78), 0x2c), 0), 0x94);
    float quat[8];
    quat[0] = FLD(float, m, 0x40);
    quat[4] = FLD(float, m, 0x50);
    quat[5] = FLD(float, m, 0x54);
    quat[6] = FLD(float, m, 0x58);
    quat[7] = FLD(float, m, 0x5c);
    void* arg6 = FLD(void*, old, 0xd4);
    u32 arg158 = FLD(u32, old, 0x158);
    fn_1_169B58(effects, (void*)fn_1_27308(lbl_1_bss_8904[0], slot->a), slot->current);
    slot->current = 0;
    fn_1_AE978(lbl_1_bss_2C320[0], slot->object);
    fn_1_1698AC(lbl_1_bss_48F78[0], slot->object);
    Remove(self->holder->list, slot->object);
    if (isComputer) {
        fn_1_7C498(lbl_1_bss_1E0A4[0], slot->object);
    }
    void* body = FLD(void*, slot->object, 0x78);
    FLD(void*, slot->object, 0x78) = 0;
    if ((u8)newType != FLD(u8, slot->object, 0x8)) {
        fn_1_978CC(body, (u8)newType);
    }
    void* extra = fn_1_5748C(slot->object);
    char* cur = (char*)slot->object;
    void* state = FLD(void*, cur, 0xb0);
    void* arg7 = FLD(void*, cur, 0xdc);
    u8 effect = FLD(u8, cur, 0x13b);
    s32 effectArg = FLD(s32, cur, 0x13c);
    u8 f138 = FLD(u8, cur, 0x138);
    u8 f139 = FLD(u8, cur, 0x139);
    u8 f13a = FLD(u8, cur, 0x13a);
    char* next;
    Allocator* a = self->allocator;
    if (computer) {
        void* mem = a->alloc(0x238);
        if (mem != 0) {
            mem = fn_1_63FAC(mem, a, newType, arg6, arg7, pos, quat, body, extra, 0);
        }
        next = (char*)mem;
        fn_1_7C344(lbl_1_bss_1E0A4[0], next);
        FLD(float, next, 0x1f4) = lbl_1_rodata_14160;
        FLD(float, next, 0x1d8) = lbl_1_rodata_14140;
        if (FLD(u8, next, 0x205) == 0) {
            fn_1_6554C(next);
        }
    } else {
        void* mem = a->alloc(0x278);
        if (mem != 0) {
            mem = fn_1_67D9C(mem, a, newType, arg6, arg7, pos, quat, body, extra, 0);
        }
        next = (char*)mem;
    }
    if (f138) {
        FLD(u8, next, 0x138) = 1;
    }
    if (f139) {
        FLD(u8, next, 0x139) = 1;
    }
    if (f13a) {
        FLD(u8, next, 0x13a) = 1;
    }
    FLD(u32, next, 0x158) = arg158;
    FLD(u8, next, 0x15c) = 0;
    ((Destroyed*)slot->object)->destroy();
    slot->current = 0;
    slot->object = (Object*)next;
    fn_1_57348(slot->object, state);
    if (effect) {
        fn_1_57984(slot->object, effect, effectArg);
    }
    fn_1_2D6E8(self, slot->object);
    fn_1_2D890(self, slot->object, index, 0);
    FLD(Object*, slot->fx, 0x10) = slot->object;
}
