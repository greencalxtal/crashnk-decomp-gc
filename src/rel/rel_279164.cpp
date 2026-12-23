// REL unit .text 0x279164..0x27A2F4 (from auto/tu_279164):
// two vector instantiations (0x34-byte and 0x18-byte elements) plus the
// 0x60-element list helpers they use: ctor-from-range, erase range,
// move/uninitialized_copy, insert with growth, reverse move, deep element
// copy (the nested 0x60-element list at +0x24 of a 0x34 element, or at +0 of
// a 0x18 element) and the red-black tree node insert at the end.
// Field model (shared with rel_277200/rel_277900/rel_27a8dc): a list is
// {+0 capacity, +4 count, +8 data}; a 0x34 element keeps a nested list at
// +0x24 (count +0x28, data +0x2C) and a word at +0x30; a 0x18 element keeps
// the nested list at +0, a byte at +0xC, a float at +0x10 and a word at +0x14.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Vec {
    u32 cap;
    u32 size;
    char* data;
};

struct Guard {
    void* vt;
    char* str;
};

extern char lbl_1_data_35558[];
extern char lbl_1_data_35568[];
extern char lbl_1_data_35578[];
extern char lbl_1_rodata_1AA38[];
extern char lbl_1_rodata_1AA70[];
extern char lbl_1_rodata_1AA8C[];
extern char lbl_1_rodata_1AAC0[];

extern "C" {
void* fn_1_236CD0(u32 size, int align);
void fn_1_236D24(void* ptr);
void fn_1_258AA8(char** str, void* buf);
void fn_1_2588C4(void*);
void fn_1_27329C(void* vec);
void fn_1_2759A4(void* obj, int n);
void fn_1_275A04(void* obj, int n);
void fn_1_275AC4(void* obj, int n);
void fn_1_27A8DC(void* vec, void* begin, void* end);
void fn_1_27AAC8(void* vec, void* begin, void* end);
void fn_1_23B41C(void* node, void* tree);
void* fn_80006D70(u32 size);
void fn_800081C4(char* msg, Guard* g, void* dtor);
}
extern "C" unsigned long strlen(const char*);
extern "C" char* strcpy(char*, const char*);

extern "C" char* fn_1_2793D4(char* src, char* end, char* dst);
extern "C" char* fn_1_27988C(char* src, char* last, char* dstEnd);
extern "C" void fn_1_279964(Vec* v, char* dst, char* src);
extern "C" char* fn_1_2799C0(char* dst, char* src);
extern "C" char* fn_1_279A04(char* dst, char* src);
extern "C" char* fn_1_279BA0(char* src, char* end, char* dst);
extern "C" char* fn_1_279FE0(char* src, char* last, char* dstEnd);
extern "C" char* fn_1_27A0E0(char* dst, char* src);
extern "C" char* fn_1_27A124(char* dst, char* src);

static void lengthError(char* msg) {
    Guard g;
    char* buf;
    g.vt = lbl_1_data_35578;
    g.vt = lbl_1_data_35568;
    buf = (char*)fn_80006D70((u32)strlen(msg) + 1);
    fn_1_258AA8(&g.str, buf);
    strcpy(g.str, msg);
    g.vt = lbl_1_data_35558;
    fn_800081C4(lbl_1_rodata_1AA38, &g, (void*)fn_1_2588C4);
}

// ---- 0x34-element vector -------------------------------------------------

static void destroy34(char* p) {
    if (p + 0x24 != 0) {
        fn_1_2759A4(p + 0x24, 0);
    }
}

// copy one element: 9 words, deep-assign the nested list, then +0x30
static void move34(char* dst, char* src) {
    s32 i;
    for (i = 0; i < 9; i++) {
        *(u32*)(dst + i * 4) = *(u32*)(src + i * 4);
    }
    if (dst + 0x24 != src + 0x24) {
        fn_1_27AAC8(dst + 0x24, *(char**)(src + 0x2C),
                    *(char**)(src + 0x2C) + *(u32*)(src + 0x28) * 0x60);
    }
    *(u32*)(dst + 0x30) = *(u32*)(src + 0x30);
}

// construct one element at dst from src
static char* construct34(char* dst, char* src) {
    s32 i;
    for (i = 0; i < 9; i++) {
        *(u32*)(dst + i * 4) = *(u32*)(src + i * 4);
    }
    *(u32*)(dst + 0x24) = 0;
    *(u32*)(dst + 0x28) = 0;
    *(u32*)(dst + 0x2C) = 0;
    fn_1_27A8DC(dst + 0x24, *(char**)(src + 0x2C),
                *(char**)(src + 0x2C) + *(u32*)(src + 0x28) * 0x60);
    return dst;
}

extern "C" void fn_1_279164(Vec* v, char* begin, char* end) {
    s32 n = (s32)(end - begin) >> 2;
    u32* dst;
    u32* src;
    u32 count;
    v->cap = n;
    v->size = n;
    if (v->size > 0x3FFFFFFFu) {
        lengthError(lbl_1_rodata_1AA8C);
    }
    if (v->size == 0) {
        return;
    }
    v->data = (char*)fn_1_236CD0(v->size * 4, 0xE);
    dst = (u32*)v->data;
    src = (u32*)begin;
    count = (u32)(end - begin) / 4;
    while (count != 0) {
        *dst = *src;
        dst++;
        src++;
        count--;
    }
}

extern "C" char* fn_1_2792E0(Vec* v, char* first, char* last) {
    char* end;
    s32 n;
    char* p;
    if (first == last) {
        return first;
    }
    end = v->data + v->size * 0x34;
    n = (s32)(end - last) / 0x34;
    if (n != 0) {
        fn_1_2793D4(last, end, first);
    }
    p = first + n * 0x34;
    while (p < end) {
        destroy34(p);
        p += 0x34;
    }
    v->size -= (u32)(last - first) / 0x34;
    return first;
}

extern "C" char* fn_1_2793D4(char* src, char* end, char* dst) {
    while (src < end) {
        move34(dst, src);
        src += 0x34;
        dst += 0x34;
    }
    return dst;
}

extern "C" void fn_1_2794AC(Vec* v, char* pos, u32 n, char* tmp) {
    char* end;
    char* d;
    char* s;
    u32 after;
    u32 k;
    if (n == 0) {
        return;
    }
    if (n > 0x4EC4EC4u || v->size > 0x4EC4EC4u - n) {
        lengthError(lbl_1_rodata_1AA70);
    }
    if (v->size + n > v->cap) {
        Vec tmpv;
        u32 newcap;
        tmpv.cap = 0;
        tmpv.size = 0;
        tmpv.data = 0;
        newcap = v->cap ? v->cap : 1;
        while (v->size + n > newcap) {
            if (newcap < 0x2762762u) {
                newcap <<= 1;
            } else {
                newcap = 0x4EC4EC4u;
            }
        }
        tmpv.data = (char*)fn_1_236CD0(newcap * 0x34, 0xE);
        tmpv.cap = newcap;
        d = tmpv.data;
        s = v->data;
        end = v->data + v->size * 0x34;
        while (s < pos) {
            construct34(d, s);
            d += 0x34;
            s += 0x34;
            tmpv.size++;
        }
        for (k = 0; k < n; k++) {
            construct34(d, tmp);
            d += 0x34;
            tmpv.size++;
        }
        while (s < end) {
            construct34(d, s);
            d += 0x34;
            s += 0x34;
            tmpv.size++;
        }
        {
            u32 c = v->cap;
            char* p = v->data;
            u32 sz = v->size;
            v->cap = tmpv.cap;
            tmpv.cap = c;
            v->data = tmpv.data;
            tmpv.data = p;
            v->size = tmpv.size;
            tmpv.size = sz;
        }
        fn_1_275A04(&tmpv, -1);
        return;
    }
    end = v->data + v->size * 0x34;
    after = (u32)(end - pos) / 0x34;
    if (n > after) {
        d = end;
        k = n;
        while (k > after) {
            construct34(d, tmp);
            d += 0x34;
            k--;
            v->size++;
        }
        s = pos;
        while (s < end) {
            construct34(d, s);
            d += 0x34;
            s += 0x34;
            v->size++;
        }
        k = after;
    } else {
        s = end - n * 0x34;
        d = end;
        while (s < end) {
            construct34(d, s);
            d += 0x34;
            s += 0x34;
            v->size++;
        }
        if ((end - (after - n) * 0x34) <= tmp && tmp < end) {
            tmp += n * 0x34;
        }
        fn_1_27988C(pos, pos + (after - n) * 0x34, end);
        k = n;
    }
    d = pos;
    while (k != 0) {
        move34(d, tmp);
        d += 0x34;
        k--;
    }
}

extern "C" char* fn_1_27988C(char* src, char* last, char* dstEnd) {
    while (last > src) {
        last -= 0x34;
        dstEnd -= 0x34;
        move34(dstEnd, last);
    }
    return dstEnd;
}

extern "C" void fn_1_279964(Vec* v, char* dst, char* src) {
    if (dst != 0) {
        fn_1_2799C0(dst, src);
    }
}

extern "C" char* fn_1_2799C0(char* dst, char* src) {
    fn_1_279A04(dst, src);
    *(u32*)(dst + 0x30) = *(u32*)(src + 0x30);
    return dst;
}

extern "C" char* fn_1_279A04(char* dst, char* src) {
    s32 i;
    for (i = 0; i < 9; i++) {
        *(u32*)(dst + i * 4) = *(u32*)(src + i * 4);
    }
    *(u32*)(dst + 0x24) = 0;
    *(u32*)(dst + 0x28) = 0;
    *(u32*)(dst + 0x2C) = 0;
    fn_1_27A8DC(dst + 0x24, *(char**)(src + 0x2C),
                *(char**)(src + 0x2C) + *(u32*)(src + 0x28) * 0x60);
    return dst;
}

// ---- 0x18-element vector -------------------------------------------------

static void destroy18(char* p) {
    fn_1_2759A4(p, 0);
}

static void move18(char* dst, char* src) {
    if (dst != src) {
        fn_1_27AAC8(dst, *(char**)(src + 8),
                    *(char**)(src + 8) + *(u32*)(src + 4) * 0x60);
    }
    *(u8*)(dst + 0xC) = *(u8*)(src + 0xC);
    *(f32*)(dst + 0x10) = *(f32*)(src + 0x10);
    *(u32*)(dst + 0x14) = *(u32*)(src + 0x14);
}

static char* construct18(char* dst, char* src) {
    *(u32*)dst = 0;
    *(u32*)(dst + 4) = 0;
    *(u32*)(dst + 8) = 0;
    fn_1_27A8DC(dst, *(char**)(src + 8),
                *(char**)(src + 8) + *(u32*)(src + 4) * 0x60);
    *(u8*)(dst + 0xC) = *(u8*)(src + 0xC);
    *(f32*)(dst + 0x10) = *(f32*)(src + 0x10);
    return dst;
}

extern "C" char* fn_1_279AB8(Vec* v, char* first, char* last) {
    char* end;
    s32 n;
    char* p;
    if (first == last) {
        return first;
    }
    end = v->data + v->size * 0x18;
    n = (s32)(end - last) / 0x18;
    if (n != 0) {
        fn_1_279BA0(last, end, first);
    }
    p = first + n * 0x18;
    while (p < end) {
        destroy18(p);
        p += 0x18;
    }
    v->size -= (u32)(last - first) / 0x18;
    return first;
}

extern "C" char* fn_1_279BA0(char* src, char* end, char* dst) {
    while (src < end) {
        move18(dst, src);
        src += 0x18;
        dst += 0x18;
    }
    return dst;
}

extern "C" void fn_1_279C44(Vec* v, char* pos, u32 n, char* tmp) {
    char* end;
    char* d;
    char* s;
    u32 after;
    u32 k;
    if (n == 0) {
        return;
    }
    if (n > 0xAAAAAAAu || v->size > 0xAAAAAAAu - n) {
        lengthError(lbl_1_rodata_1AA70);
    }
    if (v->size + n > v->cap) {
        Vec tmpv;
        u32 newcap;
        tmpv.cap = 0;
        tmpv.size = 0;
        tmpv.data = 0;
        newcap = v->cap ? v->cap : 1;
        while (v->size + n > newcap) {
            if (newcap < 0x5555555u) {
                newcap <<= 1;
            } else {
                newcap = 0xAAAAAAAu;
            }
        }
        tmpv.data = (char*)fn_1_236CD0(newcap * 0x18, 0xE);
        tmpv.cap = newcap;
        d = tmpv.data;
        s = v->data;
        end = v->data + v->size * 0x18;
        while (s < pos) {
            construct18(d, s);
            d += 0x18;
            s += 0x18;
            tmpv.size++;
        }
        for (k = 0; k < n; k++) {
            construct18(d, tmp);
            d += 0x18;
            tmpv.size++;
        }
        while (s < end) {
            construct18(d, s);
            d += 0x18;
            s += 0x18;
            tmpv.size++;
        }
        {
            u32 c = v->cap;
            char* p = v->data;
            u32 sz = v->size;
            v->cap = tmpv.cap;
            tmpv.cap = c;
            v->data = tmpv.data;
            tmpv.data = p;
            v->size = tmpv.size;
            tmpv.size = sz;
        }
        fn_1_275AC4(&tmpv, -1);
        return;
    }
    end = v->data + v->size * 0x18;
    after = (u32)(end - pos) / 0x18;
    if (n > after) {
        d = end;
        k = n;
        while (k > after) {
            construct18(d, tmp);
            d += 0x18;
            k--;
            v->size++;
        }
        s = pos;
        while (s < end) {
            construct18(d, s);
            d += 0x18;
            s += 0x18;
            v->size++;
        }
        k = after;
    } else {
        s = end - n * 0x18;
        d = end;
        while (s < end) {
            construct18(d, s);
            d += 0x18;
            s += 0x18;
            v->size++;
        }
        if ((end - (after - n) * 0x18) <= tmp && tmp < end) {
            tmp += n * 0x18;
        }
        fn_1_279FE0(pos, pos + (after - n) * 0x18, end);
        k = n;
    }
    d = pos;
    while (k != 0) {
        move18(d, tmp);
        d += 0x18;
        k--;
    }
}

extern "C" char* fn_1_279FE0(char* src, char* last, char* dstEnd) {
    while (last > src) {
        last -= 0x18;
        dstEnd -= 0x18;
        move18(dstEnd, last);
    }
    return dstEnd;
}

extern "C" void fn_1_27A084(Vec* v, char* dst, char* src) {
    if (dst != 0) {
        fn_1_27A0E0(dst, src);
    }
}

extern "C" char* fn_1_27A0E0(char* dst, char* src) {
    fn_1_27A124(dst, src);
    *(u32*)(dst + 0x14) = *(u32*)(src + 0x14);
    return dst;
}

extern "C" char* fn_1_27A124(char* dst, char* src) {
    *(u32*)dst = 0;
    *(u32*)(dst + 4) = 0;
    *(u32*)(dst + 8) = 0;
    fn_1_27A8DC(dst, *(char**)(src + 8),
                *(char**)(src + 8) + *(u32*)(src + 4) * 0x60);
    *(u8*)(dst + 0xC) = *(u8*)(src + 0xC);
    *(f32*)(dst + 0x10) = *(f32*)(src + 0x10);
    return dst;
}

// red-black tree node insert: 0x20-byte node, three payload words at +0x10,
// parent link at +0 or +4 by direction, colour merged into +8 bit 0.
extern "C" char* fn_1_27A19C(Vec* tree, char* parent, u8 dir, u8 isLeftmost,
                          char* value) {
    char* node;
    if (tree->cap > 0xFFFFFFFEu) {
        lengthError(lbl_1_rodata_1AAC0);
    }
    node = (char*)fn_1_236CD0(0x20, 0xE);
    if (node + 0x10 != 0) {
        *(u32*)(node + 0x14) = *(u32*)(value + 4);
        *(u32*)(node + 0x10) = *(u32*)(value + 0);
        *(u32*)(node + 0x18) = *(u32*)(value + 8);
    }
    *(u32*)(node + 4) = 0;
    *(u32*)(node + 0) = 0;
    *(u32*)(node + 8) = (*(u32*)(node + 8) & ~1u) | ((u32)parent & 1u);
    if (dir != 0) {
        *(char**)parent = node;
    } else {
        *(char**)(parent + 4) = node;
    }
    tree->cap = tree->cap + 1;
    fn_1_23B41C(node, *(void**)((char*)tree + 4));
    if (isLeftmost != 0) {
        *(char**)((char*)tree + 0xC) = node;
    }
    return node;
}
