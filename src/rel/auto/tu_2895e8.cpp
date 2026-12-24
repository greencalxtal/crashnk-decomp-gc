// main_rel unit .text 0x2895E8-0x28A590
// Havok physics array helpers on 8-byte elements (word 0 = payload, word 1 =
// sort key) and 16-byte elements (word 0 + a 12-byte sub-vector at +4):
// three-element sort, selection sort, erase, insert and the 16-byte erase.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Elem8 {
    u32 w0;
    s32 key;
};

struct Elem8f {
    u32 w0;
    f32 key;
};

struct Vec8 {
    u32 cap;
    u32 size;
    Elem8f* begin;
};

struct Elem16 {
    u32 w0;
    u32 subCap;
    u32 subSize;
    void* subData;
};

struct Vec16 {
    u32 cap;
    u32 size;
    Elem16* begin;
};

struct Guard {
    void* vt;
    char* str;
};

extern "C" {
extern char lbl_1_data_35558[];
extern char lbl_1_data_35568[];
extern char lbl_1_data_35578[];
extern char lbl_1_rodata_1ADC4[];
extern char lbl_1_rodata_1ADE0[];
void fn_1_236D24(void* p);
void fn_1_247F74(void* p);
void fn_1_247F78(void* p);
void* fn_1_28A67C(void* dest, void* src);
void* fn_1_236CD0(u32 size, int align);
void* fn_80006D70(u32 size);
void fn_1_258AA8(char** str, void* buf);
void fn_800081C4(char* msg, Guard* g, void* dtor);
void fn_1_2588C4(void* p);
void fn_1_289490(void* self, s32 zero);
void fn_1_2894F0(void* self, s32 zero);
void fn_1_278570(void* out, void* in);
unsigned long strlen(const char*);
char* strcpy(char*, const char*);
}

static void swap8(Elem8* a, Elem8* b) {
    Elem8 t = *a;
    *a = *b;
    *b = t;
}

// Median-of-three style sort of a, b, c by key (signed).
extern "C" void fn_1_2895E8(Elem8* a, Elem8* b, Elem8* c) {
    s32 ka = a->key;
    s32 kb = b->key;
    s32 kc = c->key;
    bool r8 = kc >= ka;
    bool r6 = kb >= kc;
    if (r8 && r6) return;
    if (!r8 && !r6) {
        swap8(a, b);
        return;
    }
    if (kb < ka) swap8(a, b);
    if (r8) {
        swap8(b, c);
    } else {
        swap8(a, c);
    }
}

// Selection sort of [first, last) by signed key.
extern "C" void fn_1_289A70(Elem8* first, Elem8* last) {
    if (first == last) return;
    Elem8* lastMinus1 = last - 1;
    if (first >= lastMinus1) return;
    for (Elem8* i = first; i < lastMinus1; i++) {
        Elem8* min = i;
        for (Elem8* j = i + 1; j != last; j++) {
            if (j->key < min->key) min = j;
        }
        if (min != i) swap8(i, min);
    }
}

// vector::erase(first, last) on 8-byte elements: move the tail down,
// shrink the size. The per-element destructors are empty.
extern "C" Elem8f* fn_1_289AFC(Vec8* v, Elem8f* pos, Elem8f* last) {
    if (pos == last) return pos;
    Elem8f* end = v->begin + v->size;
    s32 nAfter = (s32)((u8*)end - (u8*)last) / 8;
    if (nAfter != 0) {
        Elem8f* s = last;
        Elem8f* d = pos;
        for (; s < end; s++, d++) {
            d->w0 = s->w0;
            d->key = s->key;
        }
    }
    v->size -= (u32)((s32)((u8*)last - (u8*)pos) / 8);
    return pos;
}

// vector::erase(pos, last) on 16-byte elements. Each moved element assigns
// its sub-vector (fn_1_28A67C) and takes the new data pointer from it; the
// tail is then destroyed (sub-vector dtor, free its data).
extern "C" Elem16* fn_1_28A018(Vec16* v, Elem16* pos, Elem16* last) {
    if (pos == last) return pos;
    Elem16* end = v->begin + v->size;
    s32 count = (s32)((u8*)end - (u8*)last) / 16;
    if (count != 0) {
        Elem16* d = pos;
        for (Elem16* s = last; s < end; s++, d++) {
            fn_1_28A67C(&d->subCap, &s->subCap);
            d->w0 = (u32)d->subData;
        }
    }
    for (Elem16* e = pos + count; e < end; e++) {
        if (e != 0 && e->subData != 0) {
            fn_1_247F78(&e->subCap);
            void* p = e->subData;
            fn_1_247F74(&e->subCap);
            fn_1_236D24(p);
        }
    }
    v->size -= (u32)((s32)((u8*)last - (u8*)pos) / 16);
    return pos;
}

// Element copy: the plain copy loops write both words, the guarded ones skip
// a null destination (the retail stw/lfs pairs, no fp conversion).
static void cp8(Elem8f* d, const Elem8f* s) {
    d->w0 = s->w0;
    d->key = s->key;
}

static void cp8g(Elem8f* d, const Elem8f* s) {
    if (d != 0) cp8(d, s);
}

// vector::insert(pos, n, value) on 8-byte elements: throws length_error
// when size+n would pass 0x1FFFFFFF, reallocates when size+n exceeds the
// capacity (doubling, capped), otherwise moves the tail, fills n copies.
extern "C" void fn_1_289C4C(Vec8* self, Elem8f* pos, u32 n, Elem8f* value) {
    if (n == 0) return;
    if (n > 0x1FFFFFFF || self->size > 0x1FFFFFFF - n) {
        Guard g;
        g.vt = lbl_1_data_35578;
        g.vt = lbl_1_data_35568;
        u32 len = (u32)strlen(lbl_1_rodata_1ADC4);
        char* buf = (char*)fn_80006D70(len + 1);
        fn_1_258AA8(&g.str, buf);
        strcpy(g.str, lbl_1_rodata_1ADC4);
        g.vt = lbl_1_data_35558;
        fn_800081C4(lbl_1_rodata_1ADE0, &g, (void*)fn_1_2588C4);
    }
    if (self->size + n > self->cap) {
        Vec8 tmp;
        tmp.cap = 0;
        tmp.size = 0;
        tmp.begin = 0;
        u32 newcap = self->cap != 0 ? self->cap : 1;
        while (self->size + n > newcap) {
            if (newcap >= 0x0FFFFFFF) newcap = 0x1FFFFFFF;
            else newcap *= 2;
        }
        tmp.begin = (Elem8f*)fn_1_236CD0(newcap * 8, 0xE);
        tmp.cap = newcap;
        Elem8f* end = self->begin + self->size;
        Elem8f* dst = tmp.begin;
        Elem8f* src = self->begin;
        for (; src < pos; src++, dst++) {
            cp8g(dst, src);
            tmp.size++;
        }
        for (u32 k = n; k != 0; k--) {
            cp8g(dst, value);
            tmp.size++;
            dst++;
        }
        for (; src < end; src++, dst++) {
            cp8g(dst, src);
            tmp.size++;
        }
        u32 c = self->cap;
        u32 s = self->size;
        Elem8f* b = self->begin;
        self->cap = tmp.cap;
        self->size = tmp.size;
        self->begin = tmp.begin;
        tmp.cap = c;
        tmp.size = s;
        tmp.begin = b;
        fn_1_289490(&tmp, -1);
        return;
    }
    Elem8f* end = self->begin + self->size;
    u32 after = (u32)((s32)((u8*)end - (u8*)pos) / 8);
    if (n > after) {
        // Tail moves past end, then the rest of [pos, end) follows, then the
        // gap at pos is filled with the first 'after' copies of value.
        Elem8f* dst = end;
        while (n > after) {
            cp8g(dst, value);
            self->size++;
            dst++;
            n--;
        }
        for (Elem8f* src = pos; src < end; src++, dst++) {
            cp8g(dst, src);
            self->size++;
        }
        for (u32 k = n; k != 0; k--) {
            cp8(pos, value);
            pos++;
        }
    } else {
        Elem8f* dst = end;
        for (Elem8f* src = end - n; src < end; src++, dst++) {
            cp8g(dst, src);
            self->size++;
        }
        Elem8f* shiftEnd = pos + (after - n);
        Elem8f* val = value;
        if (pos + n <= value && value < end) val = value + n;
        Elem8f* d2 = end;
        while (shiftEnd > pos) {
            shiftEnd--;
            d2--;
            cp8(d2, shiftEnd);
        }
        for (u32 k = n; k != 0; k--) {
            cp8(pos, val);
            pos++;
        }
    }
}

// Sub-vector element copies of the 16-byte insert: fn_1_278570 for the
// pointer-vector copies, fn_1_28A67C for the backward shift and the fill.
static void cp16_278(Elem16* d, const Elem16* s) {
    fn_1_278570(&d->subCap, (void*)&s->subCap);
    d->w0 = (u32)d->subData;
}

static void cp16_28A(Elem16* d, const Elem16* s) {
    fn_1_28A67C(&d->subCap, (void*)&s->subCap);
    d->w0 = (u32)d->subData;
}

static void cp16_278g(Elem16* d, const Elem16* s) {
    if (d != 0) cp16_278(d, s);
}

// vector::insert(pos, n, value) on 16-byte elements: same shape as
// fn_1_289C4C, with 0x0FFFFFFF as the size limit and sub-vector copies.
extern "C" void fn_1_28A12C(Vec16* self, Elem16* pos, u32 n, Elem16* value) {
    if (n == 0) return;
    if (n > 0x0FFFFFFF || self->size > 0x0FFFFFFF - n) {
        Guard g;
        g.vt = lbl_1_data_35578;
        g.vt = lbl_1_data_35568;
        u32 len = (u32)strlen(lbl_1_rodata_1ADC4);
        char* buf = (char*)fn_80006D70(len + 1);
        fn_1_258AA8(&g.str, buf);
        strcpy(g.str, lbl_1_rodata_1ADC4);
        g.vt = lbl_1_data_35558;
        fn_800081C4(lbl_1_rodata_1ADE0, &g, (void*)fn_1_2588C4);
    }
    if (self->size + n > self->cap) {
        Vec16 tmp;
        tmp.cap = 0;
        tmp.size = 0;
        tmp.begin = 0;
        u32 newcap = self->cap != 0 ? self->cap : 1;
        while (self->size + n > newcap) {
            if (newcap >= 0x07FFFFFF) newcap = 0x0FFFFFFF;
            else newcap *= 2;
        }
        tmp.begin = (Elem16*)fn_1_236CD0(newcap * 16, 0xE);
        tmp.cap = newcap;
        Elem16* end = self->begin + self->size;
        Elem16* dst = tmp.begin;
        Elem16* src = self->begin;
        for (; src < pos; src++, dst++) {
            cp16_278g(dst, src);
            tmp.size++;
        }
        for (u32 k = n; k != 0; k--) {
            cp16_278g(dst, value);
            tmp.size++;
            dst++;
        }
        for (; src < end; src++, dst++) {
            cp16_278g(dst, src);
            tmp.size++;
        }
        u32 c = self->cap;
        u32 sz = self->size;
        Elem16* b = self->begin;
        self->cap = tmp.cap;
        self->size = tmp.size;
        self->begin = tmp.begin;
        tmp.cap = c;
        tmp.size = sz;
        tmp.begin = b;
        fn_1_2894F0(&tmp, -1);
        return;
    }
    Elem16* end = self->begin + self->size;
    u32 after = (u32)((s32)((u8*)end - (u8*)pos) / 16);
    if (n > after) {
        Elem16* dst = end;
        while (n > after) {
            if (dst != 0) cp16_278(dst, value);
            self->size++;
            dst++;
            n--;
        }
        for (Elem16* src = pos; src < end; src++, dst++) {
            cp16_278g(dst, src);
            self->size++;
        }
        for (u32 k = n; k != 0; k--) {
            cp16_28A(pos, value);
            pos++;
        }
    } else {
        Elem16* dst = end;
        for (Elem16* src = end - n; src < end; src++, dst++) {
            cp16_278g(dst, src);
            self->size++;
        }
        Elem16* shift = pos + (after - n);
        const Elem16* val = value;
        if (pos + n <= value && value < end) val = value + n;
        dst = end;
        while (shift > pos) {
            shift--;
            dst--;
            cp16_28A(dst, shift);
        }
        for (u32 k = n; k != 0; k--) {
            cp16_28A(pos, val);
            pos++;
        }
    }
}

struct PivotHolder {
    u32 w0;
    Elem8* pivot;
};

// Hoare-style partition of [first, last) around the pivot element held at
// ph->pivot (signed keys). Written as the retail branch structure: the
// compares are the signed key tests, the labels follow the retail paths.
extern "C" Elem8* fn_1_2896C8(Elem8* first, Elem8* last, PivotHolder* ph) {
    if (first == last) return first;
    Elem8* P = ph->pivot;
    Elem8* L = last - 1;
    s32 kp = P->key;
    bool A = kp > first->key;
    bool G = L->key >= kp;
    Elem8* i = first;
    if (A && G) {
        i = first + 1;
        goto LOOP;
    }
    if (!G) goto L7A4;
    if (first == L) return first;
L780:
    L--;
    if (i == L) goto L798;
    if (L->key >= kp) goto L780;
L798:
    if (i != L) goto L7DC;
    return i;
L7A4:
    if (!A) goto L7DC;
    i = first + 1;
    {
        Elem8* lim = L + 1;
        while (i != lim && i->key < kp) i++;
        if (i == lim) return i;
    }
L7DC:
    {
        Elem8* f = i;
        swap8(f, L);
        i = f + 1;
    }
LOOP:
    while (i->key < kp) i++;
    do {
        L--;
    } while (L->key >= kp);
    if (i >= L) return i;
    swap8(i, L);
    i++;
    goto LOOP;
}

// Partition variant of fn_1_2896C8 for the case that the first key is above
// the pivot (or the last key is): the same retail branch structure, with the
// signed key tests written out. Returns the split point.
extern "C" Elem8* fn_1_289860(Elem8* first, Elem8* last, PivotHolder* ph) {
    if (first == last) return first;
    Elem8* P = ph->pivot;
    Elem8* L = last - 1;
    s32 kp = P->key;
    bool A = first->key > kp;
    bool NA = !A;
    bool B = L->key > kp;
    Elem8* i = first;
    Elem8* j;
    if (NA && B) {
        j = L;
        i = first + 1;
        goto LOOP;
    }
    if (!B) goto L980;
    if (first == L) return first;
    for (;;) {
        L--;
        if (i == L) break;
        if (!(L->key > kp)) break;
    }
    if (i != L) goto L9C8;
    return i;
L980:
    if (!NA) goto L9C8;
    i = first + 1;
    {
        Elem8* lim = L + 1;
        while (i != lim && i->key <= kp) i++;
        if (i == lim) return i;
    }
L9C8:
    swap8(i, L);
    j = L;
    i = i + 1;
LOOP:
    while (i->key <= kp) i++;
    do {
        j--;
    } while (j->key > kp);
    if (i >= j) return i;
    swap8(i, j);
    i++;
    goto LOOP;
}
