// REL unit .text 0x1E4830..0x1E5148.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Glyph-run emitter. The font object (arg1) hands out three render streams
// (positions, UVs, colours) through its vtable +0x60; the text is walked
// character by character and every code point is looked up in the char-metrics
// table found at self + metrics->0x8. Each accepted glyph writes a 6-vertex
// quad (two triangles) into each stream. A '\n' re-aligns the pen x from the
// next line's width (state 0 left, 1 centred without the half scale, 2/3
// centred) and advances the pen y by self+0x24 * self+0x0C; the three streams
// are closed through vtable +0x64 at the end. The byte permutation applied to
// the two packed colours is reproduced exactly as retail does it (it is not a
// plain byte swap: the middle word is OR-ed with the shifted low byte).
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
    void* (*drawRun)(void* self, u8 first, u32 arg2, u32 arg3, int clz);  // +0x4C, returns the meta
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

struct FontVt {
    u8 pad00[0x60];
    void (*begin)(void* self, RenderStream* stream, int mode);  // +0x60
    void (*end)(void* self, RenderStream* stream, int mode);    // +0x64
};

struct Font {
    FontVt* vt;        // +0x00
    u8 pad04[8];
    int maxVertices;   // +0x0C
};

// The string object returned by fn_1_136A10, through its vtable.
struct StrVt {
    u8 pad00[0x1C];
    char* (*alloc)(void* self, int size);  // +0x1C
    u8 pad20[0xC];
    void (*set)(void* self, const char* text);  // +0x2C
};

// Retail's colour permutation: the middle word of the high part is OR-ed
// with the shifted low byte, so it is not an exact byte swap.
static u32 colorMid(u32 x) {
    return ((x >> 8) & 0x00FF0000) | ((x << 8) & 0xFF000000) | ((x & 0xFF) << 8);
}

static u32 colorFull(u32 x) {
    return (x << 24) | colorMid(x);
}

extern "C" void fn_1_1E4830(void* self_, void* font_, const char* text, u32 colorA, u32 colorB, int mode) {
    Self* self = (Self*)self_;
    Font* font = (Font*)font_;
    const char* p = text;
    int index = 0;
    u8 first = fn_800A69EC(mode, &lbl_802399F0);
    int noColor = (first == 0);
    u32 colA = colorFull(colorA);
    u32 colB = colorFull(colorB);
    u32 midA = colorMid(colorA);
    void* meta = self->vt->drawRun(self, first, midA, colorA << 24, __cntlzw(first));

    void* metrics = fn_80056688(meta, lbl_1_data_29BA0);
    if (metrics != 0 && fn_8005A5AC(metrics, lbl_80233850) != 0) {
    } else {
        metrics = 0;
    }
    void* glyphTable = *(void**)((char*)self + ((Metrics*)metrics)->glyphTableOffset);
    if (glyphTable != 0 && fn_8005A5AC(glyphTable, lbl_802425E0) != 0) {
    } else {
        glyphTable = 0;
    }

    RenderStream pos;
    RenderStream uv;
    RenderStream col;
    fn_800D84A4(&pos);
    pos.unk00 = 0;
    pos.mode = 0;
    pos.unk08 = 0;
    pos.limit = font->maxVertices;
    fn_800D84A4(&uv);
    uv.unk00 = 0;
    uv.mode = 3;
    uv.unk08 = 0;
    uv.limit = font->maxVertices;
    fn_800D84A4(&col);
    col.unk00 = 0;
    col.mode = 2;
    col.unk08 = 0;
    col.limit = font->maxVertices;
    font->vt->begin(font, &pos, 1);
    font->vt->begin(font, &uv, 1);
    font->vt->begin(font, &col, 1);

    float penY = self->originY;
    float penX;
    if (*p != 0) {
        switch (self->alignState) {
        case 0:
            penX = lbl_1_rodata_17368;
            break;
        case 1: {
            void* strObj = fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 2);
            StrVt* svt = *(StrVt**)strObj;
            char* dup = svt->alloc(strObj, strlen(p) + 1);
            strcpy(dup, p);
            char* nl = strchr(dup, '\n');
            if (nl != 0) {
                *nl = 0;
            }
            penX = -fn_80147CD8(self, dup) * self->alignWidth;
            svt->set(strObj, dup);
            break;
        }
        case 2:
        case 3: {
            void* strObj = fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 2);
            StrVt* svt = *(StrVt**)strObj;
            char* dup = svt->alloc(strObj, strlen(p) + 1);
            strcpy(dup, p);
            char* nl = strchr(dup, '\n');
            if (nl != 0) {
                *nl = 0;
            }
            penX = (lbl_1_rodata_1736C * -fn_80147CD8(self, dup)) * self->alignWidth;
            svt->set(strObj, dup);
            break;
        }
        default:
            penX = lbl_1_rodata_17368;
            break;
        }
    } else {
        penX = lbl_1_rodata_17368;
    }

    while (*p != 0) {
        if (*p == '\n') {
            if (p[1] == 0) {
                penX = lbl_1_rodata_17368;
            } else {
                switch (self->alignState) {
                case 0:
                    penX = lbl_1_rodata_17368;
                    break;
                case 1: {
                    void* strObj = fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 2);
                    StrVt* svt = *(StrVt**)strObj;
                    char* dup = svt->alloc(strObj, strlen(p + 1) + 1);
                    strcpy(dup, p + 1);
                    char* nl = strchr(dup, '\n');
                    if (nl != 0) {
                        *nl = 0;
                    }
                    penX = -fn_80147CD8(self, dup) * self->alignWidth;
                    svt->set(strObj, dup);
                    break;
                }
                case 2:
                case 3: {
                    void* strObj = fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 2);
                    StrVt* svt = *(StrVt**)strObj;
                    char* dup = svt->alloc(strObj, strlen(p + 1) + 1);
                    strcpy(dup, p + 1);
                    char* nl = strchr(dup, '\n');
                    if (nl != 0) {
                        *nl = 0;
                    }
                    penX = (lbl_1_rodata_1736C * -fn_80147CD8(self, dup)) * self->alignWidth;
                    svt->set(strObj, dup);
                    break;
                }
                default:
                    penX = lbl_1_rodata_17368;
                    break;
                }
            }
            penY += self->lineStep * self->lineHeight;
        } else {
            u16 key = (u8)*p;
            int found = fn_80028528(glyphTable, &key, (void*)fn_1_1E4820, 0x28);
            if (found >= 0) {
                if (index + 6 > font->maxVertices) {
                    break;
                }
                Glyph* g = ((GlyphTable*)glyphTable)->glyphs + found;
                float x0 = penX + g->x;
                float y0 = penY + g->y;
                float x1 = x0 + g->width;
                float y1 = y0 + g->height;

                float vx[6] = {x0, x1, x1, x0, x0, x1};
                float vy[6] = {y0, y1, y0, y0, y1, y1};
                u8* out = pos.out + pos.stride * index;
                for (int k = 0; k < 6; k++) {
                    ((float*)out)[0] = vx[k];
                    ((float*)out)[1] = vy[k];
                    ((float*)out)[2] = lbl_1_rodata_17368;
                    if (noColor) {
                        fn_800A8D9C(mode, out, out, 1);
                    }
                    out += pos.stride;
                }

                float uu[6] = {g->u0, g->u1, g->u1, g->u0, g->u0, g->u1};
                float vv[6] = {g->v0, g->v1, g->v0, g->v0, g->v1, g->v1};
                u8* out2 = uv.out + uv.stride * index;
                for (int k = 0; k < 6; k++) {
                    ((float*)out2)[0] = uu[k];
                    ((float*)out2)[1] = vv[k];
                    out2 += uv.stride;
                }

                u8* out3 = col.out + col.stride * index;
                for (int k = 0; k < 6; k++) {
                    *(u32*)out3 = (k & 1) ? colA : colB;
                    out3 += col.stride;
                }

                penX += g->advance;
                index += 6;
            }
        }
        p++;
    }

    font->vt->end(font, &col, 2);
    font->vt->end(font, &uv, 2);
    font->vt->end(font, &pos, 2);
}
