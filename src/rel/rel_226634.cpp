// main_rel unit .text 0x226634-0x226C54
// Draws one flickering camera-facing quad: the centre is the object's direction
// vector pulled towards the camera by +0x34, the half extents are lbl_80239B28 /
// lbl_80239B34 scaled by +0x30 and pulsed by +0x38 with the timer's phase. The
// two material attributes are pushed around the draw and popped afterwards.
#include "rel/twins.h"

typedef float f32;
typedef signed short s16;
#include "fake_tgmath.h"

struct Entry634 {
    void* f0;
    u32 f4;
    s32 count;      // 0x08
    s32 cap;        // 0x0C
    void** items;   // 0x10
    void* fallback; // 0x14
    s32 current;    // 0x18
    void (*onPop)(void* value, void* context); // 0x1C
};

struct List634 {
    u8 pad0[0x10];
    Entry634** items; // 0x10
};

struct Manager634 {
    u8 pad0[0x10];
    List634* list;  // 0x10
    u8 pad14[0x30 - 0x14];
    void* context;  // 0x30
    u8 pad34[0x44 - 0x34];
    s32* base;      // 0x44
};

struct Attr634 {
    u8 pad0[8];
    s16 index;  // 0x08
    s16 offset; // 0x0A
};

struct Meta634 {
    u8 pad0[8];
    s32 index; // 0x08
};

struct Info634 {
    u8 pad0[0x34];
    Manager634* manager; // 0x34
    u8 pad38[0x44 - 0x38];
    void* f44;           // 0x44
};

struct Items634 {
    u8 pad0[0x10];
    void** items; // 0x10
};

struct Self634 {
    u8 pad0[0x20];
    Items634* list; // 0x20
    u8 pad24[0x2C - 0x24];
    u8 active;      // 0x2C
    u8 pad2D[3];
    f32 size;       // 0x30
    f32 pull;       // 0x34
    f32 pulse;      // 0x38
    u8 pad3C[4];
    Attr634* attr;  // 0x40
};

struct Desc634 {
    u32 f0;     // 0x00
    u32 type;   // 0x04
    u32 f8;     // 0x08
    u32 fC;     // 0x0C
    char* data; // 0x10
    s32 stride; // 0x14
    u32 f18;    // fn_800D84A4 clears 7 words
};

typedef u32 (*VtTime)(void*);

extern "C" {
extern const f32 lbl_1_rodata_17958; // 0
extern const f32 lbl_1_rodata_1795C; // 1
extern const f32 lbl_1_rodata_17970;
extern const f32 lbl_1_rodata_17974;
extern Meta634* lbl_80239590;
extern f32 lbl_80239B28[3];
extern f32 lbl_80239B34[3];
extern s32 lbl_1_bss_58960;
extern void* lbl_1_bss_58950;
extern void* lbl_1_bss_5F654;
extern Attr634* lbl_1_bss_5F5C4;
extern void fn_800AD8E4(f32* out, f32* in, void* matrix);
extern u8 fn_8005A5AC(void* obj, void* meta);
extern void fn_800D84A4(void* desc);
extern void fn_1_1E92BC(void* geom, void* desc, s32 lock);
extern void fn_1_1E92FC(void* geom, void* desc, s32 flags);
extern void fn_800282F4(void* array, s32 count, s32 size);
extern void fn_800F7BCC(Manager634* manager, Entry634* entry, s32 slot);
extern void fn_8012AF7C(void* a, void* self, Manager634* manager);
}

static inline s32 slot634(Manager634* manager, Attr634* attr) {
    return attr->offset + manager->base[attr->index];
}

static inline void push634(Manager634* manager, Attr634* attr) {
    s32 slot = slot634(manager, attr);
    Entry634* entry = manager->list->items[slot];
    s32 count = entry->count;
    if (count < entry->cap) {
        entry->count = count + 1;
    } else {
        fn_800282F4(entry, count + 1, 4);
    }
    entry->items[count] = attr;
    fn_800F7BCC(manager, entry, slot);
}

static inline void pop634(Manager634* manager, Attr634* attr) {
    s32 slot = slot634(manager, attr);
    Entry634* entry = manager->list->items[slot];
    if (entry->onPop != 0) {
        entry->onPop(entry->items[entry->count - 1], manager->context);
    }
    entry->count--;
    fn_800F7BCC(manager, entry, slot);
}

extern "C" void fn_1_226634(Self634* self, Info634* info) {
    if (self->active == 0) {
        return;
    }

    f32 pos[3];
    f32 zero = lbl_1_rodata_17958;
    pos[0] = zero;
    pos[1] = zero;
    pos[2] = zero;

    Manager634* manager = info->manager;
    Entry634* top = manager->list->items[manager->base[lbl_80239590->index]];
    void* value;
    if (top->current >= 0) {
        value = top->items[top->current];
    } else if (top->count != 0) {
        value = top->items[top->count - 1];
    } else {
        value = top->fallback;
    }
    fn_800AD8E4(pos, pos, (char*)value + 0xC);

    f32 x = pos[0];
    f32 y = pos[1];
    f32 z = pos[2];
    f32 length = x * x + y * y + z * z;
    if (length > lbl_1_rodata_17958) {
        length = sqrtf(length);
    }
    f32 inv = lbl_1_rodata_1795C / length;
    f32 pull = -self->pull;
    pos[0] += pull * (x * inv);
    pos[1] += pull * (y * inv);
    pos[2] += pull * (z * inv);

    void* geom = self->list->items[0];
    if (!(geom != 0 && fn_8005A5AC(geom, lbl_1_bss_58950))) {
        geom = 0;
    }

    Desc634 desc;
    fn_800D84A4(&desc);
    desc.type = 0;
    desc.f0 = 0;
    desc.f8 = 0;
    desc.fC = *(u32*)(*(char**)((char*)geom + 0x34 + lbl_1_bss_58960 * 4) + 0xC);
    fn_1_1E92BC(geom, &desc, 1);

    f32 phase = (f32)(*(VtTime*)(*(char**)lbl_1_bss_5F654 + 0x54))(lbl_1_bss_5F654) / lbl_1_rodata_17970;
    f32 wave = lbl_1_rodata_17974 * phase - lbl_1_rodata_1795C;
    f32 sizeA = self->size * (self->pulse * wave + lbl_1_rodata_1795C);
    phase = (f32)(*(VtTime*)(*(char**)lbl_1_bss_5F654 + 0x54))(lbl_1_bss_5F654) / lbl_1_rodata_17970;
    wave = lbl_1_rodata_17974 * phase - lbl_1_rodata_1795C;
    f32 sizeB = self->size * (self->pulse * wave + lbl_1_rodata_1795C);

    f32* v = (f32*)desc.data;
    v[0] = sizeB * lbl_80239B34[0] + pos[0];
    v[1] = sizeB * lbl_80239B34[1] + pos[1];
    v[2] = sizeB * lbl_80239B34[2] + pos[2];
    v = (f32*)(desc.data + desc.stride);
    v[0] = -sizeA * lbl_80239B28[0] + pos[0];
    v[1] = -sizeA * lbl_80239B28[1] + pos[1];
    v[2] = -sizeA * lbl_80239B28[2] + pos[2];
    v = (f32*)(desc.data + desc.stride * 2);
    v[0] = sizeA * lbl_80239B28[0] + pos[0];
    v[1] = sizeA * lbl_80239B28[1] + pos[1];
    v[2] = sizeA * lbl_80239B28[2] + pos[2];
    v = (f32*)(desc.data + desc.stride * 3);
    v[0] = -sizeB * lbl_80239B34[0] + pos[0];
    v[1] = -sizeB * lbl_80239B34[1] + pos[1];
    v[2] = -sizeB * lbl_80239B34[2] + pos[2];

    fn_1_1E92FC(geom, &desc, 0);

    push634(info->manager, self->attr);
    push634(info->manager, lbl_1_bss_5F5C4);
    fn_8012AF7C(info->f44, self, info->manager);
    pop634(info->manager, lbl_1_bss_5F5C4);
    pop634(info->manager, self->attr);
}
