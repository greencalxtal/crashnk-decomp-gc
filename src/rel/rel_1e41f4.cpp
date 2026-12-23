// VV text widget: string and font setters and geometry rebuild.
#include "global.h"
#include "string.h"

#define FONT_TAG 0x464F4E54 // 'FONT'

// Virtual slots by retail vtable offset.
struct Pool {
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
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void vBC();
    virtual void vC0();
    virtual char* reallocate(char* ptr, s32 size); // 0xC4
    virtual void vC8();
    virtual void vCC();
    virtual void vD0();
    virtual void vD4();
    virtual void vD8();
    virtual void vDC();
    virtual void vE0();
    virtual void release(void* ptr); // 0xE4
};

struct Heap {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void release(void* ptr); // 0x2C
};

struct Model {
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
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void draw(s32 index, void* transform); // 0x9C
};

struct Ref {
    u32 vtbl;
    u32 refCount;
};

struct Font : Ref {
    u32 _8;
    f32 height;
    u8 _10[8];
    u32 vertexFormat;
    u8 _1c[0xC];
    u32 tag;
    u32 align;
    f32 scale;
};

struct Style {
    u8 _0[0x40];
    f32 scale;
    u32 flags;
};

struct VertexList {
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
    virtual void v4C();
    virtual void v50();
    virtual void create(u32* format, s32 count, s32 a, s32 b); // 0x54
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void vBC();
    virtual void vC0();
    virtual void vC4();
    virtual void vC8();
    virtual void vCC();
    virtual void vD0();
    virtual void vD4();
    virtual void vD8();
    virtual void resize(u32* format, s32 count, s32 a, s32 b); // 0xDC
    u32 refCount;
    u32 _8;
    u32 count;
};

struct Geometry {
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
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void setPrimitive(s32 type, s32 count, s32 start); // 0x90
    u8 _4[8];
    VertexList* vertices;
};

struct Node {
    u8 _0[0x20];
    void* children;
};

struct ItemList {
    u8 _0[8];
    s32 count;
    u8 _c[4];
    Ref** data;

    inline void clear();
};

struct TextWidget {
    u8 _0[8];
    Node* node;
    f32 width;
    f32 lineHeight;
    f32 offset;
    u8 _18[0x10];
    ItemList* items;
    Style* style;
    Font* font;
    char* text;
    s32 textSize;
    Geometry* geometry;
    VertexList* buffers[2];
    s32 bufferIndex;
    u32 colorA;
    u32 colorB;
};

extern "C" void* fn_8005A8B4(void* self);
extern "C" void fn_800590E4(void* obj);
extern "C" void fn_8005BA54(void* list, u32 value);
extern "C" void fn_8005BAB8(void* list, s32 count);
extern "C" void fn_8005B9F8(void* list, void* child);
extern "C" s32 fn_80147C6C(Font* font, const char* text);
extern "C" f32 fn_80147CD8(Font* font, const char* text);
extern "C" void* fn_1_136A10(void* heap, s32 index);
extern "C" char* fn_1_1E547C(const char* text, const char* delim, s32 max, s32* out);
extern "C" void fn_1_1E4830(Font* font, VertexList* vertices, const char* text, u32 colorA,
                            u32 colorB, void* matrix);
extern "C" void fn_1_1E44EC(TextWidget* self, const char* text);
extern "C" void fn_1_1E459C(TextWidget* self);
extern "C" u8 lbl_1_bss_730[];
extern "C" const char lbl_1_data_29B40[];
extern "C" u8 lbl_802399F0[];
extern "C" const f32 lbl_801E7FA0;

static inline void release(Ref* obj) {
    if (obj != 0) {
        obj->refCount--;
        if ((obj->refCount & 0x7FFFFF) == 0) {
            fn_800590E4(obj);
        }
    }
}

static inline void addRef(Ref* obj) {
    if (obj != 0) {
        obj->refCount++;
    }
}

inline void ItemList::clear() {
    s32 n = count;
    for (s32 i = 0; i < n; i++) {
        release(data[i]);
    }
    s32 m = count;
    for (s32 j = 0; j < m; j++) {
        data[j] = 0;
    }
    count = 0;
}

extern "C" void fn_1_1E41F4(TextWidget* self) {
    char* text = self->text;
    if (text != 0) {
        ((Pool*)fn_8005A8B4(self))->release(text);
    }
}

extern "C" void fn_1_1E423C(TextWidget* self, const u32* colors) {
    u32 a = colors[0];
    u32 b = colors[1];
    if (self->colorA != a || self->colorB != b) {
        self->colorA = a;
        self->colorB = b;
        fn_1_1E459C(self);
    }
}

extern "C" void fn_1_1E4284(TextWidget* self, const char* text, u32 align, f32 scale) {
    Font* font = self->font;
    if (font != 0) {
        if (font->tag == FONT_TAG) {
            font->align = align;
            self->font->scale = scale;
            s32 length;
            char* line = fn_1_1E547C(text, lbl_1_data_29B40, 10, &length);
            if (line != 0) {
                fn_1_1E44EC(self, line);
                Heap* heap = (Heap*)fn_1_136A10(*(void**)(*(u8**)lbl_1_bss_730 + 0x54), 2);
                heap->release(line);
            } else {
                fn_1_1E44EC(self, text);
            }
        } else {
            fn_1_1E44EC(self, text);
        }
    }
}

extern "C" void fn_1_1E4350(TextWidget* self, Font* font) {
    addRef(font);
    release(self->font);
    self->font = font;
    if (font != 0) {
        self->items->clear();
        fn_8005BA54(self->items, *(u32*)((u8*)font + 0x14));
    }
}

extern "C" void fn_1_1E4454(TextWidget* self) {
    Font* font = self->font;
    if (font != 0) {
        if (font->tag == FONT_TAG) {
            return;
        }
        VertexList* model = self->geometry->vertices;
        if (model != 0) {
            s32 count = model->count;
            for (s32 i = 0; i < count; i++) {
                ((Model*)self->geometry->vertices)->draw(i, self->_18);
            }
        }
    }
}

extern "C" void fn_1_1E44EC(TextWidget* self, const char* text) {
    if (self->text != 0 && strcmp(self->text, text) == 0) {
        return;
    }
    char* buffer;
    s32 size = strlen(text) + 1;
    buffer = self->text;
    if (buffer == 0 || size != self->textSize) {
        self->text = ((Pool*)fn_8005A8B4(self))->reallocate(buffer, size);
    }
    memcpy(self->text, text, size);
    self->textSize = size;
    fn_1_1E459C(self);
}

extern "C" void fn_1_1E459C(TextWidget* self) {
    fn_8005BAB8(self->node->children, 0);
    Font* font = self->font;
    if (font == 0 || self->text == 0 || *self->text == 0) {
        return;
    }

    if (self->style != 0) {
        // Retail leaves this register unset for any other value (0, 3, 5..7).
        u32 align;
        switch (self->style->flags & 7) {
        case 1:
            align = 0;
            break;
        case 2:
            align = 2;
            break;
        case 4:
            align = 1;
            break;
        }
        font->align = align;
        self->font->scale = self->style->scale;
    }

    self->bufferIndex ^= 1;
    VertexList* vertices = *(self->bufferIndex ? &self->buffers[1] : &self->buffers[0]);
    s32 quads = fn_80147C6C(self->font, self->text);
    if (vertices->count != quads * 3) {
        u32 format = self->font->vertexFormat;
        format |= 4;
        if (vertices->count != 0) {
            vertices->resize(&format, quads * 3, 4, 0);
        } else {
            vertices->create(&format, quads * 3, 4, 0);
        }
    }

    Geometry* geometry = self->geometry;
    addRef((Ref*)vertices);
    release((Ref*)geometry->vertices);
    geometry->vertices = vertices;

    self->geometry->setPrimitive(3, quads, 0);

    fn_1_1E4830(self->font, vertices, self->text, self->colorA, self->colorB, lbl_802399F0);
    fn_8005B9F8(self->node->children, self->geometry);

    f32 height = self->font->height;
    self->width = fn_80147CD8(self->font, self->text);
    self->lineHeight = height;
    self->offset = lbl_801E7FA0;
}
