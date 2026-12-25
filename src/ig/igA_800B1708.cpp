// Engine unit .text 0x800B1708..0x800B2470: texture-cache bookkeeping (12
// functions) - an index/entry pool, a 0xA4-byte texture-record array, the
// GX texture download path and the swizzled copy loop. The table at
// lbl_80208370 holds 0x14 records of 0x14 bytes (format, block size, layout).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igU8 u8;
typedef igU16 u16;
typedef igU32 u32;
typedef igS8 s8;
typedef igS16 s16;
typedef igS32 s32;
typedef igF32 f32;

#define VT(obj) (*(void***)(obj))

extern "C" {
extern u8 lbl_80208370[];  // 0x14 records of 0x14 bytes
extern void DCFlushRange(u32 addr, s32 size);
extern void DCStoreRangeNoSync(u32 addr, u32 size);
extern void GXDrawDone(void);
extern s32 GXGetTexBufferSize(u16 width, u16 height, s32 format, s32 mipmap,
                              s32 edge);
extern void GXInvalidateTexAll(void);
extern void GXPixModeSync(void);
extern void PPCSync(void);
extern void* fn_8004B124(s32 size, s32 heap);
extern void* fn_8004B2C0(void* block, s32 size);
extern void fn_8004B2E0(void* block);
extern void fn_8004B32C(void* block);
extern void* fn_8004B38C(...);
extern void fn_800590E4(void*);
extern void* fn_8005A8B4(void* obj);
extern u8 fn_800C93D8(void* obj, s32 kind, void* handle);
extern void fn_800CC1CC(void* image, void* src, s32 format, s32 width, s32 height);
extern void* fn_800CC6E4(void*);
extern s32 fn_800DF1D8(void*);
extern void fn_800E7FD8(void* cache, void* tex);
extern void GXFlush(void);
extern void GXSetTexCopySrc(u16 a, u16 b, u16 c, u16 d);
extern void GXSetTexCopyDst(u16 a, u16 b, u32 fmt, u8 flag);
extern void GXCopyTex(u32 addr, s32 arg);
extern void* memset(void* dst, s32 val, u32 size);
}

struct CacheObj {
    u8 _00[0x13C];
    void* sub;      // 0x13C
    u8 _140[0x2A8];
    void* entries;  // 0x3E8
    s32 current;    // 0x3EC
    u8 _3F0[0x28];
    s16 f418, f41A, f41C, f41E;  // 0x418
    f32 f420, f424;             // 0x420
};

struct Sub {
    u8 _00[0x0C];
    u8* data;  // 0x0C
};

struct EntryPool {
    u16 count;    // 0x00
    u16 cap;      // 0x02
    u16 used;     // 0x04
    u16 _06;      // 0x06
    u16* indices; // 0x08
    u8* data;     // 0x0C
};

struct Entry {
    u32 f00, f04, f08, f0C, f10, f14, f18, f1C, f20, f24, f28;
};

struct TexRec {
    u32 f00;       // 0x00
    u32 f04;       // 0x04
    u8 _08[0x18];  // 0x08
    u32 f20;       // 0x20
    u32 f24;       // 0x24
    u8 _28[0x0C];  // 0x28
    u32 f34;       // 0x34
    u8 _38[0x50];  // 0x38
    u32 f88;       // 0x88
};

struct TexObj {
    void* vt;      // 0x00
    u8 _04[0x04];
    u32 f08;       // 0x08
    u32 f0C;       // 0x0C
    u8 _10[0x1C];
    s32 f2C;       // 0x2C
    s32 f30;       // 0x30
    u32 f34;       // 0x34
};

struct TblRec {
    s32 f00;  // 0x00
    s32 f04;  // 0x04
    s32 f08;  // 0x08
    u8 f0C;   // 0x0C
    u8 f0D;   // 0x0D
    u8 f0E;   // 0x0E
    u8 f0F;   // 0x0F
    s32 f10;  // 0x10
};

static inline TblRec* tbl(s32 i) {
    return (TblRec*)(lbl_80208370 + i * 0x14);
}

extern "C" void fn_800B1708(CacheObj* self) {
    EntryPool* pool;
    void* ent = fn_8004B124(0x10, fn_800DF1D8(self));
    if (ent != 0) {
        EntryPool* p;
        pool = (EntryPool*)fn_8004B38C();
        p = (EntryPool*)ent;
        p->data = (u8*)((void* (*)(void*, s32, s32))
            VT(pool)[0xBC / 4])(pool, 4, 0x2C);
        p->indices = (u16*)((void* (*)(void*, s32, s32))
            VT(pool)[0xBC / 4])(pool, 4, 2);
        p->cap = 4;
        p->count = 4;
        p->used = 4;
        for (s32 i = 0; i < 4; i++)
            p->indices[i] = i;
    }
    self->entries = ent;
    self->current = -1;
}

extern "C" void fn_800B17D4(CacheObj* self) {
    EntryPool* e;
    for (s32 i = ((EntryPool*)self->entries)->count - 1; i > -1; i--) {
        e = (EntryPool*)self->entries;
        u8 free;
        if (i < (s32)e->count && i >= 0) {
            u8 found = 0;
            s32 used = e->used;
            for (s32 j = 0; j < used; j++) {
                if (i == e->indices[j]) {
                    found = 1;
                    break;
                }
            }
            free = !found;
        } else {
            free = 0;
        }
        if (free && i < (s32)e->count && i >= 0) {
            if (e->used >= e->cap) {
                void* p = fn_8004B38C(e);
                e->cap += 8;
                e->indices = (u16*)((void* (*)(void*, u16*, s32))
                    VT(p)[0xC4 / 4])(p, e->indices, e->cap * 2);
            }
            e->indices[e->used] = i;
            e->used++;
        }
    }
    e = (EntryPool*)self->entries;
    if (e) {
        fn_8004B2E0(e->data);
        fn_8004B2E0(e->indices);
        fn_8004B32C(e);
    }
    self->entries = 0;
    self->current = -1;
}

extern "C" void fn_800B1928(CacheObj* self, void* arg1) {
    EntryPool* e = (EntryPool*)self->entries;
    if (e->used == 0) {
        e->data = (u8*)fn_8004B2C0(e->data, (e->count + 4) * 0x2C);
        memset(e->data + e->count * 0x2C, 0, 0xB0);
        if ((s32)e->cap < 4) {
            void* p = fn_8004B38C(e);
            e->indices = (u16*)((void* (*)(void*, u16*, s32))
                VT(p)[0xC4 / 4])(p, e->indices, 8);
            e->cap = 4;
        }
        for (s32 i = 0; i < 4; i++)
            e->indices[i] = e->count + i;
        e->used = 4;
        e->count += 4;
    }
    u16 used = e->used;
    u16 slot = *(u16*)((char*)e->indices + (used - 1) * 2);
    e->used = used - 1;
    Entry* en = (Entry*)(e->data + slot * 0x2C);
    en->f1C = *(u32*)((char*)arg1 + 0x00);
    en->f00 = *(u32*)((char*)arg1 + 0x04);
    en->f04 = *(u32*)((char*)arg1 + 0x08);
    en->f08 = *(u32*)((char*)arg1 + 0x0C);
    en->f10 = *(u32*)((char*)arg1 + 0x10);
    en->f0C = *(u32*)((char*)arg1 + 0x14);
    en->f14 = *(u32*)((char*)arg1 + 0x18);
    en->f18 = *(u32*)((char*)arg1 + 0x1C);
    en->f24 = 0;
    en->f28 = -1;
    self->current = slot;
}

extern "C" void fn_800B1A98(CacheObj* self, s32 idx) {
    s32 cur = self->current;
    u8* data = ((EntryPool*)self->entries)->data;
    if (idx != cur) {
        if (((Entry*)(data + idx * 0x2C))->f1C != 2 &&
            ((Entry*)(data + cur * 0x2C))->f1C == 2) {
            ((void (*)(void*, s16, s16, s16, s16, f32, f32))
                 VT(self)[0x2D4 / 4])(self, self->f418, self->f41A,
                                     self->f41C, self->f41E, self->f420,
                                     self->f424);
        }
        self->current = idx;
    }
}

extern "C" void fn_800B1B34(CacheObj* self, s32 idx, s32* out0, s32* out1) {
    u8* data = ((EntryPool*)self->entries)->data;
    *out0 = *(s32*)(data + idx * 0x2C);
    *out1 = *(s32*)(data + idx * 0x2C + 4);
}

extern "C" s32 fn_800B1B5C(CacheObj* self, s32 unused, s32 index, s32 a,
                           s32 b, s32 c, s32 d) {
    TexRec* tex = (TexRec*)(((Sub*)self->sub)->data + index * 0xA4);
    if (tex->f88 != 0)
        fn_800E7FD8(self, tex);
    u8 flag = 0;
    if (c / 2 == (s32)tex->f20 && d / 2 == (s32)tex->f24)
        flag = 1;
    GXSetTexCopySrc(a, b, c, d);
    GXSetTexCopyDst((u16)tex->f20, (u16)tex->f24, tex->f04, flag);
    GXCopyTex(tex->f34, 0);
    GXPixModeSync();
    GXInvalidateTexAll();
    return 1;
}

extern "C" s32 fn_800B1C34(CacheObj* self, s32 unused, s32 index, s32 a,
                           s32 b, s32 c, s32 d) {
    TexRec* tex = (TexRec*)(((Sub*)self->sub)->data + index * 0xA4);
    if (tex->f88 != 0)
        fn_800E7FD8(self, tex);
    GXSetTexCopySrc(a, b, c, d);
    s32 n = 0;
    for (; n < 0x14; n++)
        if ((s32)tex->f00 == tbl(n)->f00)
            break;
    if (n == 0x14)
        return 0;
    GXSetTexCopyDst((u16)tex->f20, (u16)tex->f24, (u32)tbl(n)->f10, 0);
    GXCopyTex(tex->f34, 0);
    GXPixModeSync();
    GXInvalidateTexAll();
    return 1;
}

extern "C" void fn_800B1D30(u8* src, u8* dst, s32 width, s32 height, s32 fmt,
                            s32 bw, s32 bh) {
    s32 w = width / bw;
    s32 bpp;
    switch (fmt) {
    case 4:
        bpp = 1;
        break;
    case 8:
        bpp = 2;
        break;
    case 16:
        bpp = 4;
        break;
    case 32:
        bpp = 8;
        break;
    default:
        bpp = 0;
        break;
    }
    for (u32 row = 0; row < (u32)(height / bh); row++) {
        s32 rowOff = row * bh;
        for (u32 col = 0; col < (u32)w; col++) {
            s32 colOff = col * bw;
            u8* s = src + ((u32)(bpp * (bh * (bw * (col + row * w)))) >> 1);
            switch (fmt) {
            case 4:
                for (u32 r = 0; r < (u32)bh; r++) {
                    u8* sp = s + r * bw;
                    u8* dp = dst + colOff + width * (rowOff + r);
                    for (u32 k = 0; k < (u32)(bw / 2); k++)
                        *dp++ = *sp++;
                }
                break;
            case 8:
                for (u32 r = 0; r < (u32)bh; r++) {
                    u8* sp = s + r * bw;
                    u8* dp = dst + colOff + width * (rowOff + r);
                    for (u32 k = 0; k < (u32)bw; k++)
                        *dp++ = *sp++;
                }
                break;
            case 16:
                for (u32 r = 0; r < (u32)bh; r++) {
                    s16* sp = (s16*)(s + r * bw * 2);
                    s32 k = 0;
                    for (u32 c2 = 0; c2 < (u32)bw; c2++) {
                        s16 v = sp[k];
                        k++;
                        *(s16*)(dst + (colOff + (c2 + width * (rowOff + r))) * 2) = v;
                    }
                }
                break;
            case 32:
                for (u32 r = 0; r < (u32)bh; r++) {
                    s32 k = 0;
                    for (u32 c2 = 0; c2 < (u32)bw; c2++) {
                        u32 hi = *(u16*)(s + 0x20 + r * bw * 2 + k * 2);
                        u32 lo = *(u16*)(s + r * bw * 2 + k * 2);
                        k++;
                        *(u32*)(dst + (colOff + (c2 + width * (rowOff + r))) * 4) =
                            (hi & 0xFFFF) | (lo << 0x10);
                    }
                }
                break;
            }
        }
    }
}

extern "C" s32 fn_800B1FB8(void* unused0, void* unused1, TexObj* obj, s32 a,
                           s32 b, s32 c, s32 d) {
    GXSetTexCopySrc(a, b, c, d);
    s32 idx = obj->f2C;
    if (idx == -1)
        idx = 0x12;
    s32 n = 0;
    for (; n < 0x14; n++)
        if (idx == tbl(n)->f00)
            break;
    if (n == 0x14)
        return 0;
    GXSetTexCopyDst(c, d, (u32)tbl(n)->f10, 0);
    if (obj->f34 == 0 || obj->f30 == 0)
        ((void (*)(void*))VT(obj)[0x70 / 4])(obj);
    DCStoreRangeNoSync(obj->f34, obj->f30);
    PPCSync();
    GXCopyTex(obj->f34, 0);
    GXPixModeSync();
    GXDrawDone();
    GXInvalidateTexAll();
    return 1;
}

// Refcounted handle returned by fn_800CC6E4: count in the low 23 bits of +4.
struct TexHandle {
    void* p;
    TexHandle(void* o) : p(o) {}
    ~TexHandle() {
        if (p != 0) {
            u32* ref = (u32*)((char*)p + 4);
            *ref = *ref - 1;
            if (!(*ref & 0x7FFFFF))
                fn_800590E4(p);
        }
    }
};

extern "C" s32 fn_800B20D0(CacheObj* self, s32 idx, TexObj* obj, s32 x,
                           s32 y, s32 w, s32 height) {
    Entry* en = (Entry*)(((EntryPool*)self->entries)->data + idx * 0x2C);
    s32 kind = en->f08;
    s32 sub = en->f10;
    s32 type;
    switch (kind) {
    default:
    case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
    case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
        type = sub != 0 ? 0xC : 0xA;
        break;
    case 0:
        type = 1;
        break;
    case 24:
        switch (sub) {
        case 0:
            type = 5;
            break;
        default:
        case 8:
            type = 7;
            break;
        }
        break;
    }
    s32 n = 0;
    for (; n < 0x14; n++)
        if (type == tbl(n)->f00)
            break;
    if (n == 0x14)
        return 0;
    TblRec* t = tbl(n);
    s8 f0C = (s8)t->f0C;
    s32 f08 = t->f08;
    s32 m1 = f0C - 1;
    s32 f04 = t->f04;
    s32 width = (w + m1) & ~m1;
    s8 f0D = (s8)t->f0D;
    s8 f0E = (s8)t->f0E;
    s32 size = GXGetTexBufferSize(width, height, f08, 0, 0);
    void* heap = fn_8005A8B4(obj);
    u32 buf = ((u32(*)(void*, s32, s32))VT(heap)[0xB8 / 4])(heap, size, 0x20);
    if (buf == 0)
        return 0;
    GXSetTexCopyDst(width, height, (u32)f08, 0);
    GXSetTexCopySrc(x, y, width, height);
    DCFlushRange(buf, size);
    GXFlush();
    GXDrawDone();
    GXCopyTex(buf, 0);
    GXFlush();
    GXPixModeSync();
    GXDrawDone();
    if (f04 != type) {
        void* heap2 = fn_8005A8B4(obj);
        u32 buf2 = ((u32(*)(void*, s32, s32))VT(heap2)[0xB8 / 4])(heap2, size, 0x20);
        if (buf2 == 0) {
            fn_8004B2E0((void*)buf);
            return 0;
        }
        fn_800B1D30((u8*)buf, (u8*)buf2, width, height, f0E, f0C, f0D);
        fn_8004B2E0((void*)buf);
        TexHandle h(fn_800CC6E4(fn_8005A8B4(obj)));
        fn_800CC1CC(h.p, (void*)buf2, f04, width, height);
        fn_800C93D8(obj, type, h.p);
        ((void (*)(void*, s32))VT(obj)[0x74 / 4])(obj, 0x67);
        fn_8004B2E0((void*)buf2);
    } else {
        if (obj->f34 == 0 || (s32)width != (s32)obj->f08 ||
            (s32)height != (s32)obj->f0C) {
            ((void (*)(void*, s32))VT(obj)[0x64 / 4])(obj, width);
            ((void (*)(void*, s32))VT(obj)[0x68 / 4])(obj, height);
            ((void (*)(void*, s32))VT(obj)[0x6C / 4])(obj, f04);
            ((void (*)(void*))VT(obj)[0x70 / 4])(obj);
        }
        fn_800B1D30((u8*)buf, (u8*)obj->f34, width, height, f0E, f0C, f0D);
        ((void (*)(void*, s32))VT(obj)[0x74 / 4])(obj, 0x67);
        fn_8004B2E0((void*)buf);
    }
    return 1;
}

extern "C" void fn_800B2458(void* self, u16 v) {
    *(u32*)((char*)self + 0x0C) = v;
}

extern "C" void fn_800B2464(void* self, u16 v) {
    *(u32*)((char*)self + 0x08) = v;
}
