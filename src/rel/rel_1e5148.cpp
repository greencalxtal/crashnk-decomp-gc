// REL unit .text 0x1E5148..0x1E5264: measures a text block for the glyph
// emitter. Literal "\n" sequences are turned into line breaks first; the width
// is that of the widest line terminated by a break (the text after the last
// one is not measured), the height grows by one line step per break.
extern "C" {
char* fn_1_1E547C(const char* text, const char* escape, char with, int* count);
float fn_80147CD8(void* self, const char* text);
void* fn_1_136A10(void* driver, int index);
char* strchr(const char* s, int c);
extern void* lbl_1_bss_730;
extern char lbl_1_data_29BB4[];  // "\\n"
extern float lbl_1_rodata_17368;  // 0.0
}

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
    virtual void release(void* p);  // +0x2C
};

struct Self {
    unsigned char pad00[0xC];
    float lineHeight;  // +0x0C
    unsigned char pad10[0x14];
    float lineStep;  // +0x24
};

extern "C" void fn_1_1E5148(Self* self, const char* text, float* width, float* height) {
    int count;
    char* buf = fn_1_1E547C(text, lbl_1_data_29BB4, '\n', &count);
    *height = self->lineHeight;
    if (!buf) {
        *width = fn_80147CD8(self, text);
        return;
    }
    char* line = strchr(buf, '\n');
    char* start = buf;
    *width = lbl_1_rodata_17368;
    do {
        *line = 0;
        float w = fn_80147CD8(self, start);
        if (*width < w) *width = w;
        start = line + 1;
        *line = '\n';
        line = strchr(start, '\n');
        *height = self->lineStep * self->lineHeight + *height;
    } while (line);
    ((Pool*)fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 2))->release(buf);
}
