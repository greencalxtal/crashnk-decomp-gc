// REL unit .text 0xED4FC..0xED74C: constructor of the HUD text element.
//
// fn_8009001C is called with the pool only (r4/r5 hold leftovers).
//
// Offsets and call targets are verified from the retail disassembly. Names
// are placeholders.

typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#define NULL 0

struct RefObj {
    void** vtbl;
    u32 refs;
    char pad8[0x18];
    void* list; // +0x20
};

struct Ref {
    RefObj* p;
};

struct HudText {
    void* mgr;
    void* vtbl;
    char pad8[0x18];
    Ref unk20;
    Ref unk24;
    s32 player;
    char pad2C[0x10];
    float scaleX;
    float scaleY;
    char pad44[0x14];
    char name[0x34];
    Ref font; // +0x8C
    u32 color0;
    u32 color1;
    Ref unk98;
    Ref unk9C;
    Ref unkA0;
    s32 align;
};

extern "C" void fn_800590E4(void*);
extern "C" HudText* fn_1_EC7E0(HudText* self, void* mgr);
extern "C" RefObj* fn_8009001C(void* pool);
extern "C" RefObj* fn_80111DA8(void* pool);
extern "C" RefObj* fn_8008C8E0(void* pool);
extern "C" void fn_8005B9F8(void* list, RefObj* obj);

extern "C" char* lbl_1_bss_730; // +0x70: memory pool
extern "C" char lbl_1_data_13B60[];

static inline void ref_release(RefObj* obj) {
    if (obj != NULL) {
        obj->refs--;
        if ((obj->refs & 0x7FFFFF) == 0) {
            fn_800590E4(obj);
        }
    }
}

extern "C" HudText* fn_1_ED4FC(HudText* self, void* mgr) {
    fn_1_EC7E0(self, mgr);
    self->vtbl = lbl_1_data_13B60;
    self->font.p = NULL;
    self->unk98.p = NULL;
    self->unk9C.p = NULL;
    self->unkA0.p = NULL;
    self->align = 0;
    self->name[0] = 0;
    self->scaleX = 1.0f;
    self->scaleY = 1.0f;
    self->color0 = 0xFFFFFFFF;
    self->color1 = 0xFFFFFFFF;

    RefObj* obj = fn_8009001C(*(void**)(lbl_1_bss_730 + 0x70));
    u32 flags = 0;
    flags |= 1;
    flags |= 4;
    flags &= 0xFFF0FFFF;
    flags |= 0x10000;
    ((void (*)(RefObj*, u32*, s32, s32, s32))obj->vtbl[0x74 / 4])(obj, &flags, 0x12C, 6, 0);
    ((void (*)(RefObj*, s32, s32, s32))obj->vtbl[0x90 / 4])(obj, 3, 0x32, 0);

    void* pool = *(void**)(lbl_1_bss_730 + 0x70);
    ref_release(self->unk9C.p);
    self->unk9C.p = fn_80111DA8(pool);
    fn_8005B9F8(self->unk9C.p->list, obj);

    pool = *(void**)(lbl_1_bss_730 + 0x70);
    ref_release(self->unkA0.p);
    self->unkA0.p = fn_8008C8E0(pool);
    ((void (*)(RefObj*, s32))self->unkA0.p->vtbl[0x74 / 4])(self->unkA0.p, 0);

    ref_release(self->unk98.p);
    self->unk98.p = NULL;

    RefObj* node = self->unk9C.p;
    if (node != NULL) {
        node->refs++;
    }
    ref_release(self->unk24.p);
    self->unk24.p = node;
    self->player = 5;
    ref_release(obj);
    return self;
}
