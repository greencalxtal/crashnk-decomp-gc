// REL unit .text 0x1F8FB8..0x1F9380.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// fn_1_1F8FB8 is a 16-byte entry comparator (sorts by the float at +8).
// fn_1_1F8FD8 prepares a batch of scene entries (arg0: mode at +0x3C, count at
// +0x4C, entries at +0x50, holder chain at +0x20) for a render pass: per mode
// it fills each entry from the payload at entry+0xC, sorts the entries, sets
// up three vertex-stream buffers through the holder's vtable (+0x60 begin,
// +0x64 end), emits two vertices per entry through fn_1_1F9380, and finally
// submits the index count through vtable +0x90. arg2 is an optional source
// object consumed by fn_800A2254/fn_800A21B8. Names are local placeholders:
// only offsets, call targets and virtual slots are verified from retail.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern "C" {
void fn_800A2254(void* object);
void fn_800A21B8(void* object, void* entry);
void fn_800AD8E4(void* entry, void* src, void* dst);
void fn_8007B464(void* entries, u32 count, u32 size, void* compare);
void fn_800D84A4(void* buffer);
void fn_1_1F9380(void* arg0, void* entry, u32* count, s32** out1,
                s32 arg4, void** out2, s32 arg6, void** out3, s32 arg8);
}

struct Entry {
    f32 f00;        // 0x00
    f32 f04;        // 0x04
    f32 f08;        // 0x08
    void* payload;  // 0x0C
};

struct Payload {
    u8 pad00[0x0C];
    f32 f0C;  // 0x0C
    f32 f10;  // 0x10
    f32 f14;  // 0x14
};

struct Vt29 {
    u8 pad00[0x60];
    void (*slot60)(void*, void*, s32, ...);  // 0x60
    void (*slot64)(void*, void*, s32);             // 0x64
};

struct Inner29 {
    Vt29* vtable;  // 0x00
    u8 pad04[8];
    s32 f0C;  // 0x0C
};

struct Vt30 {
    u8 pad00[0x90];
    void (*slot90)(void*, s32, u32, s32);  // 0x90
};

struct Inner30 {
    Vt30* vtable;  // 0x00
    u8 pad04[8];
    Inner29* f0C;  // 0x0C
};

struct Mid20 {
    u8 pad00[0x10];
    Inner30** f10;  // 0x10
};

struct Batch {
    u8 pad00[0x20];
    Mid20* f20;  // 0x20
    u8 pad24[0x18];
    s32 f3C;  // 0x3C
    u8 pad40[0xC];
    u32 f4C;  // 0x4C
    Entry* f50;  // 0x50
};

struct Scene {
    u8 pad00[0x34];
    void* f34;  // 0x34
    u8 pad38[0x2C];
    u8 f64;  // 0x64
};

struct SceneNode {
    u8 pad00[0x08];
    s32 f08;  // 0x08
    s32 f0C;  // 0x0C
    void* f10;  // 0x10
    s32 f14;  // 0x14
    s32 f18;  // 0x18
};

struct SceneSub {
    u8 pad00[0x10];
    SceneNode*** f10;  // 0x10
    u8 pad14[0x30];
    SceneNode*** f44;  // 0x44
};

struct Tbl {
    u8 pad00[0x10];
    SceneNode** f10;  // 0x10
};

struct SubA {
    u8 pad00[0x10];
    Tbl* f10;  // 0x10
    u8 pad14[0x30];
    s32* f44;  // 0x44
};

struct GlobalDol {
    u8 pad00[8];
    s32 f08;  // 0x08
};

extern GlobalDol* lbl_80239590;

struct RenderBuf {
    s32 f00;  // 0x00
    s32 f04;  // 0x04
    s32 f08;  // 0x08
    s32 f0C;  // 0x0C
    s32 f10;  // 0x10
    s32 f14;  // 0x14
    s32 f18;  // 0x18
};

extern "C" s32 fn_1_1F8FB8(void* a, void* b) {
    Entry* ea = (Entry*)a;
    Entry* eb = (Entry*)b;
    if (ea->f08 < eb->f08) {
        return -1;
    }
    return 1;
}

extern "C" s32 fn_1_1F8FD8(Batch* batch, Scene* scene, void* source) {
    Inner30* holder = *batch->f20->f10;
    Inner29* inner = holder->f0C;
    if (source != 0) {
        fn_800A2254(source);
    }
    switch (batch->f3C) {
    case 0: {
        Entry* entry = batch->f50;
        for (u32 i = 0; i < batch->f4C; i++) {
            fn_800AD8E4(entry, (u8*)entry->payload + 0xC, &scene->f64);
            entry++;
        }
        break;
    }
    case 1: {
        Entry* entry = batch->f50;
        for (u32 i = 0; i < batch->f4C; i++) {
            Payload* src = (Payload*)entry->payload;
            entry->f00 = src->f0C;
            entry->f04 = src->f10;
            entry->f08 = src->f14;
            entry++;
        }
        break;
    }
    case 2: {
        Entry* entry = batch->f50;
        for (u32 i = 0; i < batch->f4C; i++) {
            SubA* sub = (SubA*)scene->f34;
            SceneNode* obj = sub->f10->f10[sub->f44[lbl_80239590->f08]];
            void* value;
            if (obj->f18 >= 0) {
                value = *(void**)((u8*)obj->f10 + obj->f18 * 4);
            } else if (obj->f08 != 0) {
                value = *(void**)((u8*)obj->f10 + (obj->f08 - 1) * 4);
            } else {
                value = (void*)obj->f14;
            }
            fn_800AD8E4(entry, (u8*)entry->payload + 0xC, (u8*)value + 0xC);
            entry++;
        }
        break;
    }
    }
    fn_8007B464(batch->f50, batch->f4C, 0x10, (void*)fn_1_1F8FB8);

    RenderBuf b58;
    RenderBuf b3C;
    RenderBuf b20;
    fn_800D84A4(&b58);
    fn_800D84A4(&b3C);
    fn_800D84A4(&b20);
    s32 value = inner->f0C;
    b58.f04 = 2;
    b58.f00 = 0;
    b58.f08 = 0;
    b58.f0C = value;
    b3C.f00 = 0;
    b3C.f04 = 0;
    b3C.f08 = 0;
    b3C.f0C = value;
    b20.f04 = 3;
    b20.f00 = 0;
    b20.f08 = 0;
    b20.f0C = value;

    inner->vtable->slot60(inner, &b58, 1, value, 0);
    inner->vtable->slot60(inner, &b3C, 1);
    inner->vtable->slot60(inner, &b20, 1);

    u32 count = 0;
    s32* p18 = (s32*)b58.f10;
    void* p14 = (void*)b3C.f10;
    void* p10 = (void*)b20.f10;
    if (source != 0) {
        Entry* entry = batch->f50;
        for (u32 i = 0; i < batch->f4C; i++) {
            fn_800A21B8(source, entry);
            fn_1_1F9380(batch, entry, &count, &p18, b58.f14, &p14, b3C.f14,
                        &p10, b20.f14);
            entry++;
        }
    } else {
        Entry* entry = batch->f50;
        for (u32 i = 0; i < batch->f4C; i++) {
            fn_1_1F9380(batch, entry, &count, &p18, b58.f14, &p14, b3C.f14,
                        &p10, b20.f14);
            entry++;
        }
    }
    inner->vtable->slot64(inner, &b58, 0);
    inner->vtable->slot64(inner, &b3C, 0);
    inner->vtable->slot64(inner, &b20, 0);
    holder->vtable->slot90(holder, 3, (count / 6) * 2, 0);
    return 1;
}
