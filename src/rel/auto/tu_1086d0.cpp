// REL unit .text 0x1086D0..0x108C88 (game audio): the voice cache pool
// (allocate, free, find and fill entries), the sound-part setup and the
// object setup at 0x108B30.
//
// Names are local placeholders; offsets, calls and arguments are from retail.
// Virtual calls go through the vptr at object+4 (slot offset as in retail).

#include "rel/sound_entry.h"

extern "C" {
void* memset(void*, int, unsigned long);
void* fn_1_136A10(void* a, s32 b);
void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
void fn_1_13A368(char* dst, const char* src, int size);
void fn_1_13A40C(void* a, void* b, s32 c);
s32 fn_1_179780(void* table, s32 row, s32 column);
Ref fn_1_213748(void* a, void* b, s32 c);
s32 fn_1_214DD0(void* registry, const char* name);
void fn_1_214A6C(void* arg0, f32 v);
s32 fn_1_3888(void* a);
void* fn_1_E56D0(void* mgr, const char* name);
void fn_1_EFAD4(void* obj, s32 flag);

extern void* lbl_1_bss_3AEC0;
extern void* lbl_1_bss_5D550;
extern void* lbl_1_bss_442F0;
extern s32 lbl_1_bss_442F8;
extern const f32 lbl_1_rodata_15E98;
extern const char lbl_1_data_15FB0[];
extern const char lbl_1_data_15ED0[];
extern const char lbl_1_data_1612C[];
extern const char lbl_1_data_13500[];
}

// One voice cache entry: 0xA8 bytes.
struct CacheEntry {
    Voice* voice;    // 0x00
    char name[0xA0]; // 0x04
    u8 flags;        // 0xA4: bit 7 = arg a, bit 6 = arg b, bit 5 = arg c
    u8 pad[3];
};

struct CachePool {
    u8 pad00[0x60];
    CacheEntry* buf; // 0x60
    s32 cap;         // 0x64
    s32 used;        // 0x68
};

extern "C" CachePool lbl_1_bss_44290;

// Object with a vptr at +4 (dispatched by slot offset as in retail).
struct SndObj {
    void* p0;       // 0x00
    void* vptr;     // 0x04
    u8 b8;          // 0x08
    u8 pad09[0x13];
    s32 s1C;        // 0x1C
    s32 s20;        // 0x20
    void* o24;      // 0x24
    void* o28;      // 0x28
    f32 f2C;        // 0x2C
    u8 pad30[0x48];
    u8 flag78;      // 0x78
};

static inline void vcall2(void* obj, s32 off, void* a) {
    void** vt = *(void***)((u8*)obj + 4);
    ((void (*)(void*, void*))vt[off / 4])(obj, a);
}

static inline void vcall3(void* obj, s32 off, void* a, void* b) {
    void** vt = *(void***)((u8*)obj + 4);
    ((void (*)(void*, void*, void*))vt[off / 4])(obj, a, b);
}

extern "C" {
void fn_1_1086D0(s32 count) {
    Heap* pool = (Heap*)fn_1_136A10(*(void**)((u8*)lbl_1_bss_730 + 0x54), 1);
    u32 size = count * 0xA8;
    void* buf = pool->alloc(size);
    lbl_1_bss_44290.buf = (CacheEntry*)buf;
    memset(buf, 0, size);
    lbl_1_bss_44290.cap = count;
    lbl_1_bss_44290.used = 0;
}

void fn_1_108750(void) {
    if (lbl_1_bss_44290.buf != 0) {
        Heap* pool = (Heap*)fn_1_136A10(*(void**)((u8*)lbl_1_bss_730 + 0x54), 1);
        pool->free(lbl_1_bss_44290.buf);
        lbl_1_bss_44290.buf = 0;
        lbl_1_bss_44290.cap = 0;
        lbl_1_bss_44290.used = 0;
    }
}

// Find a cached voice by name and flag bits; returns its voice or null.
Voice* fn_1_1087C4(const char* name, u8 a, u8 b, u8 c) {
    CacheEntry* base = (CacheEntry*)lbl_1_bss_442F0;
    if (base == 0) {
        return 0;
    }
    for (s32 i = 0; i < lbl_1_bss_442F8; i++) {
        CacheEntry* e = &base[i];
        if (strcmp(e->name, name) != 0) {
            continue;
        }
        u8 f = e->flags;
        if (((f >> 7) & 1) != a || ((f >> 6) & 1) != b || ((f >> 5) & 1) != c) {
            continue;
        }
        return e->voice;
    }
    return 0;
}

void fn_1_108898(Voice* v, const char* name, u8 a, u8 b, u8 c) {
    CachePool* g = &lbl_1_bss_44290;
    if (g->buf == 0 || g->used >= g->cap) {
        return;
    }
    CacheEntry* e = &g->buf[g->used];
    g->used = g->used + 1;
    e->voice = v;
    fn_1_13A368(e->name, name, 0xA0);
    e->flags = (u8)((e->flags & ~0x80) | ((a & 1) << 7));
    e->flags = (u8)((e->flags & ~0x40) | ((b & 1) << 6));
    e->flags = (u8)((e->flags & ~0x20) | ((c & 1) << 5));
}

struct PartA {
    void* p0;        // 0x00
    char name[0x20]; // 0x04
    s32 id;          // 0x24
    Ref src;         // 0x28
};

PartA* fn_1_108938(PartA* self, void* p4, void* table, s32 row, u8 is3d) {
    char buf[0xA0];
    char nm[0x20];

    self->p0 = p4;
    self->src.p = 0;
    fn_1_179B38(table, row, 0, self->name, 0x20);
    if (is3d != 0) {
        fn_1_13A368(buf, lbl_1_data_15ED0 + 0xBC, 0xA0);
    } else {
        fn_1_13A2DC((u8*)buf, 0xA0, lbl_1_data_15ED0 + 0xC4, fn_1_3888(lbl_1_bss_730));
    }
    size_t n = strlen(buf);
    fn_1_179B38(table, row, 1, buf + n, 0xA0 - (s32)n);
    fn_1_13A40C(buf, (void*)(lbl_1_data_15ED0 + (is3d != 0 ? 0xD0 : 0xD4)), 0xA0);
    self->id = fn_1_179780(table, row, 2);

    void* lib = lbl_1_bss_5D550;
    fn_1_179B38(table, row, 3, nm, 0x20);
    s32 mid = fn_1_214DD0(*(void**)((u8*)lib + 0x14), nm);
    f32 vol = fn_1_1798B0(table, row, 4);
    Ref out = fn_1_213748(lib, buf, mid);
    self->src = out;
    if (self->src.p != 0) {
        fn_1_214A6C(self->src.p, vol);
    }
    return self;
}

SndObj* fn_1_108B30(SndObj* self, void* p4) {
    void* mgr = lbl_1_bss_3AEC0;
    self->p0 = p4;
    self->vptr = (void*)lbl_1_data_13500;
    self->vptr = (void*)lbl_1_data_1612C;
    self->b8 = 0;
    self->s1C = 0;
    self->f2C = lbl_1_rodata_15E98;
    self->s20 = 0;

    self->o24 = fn_1_E56D0(mgr, lbl_1_data_15FB0 + 0xC0);
    fn_1_EFAD4(self->o24, 1);
    vcall2(self->o24, 0x10, mgr);
    vcall2(self->o24, 0x2C, 0);
    vcall3(self->o24, 0xC, (void*)(lbl_1_data_15FB0 + 0xCC), (void*)(lbl_1_data_15FB0 + 0xD4));

    self->o28 = fn_1_E56D0(mgr, lbl_1_data_15FB0 + 0xC0);
    fn_1_EFAD4(self->o28, 1);
    vcall2(self->o28, 0x10, mgr);
    vcall2(self->o28, 0x2C, 0);
    vcall3(self->o28, 0xC, (void*)(lbl_1_data_15FB0 + 0xCC), (void*)(lbl_1_data_15FB0 + 0xDC));
    return self;
}
}
