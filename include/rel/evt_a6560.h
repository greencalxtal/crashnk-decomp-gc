// Shared types of the track event actions at .text 0xA6560..0xA943C.
// Names are local placeholders: only offsets and vtable slots come from retail.
#ifndef REL_EVT_A6560_H
#define REL_EVT_A6560_H

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

struct Source;

struct Allocator {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(u32 size);  // +0x1C
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void free(void* ptr);   // +0x2C
};

struct Action {
    void* vtbl;             // 0x00
    Allocator* allocator;   // 0x04
};

struct EffectOwner {
    u8 pad0[0x150];
    u8 unk150;
};

struct Effects {
    u32 unk0;
    EffectOwner* owner;     // 0x04
};

struct EntData {
    u32 unk0;
};

// vptr at +4
struct Ent : EntData {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C(s32 a, s32 b, s32 c);  // +0x2C
    u16 unk8;               // 0x08
    u16 unkA;               // 0x0A
    u8 pad0C[0x10 - 0x0C];
    u8 position[0x88 - 0x10];  // 0x10
    Effects* effects;       // 0x88
};

struct Kart {
    u8 pad0[0x38];
    Ent* ent;               // 0x38
};

struct Event {
    u8 entered;             // 0x00
    Kart* kart;             // 0x04
};

struct Ids13 { s32 v[13]; };

extern "C" void* lbl_1_data_104C4[];
extern "C" void fn_80006E00(void* ptr);
extern "C" u8 fn_1_179E94(Source* src, s32 line, s32 column);
extern "C" s32 fn_1_179780(Source* src, s32 line, s32 column);
extern "C" f32 fn_1_1798B0(Source* src, s32 line, s32 column);
extern "C" void fn_1_179B38(Source* src, s32 line, s32 column, char* out, s32 size);
extern "C" s32 fn_1_179734(Source* src);
extern "C" u8 fn_1_C15BC(void* effects, s32 id);
extern "C" void fn_1_C1604(void* effects, s32 id, s32 value);
extern "C" void fn_1_55F8C(void* owner);
extern "C" void fn_1_560B0(Ent* self, Ent* other, s32 amount);
extern "C" void fn_1_573D4(Ent* self, s32 a);

// Clears the pickup effects before a hit; returns 0 when the hit is ignored.
static inline u8 beginHit(Effects* effects, const Ids13& table) {
    if (fn_1_C15BC(effects, 0x13)) {
        return 0;
    }
    if (fn_1_C15BC(effects, 0)) {
        fn_1_C1604(effects, 0, 0);
        return 0;
    }
    if (fn_1_C15BC(effects, 2)) {
        return 0;
    }
    if (effects->owner->unk150) {
        return 0;
    }
    fn_1_55F8C(effects->owner);
    Ids13 ids = table;
    for (u32 i = 0; i < 13; i++) {
        if (fn_1_C15BC(effects, ids.v[i])) {
            fn_1_C1604(effects, ids.v[i], 0);
        }
    }
    return 1;
}

#endif
