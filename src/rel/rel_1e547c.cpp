// REL unit .text 0x1E547C..0x1E5598: returns a pooled copy of `text` with every
// occurrence of `escape` replaced by the single character `with`, or 0 when
// there is none. `count` receives the number of replacements.
typedef unsigned long size_t;

extern "C" {
void* fn_1_136A10(void* driver, int index);
char* strstr(const char* s, const char* sub);
size_t strlen(const char* s);
void* memcpy(void* dst, const void* src, size_t n);
extern void* lbl_1_bss_730;
}

class Pool {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual char* alloc(int size);  // +0x1C
};

extern "C" char* fn_1_1E547C(const char* text, const char* escape, char with, int* count) {
    *count = 0;
    if (!strstr(text, escape)) return 0;
    Pool* pool = (Pool*)fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 2);
    char* buf = pool->alloc(strlen(text) + 1);
    const char* src = text;
    char* dst = buf;
    for (;;) {
        char* hit = strstr(src, escape);
        if (!hit) {
            memcpy(dst, src, strlen(src) + 1);
            return buf;
        }
        int n = hit - src;
        memcpy(dst, src, n);
        dst += n;
        *dst++ = with;
        src = n + (strlen(escape) + src);
        (*count)++;
    }
}
