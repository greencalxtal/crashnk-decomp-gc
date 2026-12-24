// main_rel unit .text 0x2D870-0x2DD28: an 8-element array of 0x20-byte slots
// (see rel_2d7d0): accessors, attaching a sound/effect to a slot
// (fn_1_2D890) and releasing the slots of one owner (fn_1_2DA04). Names are
// local placeholders.

#include "rel/vv_inlines.h"

typedef float f32;

struct Slot {      // 0x20 bytes
    u8 active;     // 0x00
    u8 pad01[3];
    s32 id;        // 0x04
    void* owner;   // 0x08
    void* cur;     // 0x0C
    char* prev;    // 0x10
    void* handle;  // 0x14
    void* unk18;   // 0x18
    u8 pad1C[4];
};

struct Pool {
    u8 pad00[0x1C];
    Slot slots[8];  // 0x1C
};

struct Obj {
    u8 pad00[4];
    void** vtable;  // 0x04
    u8 pad08[8];
    f32 pos[3];     // 0x10
    u8 pad1C[0x1C];
    u32 flags;      // 0x38
};

struct VObj {
    u32 unk0;
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
};

struct HObj {
    u32 unk0;
    virtual void v08();
    virtual void v0C();
};

extern "C" {
extern void* lbl_1_data_1D70[];
extern void* lbl_1_data_362C[];
extern void* lbl_1_data_3710[];
extern void* lbl_1_data_36EC[];
extern void* lbl_1_data_12588[];
extern void* lbl_1_data_1E1B0[];
extern const f32 lbl_1_rodata_14140;
extern const f32 lbl_1_rodata_14158;
extern const f32 lbl_1_rodata_1415C;
extern char* lbl_1_bss_8904;
extern void* lbl_1_bss_48F78;
extern char* lbl_1_bss_730;
extern u8* lbl_1_bss_950;
extern char* lbl_1_bss_27C0;
extern void* lbl_1_bss_2C320;
extern void* lbl_1_bss_1E0A4;

u32 fn_1_27308(char* self, s32 idx);
s32 fn_1_274D8(char* self, s32 idx);
void* fn_1_136A10(void* a, s32 b);
void fn_1_169B58(void* unused, void* obj, void* data);
void fn_1_169AF0(void* unused, void* obj, void* data);
void fn_1_1698D0(void* manager, void* object);
void fn_1_1698AC(void* a, void* b);
void fn_1_1698F4(void* a, void* b);
void fn_1_AE978(void* list, void* arg);
void fn_1_7C498(void* self, void* obj);
Iter fn_1_2B494(List* list);
Iter fn_1_2B4A0(List* list);
}

struct Event {
    Allocator* allocator;  // 0x00
    void* vtable;          // 0x04
    u16 type;              // 0x08
    Event(Allocator* a, u16 t) : allocator(a) { vtable = lbl_1_data_1D70; type = t; }
    void* operator new(unsigned long size, Allocator* a) { return a->alloc(size); }
};

struct SoundMid : Event {
    u32 handle;  // 0x0C
    SoundMid(Allocator* a, u32 h) : Event(a, 6) { vtable = lbl_1_data_362C; handle = h; }
};

struct SoundEvent : SoundMid {
    s32 unk10;
    s32 to;
    s32 from;
    u8 flag;
    SoundEvent(Allocator* a, u32 h, s32 p, s32 t, s32 f, u8 fl) : SoundMid(a, h) {
        vtable = lbl_1_data_3710;
        unk10 = p;
        to = t;
        from = f;
        flag = fl;
    }
};

struct PosMid : Event {
    f32 pos[3];  // 0x0C
    f32 radius;  // 0x18
    PosMid(Allocator* a, const f32* p, const f32& r) : Event(a, 13) {
        vtable = lbl_1_data_1E1B0;
        pos[0] = p[0];
        pos[1] = p[1];
        pos[2] = p[2];
        radius = r;
    }
};

struct Vec4 {
    f32 x, y, z, w;
};

struct PosEvent : PosMid {
    s32 unk1C;
    f32 color[4];  // 0x20
    u8 unk30;
    PosEvent(Allocator* a, const f32* p, const Vec4& c) : PosMid(a, p, lbl_1_rodata_14158) {
        vtable = lbl_1_data_12588;
        unk1C = 0;
        color[0] = c.x;
        color[1] = c.y;
        color[2] = c.z;
        color[3] = c.w;
        unk30 = 0;
        vtable = lbl_1_data_36EC;
    }
};

extern "C" {

void* fn_1_2D870(Pool* self, s32 i) {
    return self->slots[i].unk18;
}

void fn_1_2D880(Pool* self, s32 i, void* v) {
    self->slots[i].unk18 = v;
}

void fn_1_2D890(Pool* self, char* obj, s32 i, u8 flag) {
    if (self->slots[i].active == 0 || self->slots[i].cur == obj)
        return;
    char* mgr = lbl_1_bss_8904;
    u32 h = fn_1_27308(mgr, self->slots[i].id);
    if (self->slots[i].cur != 0)
        fn_1_169B58(lbl_1_bss_48F78, (void*)h, self->slots[i].cur);
    fn_1_169AF0(lbl_1_bss_48F78, (void*)h, obj);
    self->slots[i].cur = obj;
    s32 from;
    if (self->slots[i].prev != 0)
        from = *(u16*)(self->slots[i].prev + 0xA);
    else
        from = *(u16*)(obj + 0xA);
    s32 to = *(u16*)(obj + 0xA);
    s32 unk = (s32)self->slots[i].owner;
    u32 h2 = fn_1_27308(mgr, self->slots[i].id);
    Allocator* a = (Allocator*)fn_1_136A10(*(void**)(lbl_1_bss_730 + 0x54), 1);
    fn_1_1698D0(lbl_1_bss_48F78, new (a) SoundEvent(a, h2, unk, to, from, flag));
}

void fn_1_2DA04(Pool* self, s32 id) {
    void* mgr = lbl_1_bss_48F78;
    u32 h = fn_1_27308(lbl_1_bss_8904, id);
    for (s32 i = 0; i < 8; i++) {
        if (self->slots[i].active == 0 || self->slots[i].id != id)
            continue;
        if ((u8)fn_1_274D8(lbl_1_bss_8904, id) == 0) {
            Obj* obj = (Obj*)self->slots[i].cur;
            if (lbl_1_bss_950[0x369] != 0 && *(s32*)(lbl_1_bss_27C0 + 0x54) == 7) {
                Vec4 c;
                c.x = c.y = c.z = lbl_1_rodata_14140;
                c.w = lbl_1_rodata_1415C;
                Allocator* a = (Allocator*)fn_1_136A10(*(void**)(lbl_1_bss_730 + 0x54), 1);
                fn_1_1698D0(lbl_1_bss_48F78, new (a) PosEvent(a, obj->pos, c));
            }
            fn_1_AE978(lbl_1_bss_2C320, obj);
            fn_1_169B58(mgr, (void*)h, obj);
            fn_1_1698AC(mgr, obj);
            List* list = *(List**)(*(char**)((char*)self + 0x18) + 4);
            Node* n = fn_1_2B494(list).node;
            while (n != fn_1_2B4A0(list).node) {
                if (n->data == obj) {
                    if (n != fn_1_2B4A0(list).node) {
                        Node* old = n;
                        n = n->next;
                        if (old == list->head)
                            list->head = n;
                        list->release(old);
                    }
                } else {
                    n = n->next;
                }
            }
            if ((obj->flags & 2) == 0)
                fn_1_7C498(lbl_1_bss_1E0A4, obj);
            ((VObj*)obj)->v24();
        }
        fn_1_1698F4(mgr, self->slots[i].handle);
        ((HObj*)self->slots[i].handle)->v0C();
        self->slots[i].active = 0;
    }
}
}
