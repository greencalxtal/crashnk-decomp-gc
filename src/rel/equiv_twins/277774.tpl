//@ group: fn_1_277774
//@ reference: fn_1_277774
// 396 B, 2 copies. Vector reserve for 0x18-byte elements (capacity 0, size 4,
// begin 8, maximum 0xAAAAAAA): returns at once when n fits the capacity,
// builds the length_error message and calls the throw helper otherwise,
// allocates n*0x18 with fn_1_236CD0(n*24, 0xE), copies the live elements into
// it while counting, swaps the three vector words with the temporary (unless
// it is the vector itself) and destroys the temporary with fn_1_275A64(tmp, -1).
// The temporary's +0x2C word receives a stack address inside the copy loop, as
// in retail; nothing in this function reads it back.
#include "rel/twins.h"

extern "C" unsigned long strlen(const char*);
extern "C" char* strcpy(char*, const char*);

struct Eq277774Elem {
    u32 w[6];       // 0x18
};

struct Eq277774Vec {
    u32 cap;        // 0x00
    u32 size;       // 0x04
    Eq277774Elem* begin;  // 0x08
    u8 padC[0x20];
    u32 f2C;        // 0x2C
};

struct Eq277774Guard {
    void* vt;       // 0x00
    char* str;      // 0x04
};

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern void* ${s4}(u32 size);
extern void ${s5}(char** str, void* buf);
extern char ${s6};
extern char ${s7};
extern void ${s8}(void*);
extern void ${s9}(char* msg, Eq277774Guard* g, void (*dtor)(void*));
extern void* ${s10}(u32 size, int align);
extern void ${s11}(Eq277774Vec* v, int flag);
}

extern "C" void ${name}(Eq277774Vec* self, u32 n) {
    if (n <= self->cap) {
        return;
    }
    if (n > 0x0AAAAAAA) {
        Eq277774Guard g;
        g.vt = &${s1};
        g.vt = &${s2};
        u32 len = (u32)strlen(&${s3});
        char* buf = (char*)${s4}(len + 1);
        ${s5}(&g.str, buf);
        strcpy(g.str, &${s3});
        g.vt = &${s6};
        ${s9}(&${s7}, &g, ${s8});
    }
    u32 stackAlloc;
    Eq277774Elem* nb = (Eq277774Elem*)${s10}(n * 0x18, 0xE);
    Eq277774Vec tmp;
    tmp.cap = n;
    tmp.size = 0;
    tmp.begin = nb;
    Eq277774Elem* src = self->begin;
    Eq277774Elem* end = src + self->size;
    while (src < end) {
        if (nb != 0) {
            tmp.f2C = (u32)&stackAlloc;
            *nb = *src;
        }
        src++;
        nb++;
        tmp.size++;
    }
    if (&tmp != self) {
        u32 t = tmp.cap;
        tmp.cap = self->cap;
        self->cap = t;
        Eq277774Elem* p = tmp.begin;
        tmp.begin = self->begin;
        self->begin = p;
        t = tmp.size;
        tmp.size = self->size;
        self->size = t;
    }
    ${s11}(&tmp, -1);
}
