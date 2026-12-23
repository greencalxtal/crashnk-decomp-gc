// main_rel unit .text 0x1B0EBC-0x1B1714
// Front-end movie/texture set-up and tear-down, and a second widget loader.
// Names are placeholders; offsets and call targets are retail.

typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;

extern "C" {
void* fn_1_1B8D58(u32 size);
void* fn_1_1B8D78(u32 size);
void* fn_1_1B8E40(u32 size);
void fn_1_1B8DCC(void* p);
void fn_1_1B8E20(void* p);
void fn_1_1B8EB8(void* p);
void fn_1_1A03F0(void* self, void* stream);
void* fn_1_1BA1BC(void* stream);
void fn_1_1A1D54(char* dst, const char* src, int n);
s32 fn_1_13684(const char* table);
s32 fn_1_136B8(const char* table, s32 idx, void** outTex, char** outName);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* pool, const char* text);
void* fn_80046988(s32 size);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* chunk);
void fn_80097578(void* a, void* b, s32 c);
void* fn_80097A64(void* pool);
void* fn_80098284(void* pool);
void fn_800C85F0(void* obj, char** name);
void fn_800CA3B0(void* obj);
void* fn_800CC6E4(void* pool);
void* memcpy(void*, const void*, unsigned long);
extern void* lbl_802333A8;  // string pool
extern char* lbl_1_bss_28B0;
extern char* lbl_1_bss_730;
extern char* lbl_1_bss_3AEC0;
extern void* lbl_1_bss_4CBC8;  // movie list
extern void* lbl_1_bss_4CBD8;
extern void* lbl_1_bss_4CBE8;
extern char lbl_1_bss_4C6F0[];  // +0x4D8/+0x4E8/+0x4F8 are the three globals above
extern const char lbl_1_data_24DA8[];
extern const char lbl_1_data_24E64[];
extern char lbl_1_data_24EB0[];  // list vtable
extern char lbl_1_data_24EC0[];  // list base vtable
}

#define P(p, o) (*(void**)((char*)(p) + (o)))
#define I(p, o) (*(s32*)((char*)(p) + (o)))
#define VT(o, off) (*(void***)(o))[(off) / 4]

typedef void (*Fn0)(void*);
typedef void (*FnI)(void*, s32);
typedef void (*FnP)(void*, void*);

static inline void release(void* o) {
    if (o != 0) {
        I(o, 4) = I(o, 4) - 1;
        if ((I(o, 4) & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

struct ObjRef {
    void* p;
    ObjRef(void* o) : p(o) {}
    ~ObjRef() { release(p); }
};

struct StrRef {
    char* p;
    StrRef(char* s) : p(s) {}
    ~StrRef() {
        if (p != 0) {
            s32* h = (s32*)(p - 8);
            if (--h[1] == 0) fn_8006BD54((void*)h[0], h);
        }
    }
};

static inline char* intern(const char* text) {
    if (text == 0) return 0;
    if (lbl_802333A8 == 0) {
        void* mem = fn_80046988(0x10);
        if (mem != 0) mem = fn_8004679C(mem);
        lbl_802333A8 = mem;
    }
    return fn_800468DC(lbl_802333A8, text);
}

#pragma auto_inline off
extern "C" void fn_1_1B0EBC(void) {
    void* pool = P(lbl_1_bss_730, 0x58);
    release(lbl_1_bss_4CBD8);
    lbl_1_bss_4CBD8 = fn_80098284(pool);

    ObjRef movie(fn_80097A64(P(lbl_1_bss_730, 0x58)));
    ObjRef image(fn_800CC6E4(P(lbl_1_bss_730, 0x58)));
    ((FnI)VT(image.p, 0x64))(image.p, 0x80);
    ((FnI)VT(image.p, 0x68))(image.p, 0x80);
    ((FnI)VT(image.p, 0x6C))(image.p, 7);
    {
        StrRef path(intern(lbl_1_data_24E64));
        fn_800C85F0(image.p, &path.p);
    }
    fn_800CA3B0(image.p);
    ((Fn0)VT(image.p, 0x70))(image.p);

    I(movie.p, 0x2C) = 0;
    I(movie.p, 0x3C) = 1;
    fn_80097578(movie.p, image.p, 0);
    ((FnI)VT(movie.p, 0x7C))(movie.p, 1);
    ((FnI)VT(movie.p, 0x80))(movie.p, 1);
    I(movie.p, 0x28) = 0;
    ((FnI)VT(movie.p, 0x74))(movie.p, 1);
    ((FnI)VT(movie.p, 0x78))(movie.p, 1);
    ((FnP)VT(lbl_1_bss_4CBD8, 0x78))(lbl_1_bss_4CBD8, movie.p);
    ((FnI)VT(lbl_1_bss_4CBD8, 0x58))(lbl_1_bss_4CBD8, 0);
}

#pragma auto_inline reset

struct Entry {
    void* obj;
    char name[0x10];
};

// Array of entries; the pool id selects the allocator.
struct EntryList {
    s32 cap;
    Entry* data;
    void* vtable;
    s32 pool;
    s32 count;
};

static inline EntryList* newList(s32 n) {
    EntryList* l = (EntryList*)fn_1_1B8D58(sizeof(EntryList));
    if (l != 0) {
        l->vtable = lbl_1_data_24EC0;
        l->cap = n;
        l->pool = 1;
        switch (l->pool) {
            case 0: l->data = (Entry*)fn_1_1B8D78(n * sizeof(Entry)); break;
            case 1: l->data = (Entry*)fn_1_1B8D58(n * sizeof(Entry)); break;
            case 2: l->data = (Entry*)fn_1_1B8E40(n * sizeof(Entry)); break;
        }
        l->vtable = lbl_1_data_24EB0;
        l->count = 0;
    }
    return l;
}

extern "C" s32 fn_1_1B1168(void) {
    const char* table = 0;
    switch (I(lbl_1_bss_28B0, 0x60)) {
        case 10: table = lbl_1_data_24DA8 + 0xC8; break;
        case 2:
            table = lbl_1_data_24DA8 + 0xD8;
            fn_1_1B0EBC();
            break;
        case 6: table = lbl_1_data_24DA8 + 0xE8; break;
    }
    s32 n = fn_1_13684(table);
    if (n > 0) lbl_1_bss_4CBC8 = newList(n);
    for (s32 i = 0; i < n; i++) {
        void* tex;
        char* name;
        Entry entry;
        fn_1_136B8(table, i, &tex, &name);
        ((FnI)VT(tex, 0x7C))(tex, 1);
        ((FnI)VT(tex, 0x80))(tex, 1);
        void* obj = fn_80098284(P(lbl_1_bss_730, 0x58));
        ((FnP)VT(obj, 0x78))(obj, tex);
        ((FnI)VT(obj, 0x58))(obj, 0);
        entry.obj = obj;
        fn_1_1A1D54(entry.name, name, 0x10);
        EntryList* list = (EntryList*)lbl_1_bss_4CBC8;
        ((FnP)((void**)list->vtable)[0xC / 4])(list, &entry);
    }
    if (lbl_1_bss_3AEC0 != 0 && P(lbl_1_bss_3AEC0, 0x338) != 0) {
        void* pool = P(lbl_1_bss_730, 0x58);
        release(lbl_1_bss_4CBE8);
        lbl_1_bss_4CBE8 = fn_80098284(pool);
        ((FnP)VT(lbl_1_bss_4CBE8, 0x78))(lbl_1_bss_4CBE8, P(P(lbl_1_bss_3AEC0, 0x338), 0xC));
        ((FnI)VT(lbl_1_bss_4CBE8, 0x58))(lbl_1_bss_4CBE8, 0);
    }
    return 1;
}

static inline void destroyList(EntryList* l) {
    l->vtable = lbl_1_data_24EB0;
    l->vtable = lbl_1_data_24EC0;
    if (l->data != 0) {
        switch (l->pool) {
            case 0: fn_1_1B8DCC(l->data); break;
            case 1: fn_1_1B8E20(l->data); break;
            case 2: fn_1_1B8EB8(l->data); break;
        }
        l->data = 0;
    }
    l->cap = 0;
}

extern "C" void fn_1_1B1420(void) {
    char* g = lbl_1_bss_4C6F0;
    EntryList* l = (EntryList*)P(g, 0x4D8);
    if (l != 0) {
        for (s32 i = 0; i < l->count; i++) {
            void* obj = l->data[i].obj;
            I(obj, 4) = I(obj, 4) - 1;
            if ((I(obj, 4) & 0x7FFFFF) == 0) fn_800590E4(obj);
        }
        l = (EntryList*)P(g, 0x4D8);
        if (l != 0) {
            destroyList(l);
            fn_1_1B8E20(l);
        }
        P(g, 0x4D8) = 0;
    }
    release(P(g, 0x4F8));
    P(g, 0x4F8) = 0;
    release(P(g, 0x4E8));
    P(g, 0x4E8) = 0;
}

struct Stream {
    u8 pad[0xC];
    u8* cur;
};

struct Widget {
    u8 pad0[0x1C];
    s32 hasValue;  // 0x1C
    s32 value;     // 0x20
    u8 rectA[0x10];
    u8 rectB[0x10];
    void* name;  // 0x44
    bool flag;   // 0x48
    u8 pad49[3];
    s32 hasAlt;  // 0x4C
    s32 alt;     // 0x50
    void* altName;  // 0x54
};

static inline void readBytes(Stream* s, void* dst, u32 n) {
    memcpy(dst, s->cur, n);
    s->cur += n;
}

extern "C" void fn_1_1B1594(Widget* self, Stream* s) {
    s32 flag;
    fn_1_1A03F0(self, s);
    self->name = fn_1_1BA1BC(s);
    readBytes(s, self->rectA, 0x10);
    readBytes(s, self->rectB, 0x10);
    readBytes(s, &self->hasValue, 4);
    if (self->hasValue != 0) {
        readBytes(s, &self->value, 4);
    } else {
        readBytes(s, &self->value, 4);
    }
    readBytes(s, &flag, 4);
    self->flag = flag == 1;
    readBytes(s, &self->hasAlt, 4);
    if (self->hasAlt != 0) {
        readBytes(s, &self->alt, 4);
    } else {
        readBytes(s, &self->alt, 4);
    }
    self->altName = fn_1_1BA1BC(s);
}
