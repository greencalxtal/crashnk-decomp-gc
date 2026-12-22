// REL unit .text 0xEF3D4..0xEFAEC: message handler and setters of the HUD
// image / track elements of rel_0ee418.cpp. Names are placeholders.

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

// Node holding a child list at +0x20.
struct HudNode {
    char pad0[0x20];
    void* list;
};

struct HudElem {
    void* unk0;
    void** vtbl;
    char pad8[0x20];
    s32 unk28;
    char pad2C[0x1C];
    float colour[4]; // +0x48
    HudRef* unk58;   // image
    float size[2];   // +0x5C
    float unk64, unk68, unk6C, unk70; // x0, y0, x1, y1
    s32 flip;        // +0x74
    HudNode* unk78;  // HudTrack from here
    void* unk7C;
    u8 unk80;
    HudRef* unk84;
    void* unk88;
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

extern "C" void fn_1_ED088(HudElem* self);
extern "C" void fn_1_EED88(HudElem* self, const char* name, const char* value);
extern "C" void fn_1_E96E8(HudRef** out, void* a, const char* name);
extern "C" void fn_1_EC9BC(void* obj, const float* rgba);
extern "C" void fn_800590E4(void* obj);
extern "C" bool fn_8005A5AC(void* obj, void* meta);
extern "C" void fn_8005B9F8(void* list, void* child);
extern "C" void fn_8005BAB8(void* list, s32 count);
extern "C" void fn_8005BC74(void** out, void* list, void* child, s32 start);
extern "C" void fn_8014E7E4(void* image, float* size);
extern "C" void fn_8014E830(void* image, const Vec2& uv0, const Vec2& uv1);
extern "C" void fn_8014E960(void* image, void* texture);
extern "C" int strcmp(const char* a, const char* b);
extern "C" char* strstr(const char* a, const char* b);

extern "C" char* lbl_1_bss_3AEC0;  // +0x338: resources
extern "C" void* lbl_1_bss_3B46C;
extern "C" void* lbl_80242848;     // image metaclass
extern "C" char lbl_1_data_13B98[]; // +0xBC "texture", +0xC4 ".tga", +0xCC ".png"
extern "C" const float lbl_1_rodata_15A54; // 0.0f

static inline void release(HudRef* obj) {
    if (obj != NULL) {
        obj->refs = obj->refs - 1;
        if ((obj->refs & 0x7FFFFF) == 0) {
            fn_800590E4(obj);
        }
    }
}

// Smart pointer copy assignment.
static inline void assign(HudRef** dst, HudRef* obj) {
    if (obj != NULL) {
        obj->refs = obj->refs + 1;
    }
    release(*dst);
    *dst = obj;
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

static inline void* defaultTexture() {
    return *(void**)(*(char**)(lbl_1_bss_3AEC0 + 0x338) + 0xC);
}

static inline void refreshColour(HudElem* self) {
    if (self->colour[0] >= lbl_1_rodata_15A54) {
        ((HudVirt*)self)->setColour(self->colour);
    }
}

extern "C" void fn_1_EF5C4(HudElem* self);
extern "C" void fn_1_EF64C(HudElem* self, HudRef* texture);

extern "C" void fn_1_EF3D4(HudElem* self, const char* name, const char* value) {
    char* str = lbl_1_data_13B98;
    if (strcmp(name, str + 0xBC) == 0 &&
        (strstr(value, str + 0xC4) != NULL || strstr(value, str + 0xCC) != NULL)) {
        HudRef* texture;
        fn_1_E96E8(&texture, lbl_1_bss_3B46C, value);
        fn_1_EF64C(self, texture);
        release(texture);
    } else {
        fn_1_EED88(self, name, value);
    }
}

extern "C" void fn_1_EF4B4(HudElem* self) {
    fn_1_ED088(self);
    void* texture = defaultTexture();
    fn_8014E960(dynCast(self->unk58, lbl_80242848), texture);
}

extern "C" void fn_1_EF538(HudElem* self) {
    fn_1_ED088(self);
    void* texture = defaultTexture();
    fn_8014E960(dynCast(self->unk58, lbl_80242848), texture);
    fn_1_EF5C4(self);
}

static inline void rebuildChildren(HudElem* self) {
    fn_8005BAB8(self->unk78->list, 0);
    if (self->unk80) {
        fn_8005B9F8(self->unk78->list, self->unk7C);
    }
    if (self->unk84 != NULL) {
        fn_8005B9F8(self->unk78->list, self->unk88);
        ((void (*)(void*, HudRef*))vslot(self->unk88, 0x78))(self->unk88, self->unk84);
    }
}

extern "C" void fn_1_EF5C4(HudElem* self) {
    rebuildChildren(self);
}

extern "C" void fn_1_EF64C(HudElem* self, HudRef* texture) {
    if (texture != NULL) {
        assign(&self->unk84, texture);
        fn_8014E960(dynCast(self->unk58, lbl_80242848), self->unk84);
        refreshColour(self);
        rebuildChildren(self);
    }
}

// Sets the image's texture rectangle, keeping the current mirroring.
extern "C" void fn_1_EF790(HudElem* self, const float* rect) {
    if (rect != NULL) {
        self->unk64 = rect[0];
        self->unk68 = rect[1];
        self->unk6C = rect[2];
        self->unk70 = rect[3];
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

extern "C" void fn_1_EF910(HudElem* self, const float* size) {
    float x = size[0];
    float y = size[1];
    self->size[0] = x;
    self->size[1] = y;
    fn_8014E7E4(dynCast(self->unk58, lbl_80242848), self->size);
    refreshColour(self);
}

extern "C" void fn_1_EF9BC(HudElem* self, const float* rgba) {
    u8 same = 0;
    if (self->colour[0] == rgba[0] && self->colour[1] == rgba[1] && self->colour[2] == rgba[2] &&
        self->colour[3] == rgba[3]) {
        same = 1;
    }
    if (!same) {
        self->colour[0] = rgba[0];
        self->colour[1] = rgba[1];
        self->colour[2] = rgba[2];
        self->colour[3] = rgba[3];
        if (self->unk58->unk8 != NULL) {
            fn_1_EC9BC(self->unk58->unk8, rgba);
        }
    }
}

extern "C" void fn_1_EFA58(HudElem* self, u8 show) {
    if (show != self->unk80) {
        if (show) {
            fn_8005B9F8(self->unk78->list, self->unk7C);
        } else {
            void* removed;
            fn_8005BC74(&removed, self->unk78->list, self->unk7C, 0);
        }
        self->unk80 = show;
    }
}

extern "C" void fn_1_EFAD4(HudElem* self, u8 visible) {
    s32 state = 3;
    if (visible) {
        state = 0;
    }
    self->unk28 = state;
}
