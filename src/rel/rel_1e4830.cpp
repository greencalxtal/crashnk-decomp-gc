// REL unit .text 0x1E4830..0x1E5148.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Glyph-run emitter. The font object (arg1) hands out three render streams
// (positions, UVs, colours) through its vtable +0x60; the text is walked
// character by character and every code point is looked up in the char-metrics
// table found at self + metrics->0x8. Each accepted glyph writes a 6-vertex
// quad (two triangles) into each stream. A '\n' re-aligns the pen x from the
// next line's width (state 0 and the unknown ones left, 1 right, 2 centred) and advances the pen y by self+0x24 * self+0x0C; the three streams
// are closed through vtable +0x64 at the end. The two packed colours are
// byte-swapped.
// Names are local placeholders: only offsets, slots and call targets are
// verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;

extern "C" {
int __cntlzw(unsigned int value);
u8 fn_800A69EC(int mode, void* meta);
void* fn_80056688(void* meta, const char* name);
u8 fn_8005A5AC(void* object, void* meta);
void fn_800D84A4(void* block);
float fn_80147CD8(void* self, const char* text);
void* fn_1_136A10(void* driver, int index);
int fn_80028528(void* table, void* key, void* compare, int size);
void fn_800A8D9C(int mode, void* a, void* b, int one);
int strlen(const char* s);
char* strcpy(char* dst, const char* src);
char* strchr(const char* s, int c);
int fn_1_1E4820(u16* a, u16* b);

// Global objects shared with the retail TU (they live in the auto data units).
extern char lbl_1_data_29BA0[];
extern void* lbl_80233850;
extern void* lbl_802425E0;
extern void* lbl_1_bss_730;
extern char lbl_802399F0;
extern float lbl_1_rodata_17368;  // 0.0
extern float lbl_1_rodata_1736C;  // 0.5
}

// A render stream: a small descriptor filled in by the font's begin call.
// +0x10 is the mapped output pointer and +0x14 its byte stride.
struct RenderStream {
    int unk00;    // +0x00
    int mode;     // +0x04 (0, 3, 2 for the three streams)
    int unk08;    // +0x08
    int limit;    // +0x0C (font +0x0C, the maximum vertex count)
    u8* out;      // +0x10
    int stride;   // +0x14
    int unk18;    // +0x18

    RenderStream(int mode_, int limit_) {
        fn_800D84A4(this);
        mode = mode_;
        unk00 = 0;
        unk08 = 0;
        limit = limit_;
    }

    float* at(int index) { return (float*)(out + stride * index); }
};

// One entry of the char-metrics table, 0x28 bytes.
struct Glyph {
    u8 pad00[4];
    float advance;  // +0x04
    float x;        // +0x08
    float y;        // +0x0C
    float width;    // +0x10
    float height;   // +0x14
    float u0;       // +0x18
    float v0;       // +0x1C
    float u1;       // +0x20
    float v1;       // +0x24
};

struct GlyphTable {
    u8 pad00[0x10];
    Glyph* glyphs;  // +0x10
};

// The named metrics object: only the field used to index self is known.
struct Metrics {
    u8 pad00[8];
    int glyphTableOffset;  // +0x08
};

struct SelfVt {
    u8 pad00[0x4C];
    void* (*drawRun)(void* self, u8 first, u32 arg2, u32 arg3, int clz);  // +0x4C
};

struct Self {
    SelfVt* vt;       // +0x00
    u8 pad04[8];
    float lineHeight;  // +0x0C
    float originY;     // +0x10
    u8 pad14[0x10];
    float lineStep;    // +0x24
    u8 pad28[4];
    int alignState;    // +0x2C
    float alignWidth;  // +0x30
};

class Font {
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
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void begin(RenderStream* stream, int mode);  // +0x60
    virtual void end(RenderStream* stream, int mode);    // +0x64

    u8 pad04[8];
    int maxVertices;  // +0x0C
};

// The memory pool returned by fn_1_136A10.
class Pool {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual char* alloc(int size);  // +0x1C
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void release(char* p);  // +0x2C
};

static __inline Pool* tempPool() {
    return (Pool*)fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 2);
}

// Negated width of the text up to its first line break.
static __inline float lineWidth(Self* self, const char* text) {
    Pool* pool = tempPool();
    char* dup = pool->alloc(strlen(text) + 1);
    strcpy(dup, text);
    char* nl = strchr(dup, '\n');
    if (nl != 0) {
        *nl = 0;
    }
    float w = self->alignWidth;
    w = -fn_80147CD8(self, dup) * w;
    tempPool()->release(dup);
    return w;
}

// First pen x of a line.
static __inline float lineStart(Self* self, const char* text) {
    if (*text == 0) {
        return lbl_1_rodata_17368;
    }
    switch (self->alignState) {
    case 0:
        return lbl_1_rodata_17368;
    case 2:
        return lbl_1_rodata_1736C * lineWidth(self, text);
    case 1:
        return lineWidth(self, text);
    }
    return lbl_1_rodata_17368;
}

static __inline void* castTo(void* object, void* meta) {
    return object != 0 && fn_8005A5AC(object, meta) != 0 ? object : 0;
}

static __inline void putPos(RenderStream& s, int index, float x, float y, int noColor, int mode) {
    float* v = s.at(index);
    v[0] = x;
    v[1] = y;
    v[2] = lbl_1_rodata_17368;
    if ((u8)noColor) {
        fn_800A8D9C(mode, v, v, 1);
    }
}

static __inline void putUv(RenderStream& s, int index, float u, float v) {
    float* p = s.at(index);
    p[0] = u;
    p[1] = v;
}

// Byte swap without the low byte: retail leaves it in r5 for drawRun.
static u32 colorMid(u32 x) {
    return ((x >> 8) & 0xFF00) | (x >> 24) | ((x << 8) & 0xFF0000);
}

static u32 colorFull(u32 x) {
    return (x << 24) | colorMid(x);
}

extern "C" void fn_1_1E4830(void* self_, void* font_, const char* text, u32 colorA, u32 colorB, int mode) {
    Self* self = (Self*)self_;
    Font* font = (Font*)font_;
    const char* p = text;
    int maxVertices = font->maxVertices;
    int index = 0;
    u8 first = fn_800A69EC(mode, &lbl_802399F0);
    int noColor = (first == 0);
    u32 colA = colorFull(colorA);
    u32 colB = colorFull(colorB);
    u32 midA = colorMid(colorA);
    void* meta = self->vt->drawRun(self, first, midA, colorA << 24, __cntlzw(first));

    void* metrics = castTo(fn_80056688(meta, lbl_1_data_29BA0), lbl_80233850);
    void* glyphTable =
        castTo(*(void**)((char*)self + ((Metrics*)metrics)->glyphTableOffset), lbl_802425E0);

    RenderStream pos(0, maxVertices);
    RenderStream uv(3, maxVertices);
    RenderStream col(2, maxVertices);
    font->begin(&pos, 1);
    font->begin(&uv, 1);
    font->begin(&col, 1);

    float penY = self->originY;
    float penX = lineStart(self, p);

    for (; *p != 0; p++) {
        if (*p == '\n') {
            penX = lineStart(self, p + 1);
            penY += self->lineStep * self->lineHeight;
        } else {
            u16 key = (u8)*p;
            int found = fn_80028528(glyphTable, &key, (void*)fn_1_1E4820, 0x28);
            if (found >= 0) {
                if (index + 6 > maxVertices) {
                    break;
                }
                Glyph* g = &((GlyphTable*)glyphTable)->glyphs[found];
                float x0 = penX + g->x;
                float y0 = penY + g->y;
                float x1 = x0 + g->width;
                float y1 = y0 + g->height;
                putPos(pos, index + 0, x0, y0, noColor, mode);
                putPos(pos, index + 1, x1, y1, noColor, mode);
                putPos(pos, index + 2, x1, y0, noColor, mode);
                putPos(pos, index + 3, x0, y0, noColor, mode);
                putPos(pos, index + 4, x0, y1, noColor, mode);
                putPos(pos, index + 5, x1, y1, noColor, mode);
                putUv(uv, index + 0, g->u0, g->v0);
                putUv(uv, index + 1, g->u1, g->v1);
                putUv(uv, index + 2, g->u1, g->v0);
                putUv(uv, index + 3, g->u0, g->v0);
                putUv(uv, index + 4, g->u0, g->v1);
                putUv(uv, index + 5, g->u1, g->v1);
                *(u32*)col.at(index + 0) = colB;  // top
                *(u32*)col.at(index + 1) = colA;  // bottom
                *(u32*)col.at(index + 2) = colB;
                *(u32*)col.at(index + 3) = colB;
                *(u32*)col.at(index + 4) = colA;
                *(u32*)col.at(index + 5) = colA;
                penX += g->advance;
                index += 6;
            }
        }
    }

    font->end(&col, 2);
    font->end(&uv, 2);
    font->end(&pos, 2);
}
