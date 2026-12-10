// Engine unit .text 0x80096E7C..0x80097294: attribute registration with a
// 4x4 identity default, a path basename helper, a name/field formatter and its
// parser (4 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igMetaObject* lbl_80239670;
extern char lbl_80203018[];
extern char lbl_802030D0[];
extern char lbl_802030DC[];
extern igF32 lbl_801E6F68;
extern igF32 lbl_801E6F6C;
extern void* lbl_802334E4;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_800A9634(void* self, const igF32* m);
void fn_80096BB8();

void* fn_8009768C(void* self, igS32 index);

igS32 sprintf(char* buf, const char* fmt, ...);
igS32 sscanf(const char* str, const char* fmt, ...);
igS32 strcmp(const char* a, const char* b);
char* strcpy(char* dst, const char* src);
unsigned long strlen(const char* s);
}

/* Image handle returned by fn_8009768C: refcount at +4, path at +0x58. */
struct Img {
    void* vt;
    igU32 refCount;
    igU8 _08[0x50];
    void* p58;
};

/* Object whose words the formatter prints and the parser compares. */
struct Src {
    igU8 _00[0x10];
    igS32 w10;
    igS32 w14;
    igS32 w18;
    igS32 w1C;
    igS32 w20;
    igS32 _24;
    igS32 w28;
    igS32 w2C;
    igU8 _30[4];
    igU8 b34;
};

typedef void* (*FnB4)(void*, igS32);

extern "C" void fn_80096E7C() {
    igMetaObject* meta = lbl_80239670;
    char* const base = lbl_80203018;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 2);
    void* field = fn_80056674(meta, n);

    igF32 one = lbl_801E6F68;
    igF32 zero = lbl_801E6F6C;
    igVec4f v;
    v.y = zero;
    v.x = one;
    v.z = zero;
    v.w = zero;

    igMatrix44f m;
    m.m[0][0] = one;
    m.m[0][1] = zero;
    m.m[0][2] = zero;
    m.m[0][3] = zero;
    m.m[1][0] = zero;
    m.m[1][1] = one;
    m.m[1][2] = zero;
    m.m[1][3] = zero;
    m.m[2][0] = zero;
    m.m[2][1] = zero;
    m.m[2][2] = one;
    m.m[2][3] = zero;
    m.m[3][0] = zero;
    m.m[3][1] = zero;
    m.m[3][2] = zero;
    m.m[3][3] = one;

    fn_800A9634(field, m.m[0]);

    field = fn_80056674(meta, n + 1);
    *(void**)((char*)field + 0x30) = (void*)fn_80096BB8;
    fn_80056738(meta, base + 0x28, base + 0x30, base + 0x38, n);
}

#pragma auto_inline off
extern "C" char* fn_80096F84(char* path) {
    if (!path)
        return 0;
    char* p = path + strlen(path);
    igS32 count = p - path;
    if (p > path) {
        for (igS32 i = count; i > 0; i--) {
            igS8 c = *(igS8*)(p - 1);
            if (c == '\\' || c == '/')
                break;
            p--;
        }
    }
    return p;
}
#pragma auto_inline on

extern "C" void* fn_80096FF0(Src* self, void* arg1, void* arg2) {
    if (!arg2)
        arg2 = lbl_802334E4;
    Img* img = (Img*)fn_8009768C(self, 0);
    if (img)
        img->refCount++;
    const char* name = lbl_802030D0;
    if (img && img->p58)
        name = fn_80096F84((char*)img->p58);
    char buf[0x2000];
    sprintf(buf, lbl_802030DC, name, self->w10, self->w14, self->w18,
            self->w1C, self->w20, self->w28, self->w2C, self->b34);
    void* result = ((FnB4)VT(arg2)[0xB4 / 4])(arg2, strlen(buf) + 1);
    strcpy((char*)result, buf);
    if (img) {
        img->refCount--;
        if ((img->refCount & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)img);
    }
    return result;
}

extern "C" igS32 fn_8009711C(Src* self, const char* text) {
    char str[0x2000];
    igS32 a, b, c, d, e, f, g, h, i;
    if (sscanf(text, lbl_802030DC, &str, &a, &b, &c, &d, &e, &f, &g, &h) != 9)
        return 0;
    const char* name = lbl_802030D0;
    if (fn_8009768C(self, 0) && ((Img*)fn_8009768C(self, 0))->p58)
        name = fn_80096F84((char*)((Img*)fn_8009768C(self, 0))->p58);
    return strcmp(str, name) == 0 && a == self->w10 && b == self->w14
        && c == self->w18 && d == self->w1C && e == self->w20
        && f == self->w28 && g == self->w2C && h == self->b34;
}
