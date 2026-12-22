// REL unit .text 0xEE418..0xEF3D4: two HUD element classes built on the base
// constructed by fn_1_EC7E0 (vtable pointer at +4).
//   HudImage (vtable lbl_1_data_13CE0): ctor fn_1_EE418, dtor fn_1_EE914,
//     message handler fn_1_EED88.
//   HudTrack (vtable lbl_1_data_13CAC, derives HudImage): ctor fn_1_EE5E8,
//     dtor fn_1_EEA84.
// Class and member names are placeholders.

typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

#define NULL 0

// Refcounted object: count in the low 23 bits of +4.
struct HudRef {
    void* vtbl;
    u32 refs;
    void* unk8;
};

struct Vec2 {
    float x, y;
    Vec2(float x_, float y_) : x(x_), y(y_) {}
};

struct HudElem {
    void* unk0;
    void** vtbl;
    char pad8[0x18];
    HudRef* unk20;
    HudRef* unk24;
    s32 unk28;
    char pad2C[0x2C];
    HudRef* unk58; // image
    float size[2]; // +0x5C
    float unk64, unk68, unk6C, unk70; // x0, y0, x1, y1
    s32 flip;                         // +0x74
    HudRef* unk78;                    // HudTrack from here
    HudRef* unk7C;
    u8 unk80;
    HudRef* unk84;
    HudRef* unk88;
};

// Same object seen through its vtable (pointer at +4), for the virtual calls.
struct HudVirt {
    void* unk0;
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void setColour(float* rgba); // 0x28
};

extern "C" void fn_1_EC7E0(HudElem* self, void* mgr);
extern "C" void fn_1_ECF48(HudElem* self, const char* name, const char* value);
extern "C" void fn_1_EF790(HudElem* self, void* text);
extern "C" void fn_1_EF910(HudElem* self, float* pair);
extern "C" void* fn_1_135B20(void* table, const char* key);
extern "C" void fn_800590E4(void* obj);
extern "C" void fn_80006E00(void* ptr); // operator delete
extern "C" bool fn_8005A5AC(void* obj, void* meta);
extern "C" HudRef* fn_8014EBA0(void* ctx);
extern "C" HudRef* fn_80098284(void* ctx);
extern "C" HudRef* fn_800F5AD0(void* ctx);
extern "C" HudRef* fn_8008C8E0(void* ctx);
extern "C" void fn_8014E7E4(void* image, float* size);
extern "C" void fn_8014E830(void* image, const Vec2& uv0, const Vec2& uv1);
extern "C" void fn_80112E94(void* obj, void* arg);
extern "C" int strcmp(const char* a, const char* b);
extern "C" char* strstr(const char* a, const char* b);
extern "C" int sscanf(const char* s, const char* fmt, ...);

extern "C" char* lbl_1_bss_730;    // global state; +0x70: creation context
extern "C" char* lbl_1_bss_3AEC0;  // +0x338: string table
extern "C" void* lbl_80242848;     // image metaclass
extern "C" void* lbl_802408D8;     // metaclass of the object at +0x24
extern "C" void* lbl_1_data_13500[];
extern "C" void* lbl_1_data_13A08[];
extern "C" void* lbl_1_data_13CAC[];
extern "C" void* lbl_1_data_13CE0[];
extern "C" char lbl_1_data_13B98[]; // string pool of this TU:
// +0xBC "texture", +0xC4 ".tga", +0xCC ".png", +0xD4 "size", +0xDC "%f %f",
// +0xE4 "flip", +0xEC "none", +0xF4 "vertical", +0x100 "horizontal",
// +0x10C "both"
extern "C" const float lbl_1_rodata_15A50; // 100.0f
extern "C" const float lbl_1_rodata_15A54; // 0.0f
extern "C" const float lbl_1_rodata_15A58; // 1.0f

static inline void release(HudRef* obj) {
    if (obj != NULL) {
        obj->refs = obj->refs - 1;
        if ((obj->refs & 0x7FFFFF) == 0) {
            fn_800590E4(obj);
        }
    }
}

// Smart pointer assignment from a raw pointer that already owns a reference.
static inline void adopt(HudRef** dst, HudRef* obj) {
    release(*dst);
    *dst = obj;
}

// Smart pointer copy assignment.
static inline void assign(HudRef** dst, HudRef* obj) {
    if (obj != NULL) {
        obj->refs = obj->refs + 1;
    }
    release(*dst);
    *dst = obj;
}

// Smart pointer member destructor.
static inline void refDtor(HudRef** ref) {
    if (ref != NULL) {
        release(*ref);
    }
}

static inline HudRef* dynCast(HudRef* obj, void* const& meta) {
    if (obj != NULL && fn_8005A5AC(obj, meta)) {
        return obj;
    }
    return NULL;
}

// Virtual slot of an object: vtable pointer at +0, slot at byte offset off.
static inline void* vslot(void* obj, u32 off) {
    return (*(void***)obj)[off / 4];
}

// The HudImage constructor. A macro because retail lays out its locals in one
// order out of line (fn_1_EE418) and the other when inlined (fn_1_EE5E8).
#define IMAGE_CTOR(self, mgr) \
    fn_1_EC7E0(self, mgr); \
    self->vtbl = lbl_1_data_13CE0; \
    self->unk58 = NULL; \
    void* ctx = *(void**)(lbl_1_bss_730 + 0x70); \
    release(self->unk58); \
    self->unk58 = fn_8014EBA0(ctx); \
    self->size[0] = lbl_1_rodata_15A50; \
    self->size[1] = lbl_1_rodata_15A50; \
    fn_8014E7E4(dynCast(self->unk58, lbl_80242848), self->size); \
    Vec2 uv0(lbl_1_rodata_15A54, lbl_1_rodata_15A58); \
    Vec2 uv1(lbl_1_rodata_15A58, lbl_1_rodata_15A54); \
    fn_8014E830(dynCast(self->unk58, lbl_80242848), uv0, uv1); \
    self->flip = 0; \
    assign(&self->unk24, self->unk20); \
    fn_80112E94(self->unk20, self->unk58->unk8); \
    self->unk28 = 3; \
    float colour[4]; \
    colour[0] = lbl_1_rodata_15A58; \
    colour[1] = lbl_1_rodata_15A58; \
    colour[2] = lbl_1_rodata_15A58; \
    colour[3] = lbl_1_rodata_15A58; \
    ((HudVirt*)self)->setColour(colour);

static inline void imageCtor(HudElem* self, void* mgr) {
    HudElem* image = (HudElem*)(void*)self; // cast keeps the copy retail has
    IMAGE_CTOR(image, mgr);
}

static inline void baseDtor(HudElem* self) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_13A08;
        adopt(&self->unk20, NULL);
        refDtor(&self->unk24);
        refDtor(&self->unk20);
        if (self != NULL) {
            self->vtbl = lbl_1_data_13500;
        }
    }
}

static inline void imageDtorBody(HudElem* self) {
    self->vtbl = lbl_1_data_13CE0;
    adopt(&self->unk58, NULL);
    refDtor(&self->unk58);
    baseDtor(self);
}

static inline void imageDtor(HudElem* self) {
    if (self != NULL) {
        imageDtorBody(self);
    }
}

extern "C" HudElem* fn_1_EE418(HudElem* self, void* mgr) {
    IMAGE_CTOR(self, mgr);
    return self;
}

extern "C" HudElem* fn_1_EE5E8(HudElem* self, void* mgr) {
    imageCtor(self, mgr);
    self->vtbl = lbl_1_data_13CAC;
    self->unk78 = NULL;
    self->unk7C = NULL;
    self->unk84 = NULL;
    self->unk88 = NULL;
    void* ctx = *(void**)(lbl_1_bss_730 + 0x70);
    release(self->unk88);
    self->unk88 = fn_80098284(ctx);
    ((void (*)(void*, s32))vslot(self->unk88, 0x58))(self->unk88, 0);
    self->unk80 = 0;
    release(self->unk78);
    self->unk78 = fn_800F5AD0(ctx);
    release(self->unk7C);
    self->unk7C = fn_8008C8E0(ctx);
    ((void (*)(void*, s32))vslot(self->unk7C, 0x74))(self->unk7C, 0);
    char* node = (char*)dynCast(self->unk24, lbl_802408D8);
    void* rend = **(void***)(*(char**)(node + 0x1C) + 0x10);
    ((void (*)(void*, HudRef*))vslot(rend, 0x74))(rend, self->unk78);
    return self;
}

extern "C" HudElem* fn_1_EE914(HudElem* self, short flag) {
    if (self != NULL) {
        imageDtorBody(self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" HudElem* fn_1_EEA84(HudElem* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_13CAC;
        adopt(&self->unk58, NULL);
        adopt(&self->unk78, NULL);
        adopt(&self->unk7C, NULL);
        adopt(&self->unk84, NULL);
        refDtor(&self->unk88);
        refDtor(&self->unk84);
        refDtor(&self->unk7C);
        refDtor(&self->unk78);
        imageDtor(self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

// Mirrors the image by swapping the texture coordinates.
static inline void setFlip(HudElem* self, s32 flip) {
    if (self->flip != flip) {
        self->flip = flip;
        HudRef* image = dynCast(self->unk58, lbl_80242848);
        switch (self->flip) {
        case 0:
            fn_8014E830(image, Vec2(self->unk64, self->unk70), Vec2(self->unk6C, self->unk68));
            break;
        case 1:
            fn_8014E830(image, Vec2(self->unk6C, self->unk70), Vec2(self->unk64, self->unk68));
            break;
        case 2:
            fn_8014E830(image, Vec2(self->unk64, self->unk68), Vec2(self->unk6C, self->unk70));
            break;
        case 3:
            fn_8014E830(image, Vec2(self->unk6C, self->unk68), Vec2(self->unk64, self->unk70));
            break;
        }
    }
}

extern "C" void fn_1_EED88(HudElem* self, const char* name, const char* value) {
    char* str = lbl_1_data_13B98;
    fn_1_ECF48(self, name, value);
    if (strcmp(name, str + 0xBC) == 0) {
        if (strstr(value, str + 0xC4) == NULL && strstr(value, str + 0xCC) == NULL) {
            fn_1_EF790(self, fn_1_135B20(*(void**)(lbl_1_bss_3AEC0 + 0x338), value));
        }
    } else if (strcmp(name, str + 0xD4) == 0) {
        float pair[2];
        if (sscanf(value, str + 0xDC, &pair[0], &pair[1]) == 2) {
            fn_1_EF910(self, pair);
        }
    } else if (strcmp(name, str + 0xE4) == 0) {
        if (strcmp(value, str + 0xEC) == 0) {
            setFlip(self, 0);
        } else if (strcmp(value, str + 0xF4) == 0) {
            setFlip(self, 2);
        } else if (strcmp(value, str + 0x100) == 0) {
            setFlip(self, 1);
        } else if (strcmp(value, str + 0x10C) == 0) {
            setFlip(self, 3);
        }
    }
}
