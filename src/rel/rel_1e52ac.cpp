// REL unit .text 0x1E52AC..0x1E543C: shifts the UVs of every entry of the
// object's "_charMetricsList" by half a texel (+0.5 / width, -0.5 / height).
typedef unsigned char u8;

extern "C" {
void* fn_80056688(void* meta, const char* name);
u8 fn_8005A5AC(void* object, void* meta);
void* fn_8009768C(void* handle, int index);
extern char lbl_1_data_29BA0[];  // "_charMetricsList"
extern void* lbl_80233850;
extern void* lbl_802425E0;
extern float lbl_1_rodata_17370;  // -0.5
extern float lbl_1_rodata_1736C;  // 0.5
}

class MetaOwner {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void* meta();  // +0x4C
};

struct MetaField {
    u8 pad00[8];
    int offset;  // +0x08
};

struct Glyph {
    u8 pad00[0x18];
    float u0;  // +0x18
    float v0;  // +0x1C
    float u1;  // +0x20
    float v1;  // +0x24
};

struct GlyphList {
    u8 pad00[8];
    int count;  // +0x08
    u8 pad0C[4];
    Glyph* glyphs;  // +0x10
};

struct Image {
    u8 pad00[8];
    int width;   // +0x08
    int height;  // +0x0C
};

struct Texture {
    u8 pad00[0xC];
    void* images;  // +0x0C
};

struct Self : MetaOwner {
    u8 pad04[0x1C];
    Texture* texture;  // +0x20
};

extern "C" void fn_1_1E52AC(Self* self) {
    MetaField* field = (MetaField*)fn_80056688(self->meta(), lbl_1_data_29BA0);
    if (!field || !fn_8005A5AC(field, lbl_80233850)) field = 0;
    GlyphList* list = *(GlyphList**)((char*)self + field->offset);
    if (!list || !fn_8005A5AC(list, lbl_802425E0)) list = 0;
    float dv = lbl_1_rodata_17370 / (float)((Image*)fn_8009768C(self->texture->images, 0))->height;
    float du = lbl_1_rodata_1736C / (float)((Image*)fn_8009768C(self->texture->images, 0))->width;
    for (int i = 0; i < list->count; i++) {
        Glyph* g = &list->glyphs[i];
        g->u0 += du;
        g->v0 += dv;
        g->u1 += du;
        g->v1 += dv;
    }
}
