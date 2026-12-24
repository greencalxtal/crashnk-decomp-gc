// Engine unit .text 0x800BD25C..0x800BE514: the DXT texture helpers and texture load/save. Block
// fourCCs are "1TXD" (DXT1, 0x31545844), "3TXD" (DXT3, 0x33545844) and "5TXD"
// (DXT5, 0x35545844), stored as 32-bit words. Small helpers first, then fn_800BD25C.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

// Virtual method at vtable offset `off`.
template <class T> static inline T VFN(void* obj, igU32 off) {
    return *(T*)(*(char**)obj + off);
}

extern "C" {
void* fn_8005A8B4(void* self);
void* fn_80039850(void* pool);
void fn_800BCFB4(igS32 count, void* data);
void fn_800BDA60(void* p);
void* fn_800BC598(void* pool);
void* fn_800D7EFC(void* pool);
void* fn_8006AF4C(void* pool);
void fn_8006A5D0(void* handle, const char* name);
void* fn_800CC6E4(void* pool);
char* fn_800CCFB4(const char* name);
igU32 fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
void* fn_800468DC(void* pool, const char* text);
void fn_800C85F0(void* obj, char** name);
void fn_800CB130(void* self, igS32 fmt, igU32 width, igU32 height, igS32* size, igS32* out10, igS32* stride);
void fn_800CB780(igS32 fmt, igS32* a, igS32* b, igS32* c, igS32* d, igS32* e, igS32* f, igS32* g);
igS32 fn_800CBB2C(igS32 mode);
igS32 fn_800CC054(void* self);
igS32 fn_800CC298(void* self);
igS32 fn_800BD5A4(igU64 fourcc);
igU64 fn_800BD470(void* header);
igS32 fn_800BD50C(void* self, igU64 fourcc);
igS32 fn_800BD5FC(igU64 fourcc, igU64 width, igU64 height);
void fn_800BD668(void* self, igU64 fourcc);
int strcmp(const char* a, const char* b);
void* memcpy(void*, const void*, unsigned long);
void* memset(void*, int, unsigned long);
extern igU8 lbl_80209B18[];
extern char lbl_80209C18[];
extern void* lbl_802333A8[2];
}

// Drops one reference (count at +4), frees the object at zero.
static inline void release(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

// Byte-remaps one word through the 256-entry table lbl_80209B18: each byte is
// replaced by its table value and stays in place.
extern "C" void fn_800BDA60(void* p) {
    igU32 w = *(igU32*)p;
    igU8* t = lbl_80209B18;
    *(igU32*)p = ((igU32)t[w >> 24] << 24) | ((igU32)t[(w >> 16) & 0xFF] << 16) |
                 ((igU32)t[(w >> 8) & 0xFF] << 8) | t[w & 0xFF];
}

// 1 if the 64-bit fourCC is one of the three DXT formats.
extern "C" igS32 fn_800BD5A4(igU64 fourcc) {
    if (fourcc == 0x31545844 || fourcc == 0x33545844 || fourcc == 0x35545844)
        return 1;
    return 0;
}

// The fourCC of a DDS header (flags at +4, depth at +0x14, fourCC at +0x50):
// 0 for volume textures and for unknown codes.
extern "C" igU64 fn_800BD470(void* header) {
    char* s = (char*)header;
    igU64 depth = 0;
    if (*(igU32*)(s + 4) & 0x800000)
        depth = *(igU32*)(s + 0x14);
    if (depth == 0) {
        switch (*(igS32*)(s + 0x50)) {
        case 0x31545844:
            return 0x31545844;
        case 0x33545844:
            return 0x33545844;
        case 0x35545844:
            return 0x35545844;
        }
    }
    return 0;
}

// Format number of a DXT fourCC (0xE "1TXD", 0xF "3TXD", 0x10 "5TXD"), else -1.
extern "C" igS32 fn_800BD50C(void* self, igU64 fourcc) {
    (void)self;
    switch (fourcc) {
    case 0x31545844:
        return 0xE;
    case 0x33545844:
        return 0xF;
    case 0x35545844:
        return 0x10;
    }
    return -1;
}

// Bytes in one row of blocks: max(1, width / 4) times the block size. The height
// (passed by the caller) is unused.
extern "C" igS32 fn_800BD5FC(igU64 fourcc, igU64 width, igU64 height) {
    (void)height;
    if (width < 4)
        width = 4;
    igS32 n = (igS32)(igU32)(width >> 2);
    if (n <= 1)
        n = 1;
    return n * (fourcc == 0x31545844 ? 8 : 16);
}

// Format and block setup of a texture object from the source object `other`
// (format at +0x2C: 0..2, each only with v == 0x10000).
extern "C" igS32 fn_800BD25C(void* self, igS32 v, void* other) {
    char* s = (char*)self;
    igU8 ok = 0;
    switch (*(igS32*)((char*)other + 0x2C)) {
    case 0:
        switch (v) {
        case 0x10000:
            ok = 1;
            break;
        case 0:
            break;
        }
        break;
    case 1:
        switch (v) {
        case 0x10000:
            ok = 1;
            break;
        case 1:
            break;
        }
        break;
    case 2:
        switch (v) {
        case 0x10000:
            ok = 1;
            break;
        case 2:
            break;
        }
        break;
    }
    if (ok) {
        if (!(self == other && *(igU8*)(s + 0x3C) != 0))
            VFN<void (*)(void*, void*, igS32)>(self, 0x50)(self, other, 1);
        switch (*(igS32*)((char*)other + 0x2C)) {
        case 0:
            switch (v) {
            case 0x10000:
                VFN<void (*)(void*, igS32)>(self, 0x6C)(self, 0x10000);
                *(igU32*)(s + 0x40) = 0;
                ok = 1;
                *(igU32*)(s + 0x48) = 8;
                break;
            case 0:
                break;
            }
            break;
        case 1:
            switch (v) {
            case 0x10000:
                VFN<void (*)(void*, igS32)>(self, 0x6C)(self, 0x10000);
                *(igU32*)(s + 0x28) = 0;
                ok = 1;
                *(igU32*)(s + 0x48) = 8;
                break;
            case 1:
                break;
            }
            break;
        case 2:
            switch (v) {
            case 0x10000:
                VFN<void (*)(void*, igS32)>(self, 0x6C)(self, 0x10000);
                *(igU32*)(s + 0x40) = 0;
                ok = 1;
                *(igU32*)(s + 0x28) = 0;
                *(igU32*)(s + 0x48) = 8;
                *(igU32*)(s + 0x10) = 1;
                break;
            case 2:
                break;
            }
            break;
        }
    }
    return ok;
}

// Vertical flip of the 4x4 alpha part of a DXT3 (4 rows of 16 bits) or DXT5
// (2 end points + 48 index bits) block. Other formats have no alpha block.
static inline void flipAlpha(igU16* b, igU64 fourcc) {
    if (fourcc == 0x33545844) {
        igU16 r0 = b[0];
        b[0] = b[3];
        b[3] = r0;
        igU16 r1 = b[1];
        b[1] = b[2];
        b[2] = r1;
    } else if (fourcc == 0x35545844) {
        igU16 s1 = b[1], s2 = b[2], s3 = b[3];
        igU16 d[4];
        memset(d, 0, 8);
        d[0] = b[0];
        d[1] = (igU16)((s3 >> 4) | ((s2 << 4) & 0xF000));
        d[2] = (igU16)((s2 >> 12) | ((s3 & 0xF) << 4) | ((s1 >> 4) & 0xF00) | ((s2 & 0xF) << 12));
        d[3] = (igU16)(((s2 >> 4) & 0xF) | ((s1 & 0xFFF) << 4));
        b[0] = d[0];
        b[1] = d[1];
        b[2] = d[2];
        b[3] = d[3];
    }
}

// Flips one block (alpha part first for DXT3/5) and returns the next one.
static inline igU8* flipBlock(igU8* p, igU64 fourcc) {
    if (fourcc != 0x31545844) {
        flipAlpha((igU16*)p, fourcc);
        p += 8;
    }
    igU8 t = p[4];
    p[4] = p[7];
    p[7] = t;
    t = p[5];
    p[5] = p[6];
    p[6] = t;
    return p + 8;
}

// Turns the image of the texture upside down: swaps rows (of blocks for DXT)
// through a temporary row and flips the blocks of the swapped rows. As in the
// retail code the middle row of an odd count is left alone.
extern "C" void fn_800BD668(void* self, igU64 fourcc) {
    char* s = (char*)self;
    igS32 w, h;
    igU8 dxt = (igU8)fn_800BD5A4(fourcc);
    if (dxt) {
        w = *(igU32*)(s + 8) >> 2;
        h = *(igU32*)(s + 0xC) >> 2;
    } else {
        w = *(igS32*)(s + 8);
        h = *(igS32*)(s + 0xC);
    }
    igU32 stride = *(igU32*)(s + 0x4C);
    igS32 bottom = h - 1;
    igU8* lo = *(igU8**)(s + 0x34);
    igU8* hi = lo + stride * bottom;
    void* pool = fn_8005A8B4(self);
    void* tmp = VFN<void* (*)(void*, igU32, igU32)>(pool, 0xB8)(pool, stride, 0x80);
    for (igS32 top = 0; bottom > top; top++, bottom--) {
        memcpy(tmp, lo, *(igU32*)(s + 0x4C));
        memcpy(lo, hi, *(igU32*)(s + 0x4C));
        memcpy(hi, tmp, *(igU32*)(s + 0x4C));
        if (dxt) {
            igU8* p = lo;
            igU8* q = hi;
            for (igS32 i = 0; i < w; i++) {
                p = flipBlock(p, fourcc);
                q = flipBlock(q, fourcc);
            }
        }
        lo += *(igU32*)(s + 0x4C);
        hi -= *(igU32*)(s + 0x4C);
    }
    pool = fn_8005A8B4(self);
    VFN<void (*)(void*, void*)>(pool, 0xE4)(pool, tmp);
}

static inline igU32 bswap32(igU32 x) {
    return (x >> 24) | ((x >> 8) & 0xFF00) | ((x << 8) & 0xFF0000) | (x << 24);
}

// File::read (vtable +0x60) of the stream.
static inline void readFrom(void* stream, void* dst, igS32 size, igS32 count) {
    char* vt = *(char**)stream;
    void (*fn)(void*, void*, igS32, igS32) = *(void (**)(void*, void*, igS32, igS32))(vt + 0x60);
    fn(stream, dst, size, count);
}

// Reads a texture header and its data from the stream (File, +0x60 read and
// +0x5C close), converts the header fields to big-endian and sets up the buffer.
extern "C" igS32 fn_800BE2D0(void* self_, void* stream) {
    char* self = (char*)self_;
    readFrom(stream, self + 0x30, 4, 1);
    readFrom(stream, self + 0x8, 4, 1);
    readFrom(stream, self + 0xC, 4, 1);
    readFrom(stream, self + 0x10, 4, 1);
    readFrom(stream, self + 0x14, 4, 1);
    *(igU32*)(self + 0x8) = bswap32(*(igU32*)(self + 0x8));
    *(igU32*)(self + 0xC) = bswap32(*(igU32*)(self + 0xC));
    *(igU32*)(self + 0x10) = bswap32(*(igU32*)(self + 0x10));
    *(igU32*)(self + 0x14) = bswap32(*(igU32*)(self + 0x14));
    *(igU32*)(self + 0x30) = bswap32(*(igU32*)(self + 0x30));
    igU32 tag;
    readFrom(stream, &tag, 4, 1);
    tag = bswap32(tag);
    *(igU32*)(self + 0x1C) = tag >> 24;
    *(igU32*)(self + 0x20) = (tag >> 16) & 0xFF;
    *(igU32*)(self + 0x24) = (tag >> 8) & 0xFF;
    *(igU32*)(self + 0x28) = tag & 0xFF;
    *(igU32*)(self + 0x54) = 0;
    *(igU32*)(self + 0x48) = 0;
    *(igU32*)(self + 0x40) = 0;
    igU32 skip; /* two 4-byte words that the retail code reads and drops */
    readFrom(stream, &skip, 4, 1);
    readFrom(stream, &skip, 4, 1);
    char* obj = (char*)fn_8005A8B4(self);
    char* vt = *(char**)obj;
    void* (*alloc)(void*, igU32, igU32) = *(void* (**)(void*, igU32, igU32))(vt + 0xB8);
    *(void**)(self + 0x34) = alloc(obj, *(igU32*)(self + 0x30), 0x80);
    *(igU8*)(self + 0x3C) = 1;
    readFrom(stream, *(void**)(self + 0x34), 1, *(igS32*)(self + 0x30));
    char* svt = *(char**)stream;
    void (*close)(void*) = *(void (**)(void*))(svt + 0x5C);
    close(stream);
    *(igS32*)(self + 0x2C) = fn_800CBB2C(*(igS32*)(self + 0x10));
    *(igU32*)(self + 0x18) = 0x67;
    fn_800CC298(self);
    return 1;
}

// Loads a DDS file into the texture (the header is kept, byte swapped, at +0x5C).
// Returns 0 on open failure, bad magic, cube map or volume texture.
extern "C" igS32 fn_800BDAA4(void* self_, const char* name) {
    char* self = (char*)self_;
    void* file = fn_80039850(fn_8005A8B4(self));
    if (!VFN<void* (*)(void*, const char*, const char*)>(file, 0x58)(file, name, lbl_80209C18)) {
        release(file);
        return 0;
    }
    igU32 magic;
    readFrom(file, &magic, 4, 1);
    magic = bswap32(magic);
    if (magic != 0x20534444) { /* "DDS " */
        VFN<void (*)(void*)>(file, 0x5C)(file);
        release(file);
        return 0;
    }
    igU32* hdr = (igU32*)(self + 0x5C);
    readFrom(file, hdr, 0x7C, 1);
    for (igS32 i = 0; i < 0x1F; i++)
        hdr[i] = bswap32(hdr[i]);
    *(igU32*)(self + 0x2C) = 0x8001;
    *(igU32*)(self + 0xC) = *(igU32*)(self + 0x64);
    *(igU32*)(self + 0x8) = *(igU32*)(self + 0x68);
    *(igU32*)(self + 0x10) = 1;
    *(igU8*)(self + 0x50) = 1;
    igU32 cube = *(igU32*)(self + 0xC8) & 0xFE00;
    igU32 depth = 0;
    if (*(igU32*)(self + 0x60) & 0x800000)
        depth = *(igU32*)(self + 0x70);
    if (cube != 0 || depth != 0) {
        release(file);
        return 0;
    }
    igU64 fourcc = fn_800BD470(hdr);
    *(igS32*)(self + 0x2C) = fn_800BD50C(self, fourcc);
    igS32 size, levels, stride;
    fn_800CB130(self, *(igS32*)(self + 0x2C), *(igU32*)(self + 0x8), *(igU32*)(self + 0xC), &size, &levels,
                &stride);
    *(igS32*)(self + 0x30) = size;
    *(igS32*)(self + 0x10) = levels;
    *(igS32*)(self + 0x4C) = stride;
    if ((igU8)fn_800BD5A4(fourcc)) {
        if (*(igU32*)(self + 0x6C) == 0) {
            igU32 bw = *(igU32*)(self + 0x68) >> 2;
            igU32 bh = *(igU32*)(self + 0x64) >> 2;
            if (bw == 0)
                bw = 1;
            if (bh == 0)
                bh = 1;
            *(igU32*)(self + 0x6C) = bh * (bw * (*(igS32*)(self + 0x2C) == 0xE ? 8 : 16));
        }
        *(igU32*)(self + 0x30) = *(igU32*)(self + 0x6C);
        *(igS32*)(self + 0x4C) = fn_800BD5FC(fourcc, *(igU32*)(self + 0x68), *(igU32*)(self + 0x64));
    }
    *(igU32*)(self + 0x18) = 0x65;
    void* pool = fn_8005A8B4(self);
    *(void**)(self + 0x34) = VFN<void* (*)(void*, igU32, igU32)>(pool, 0xB8)(pool, *(igU32*)(self + 0x30), 0x80);
    *(igU8*)(self + 0x3C) = 1;
    readFrom(file, *(void**)(self + 0x34), 1, *(igS32*)(self + 0x30));
    fn_800BCFB4((igS32)(((*(igU32*)(self + 0x8) >> 2) * (*(igU32*)(self + 0xC) >> 2)) << 1), *(void**)(self + 0x34));
    fn_800BD668(self, fourcc);
    VFN<void (*)(void*)>(file, 0x5C)(file);
    release(file);
    return 1;
}

// Interns the name in the string pool (created on first use); 0 for no name.
static inline char* internName(const char* name) {
    if (name == 0)
        return 0;
    if (lbl_802333A8[0] == 0) {
        void* p = (void*)fn_80046988(0x10);
        if (p)
            p = fn_8004679C(p);
        lbl_802333A8[0] = p;
    }
    return (char*)fn_800468DC(lbl_802333A8[0], name);
}

static inline void setName(void* self, const char* name) {
    char* str = internName(name);
    fn_800C85F0(self, &str);
    if (str) {
        igStringHeader* h = (igStringHeader*)(str - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

// Calls the self methods that follow a successful load.
static inline void finishLoad(void* self) {
    VFN<void (*)(void*, igS32)>(self, 0x74)(self, 0x64);
    VFN<void (*)(void*)>(self, 0x7C)(self);
}

// Loads the texture from a file, chosen by the extension of its name. The
// extension strings live at lbl_80209B18 + 0x104..0x12C.
extern "C" igS32 fn_800BDF74(void* self, const char* name) {
    char* table = (char*)lbl_80209B18;
    igS32 result = 0;
    char* ext = fn_800CCFB4(name);
    if (ext == 0)
        return result;
    if (strcmp(ext, table + 0x104) == 0 || strcmp(ext, table + 0x10C) == 0) {
        void* file = fn_8006AF4C(fn_8005A8B4(self));
        fn_8006A5D0(file, name);
        void* loader = fn_800D7EFC(fn_8005A8B4(self));
        result = VFN<igS32 (*)(void*, void*, void*)>(loader, 0x50)(loader, file, self);
        setName(self, name);
        finishLoad(self);
        release(loader);
        release(file);
    } else if (strcmp(ext, table + 0x114) == 0 || strcmp(ext, table + 0x11C) == 0) {
        void* loader = fn_800BC598(fn_8005A8B4(self));
        result = VFN<igS32 (*)(void*, const char*)>(loader, 0x78)(loader, name);
        if ((igU8)result) {
            VFN<void (*)(void*, void*, igS32)>(self, 0x50)(self, loader, 1);
            finishLoad(self);
        }
        release(loader);
    } else if (strcmp(ext, table + 0x124) == 0 || strcmp(ext, table + 0x12C) == 0) {
        setName(self, name);
        return fn_800BDAA4(self, name);
    }
    return result;
}

// File::write (vtable +0x68) of the stream.
static inline void writeTo(void* stream, const void* src, igS32 size, igS32 count) {
    VFN<void (*)(void*, const void*, igS32, igS32)>(stream, 0x68)(stream, src, size, count);
}

// Writes the texture (header words, packed bytes +0x1C..+0x28, pixel data) to
// the stream, then closes and releases it.
extern "C" igS32 fn_800BE514(void* self_, void* stream) {
    char* self = (char*)self_;
    void* obj = fn_800CC6E4(fn_8005A8B4(self));
    VFN<void (*)(void*, void*, igS32)>(obj, 0x50)(obj, self, 1);
    fn_800CC054(obj);
    igU32 word = 0x312A57F2;
    writeTo(stream, &word, 4, 1);
    writeTo(stream, self + 0x30, 4, 1);
    writeTo(stream, self + 0x8, 4, 1);
    writeTo(stream, self + 0xC, 4, 1);
    writeTo(stream, self + 0x10, 4, 1);
    writeTo(stream, self + 0x14, 4, 1);
    igU32 packed = (*(igU32*)(self + 0x1C) << 24) | (*(igU32*)(self + 0x20) << 16) |
                   (*(igU32*)(self + 0x24) << 8) | *(igU32*)(self + 0x28);
    writeTo(stream, &packed, 4, 1);
    word = 0;
    writeTo(stream, &word, 4, 1);
    writeTo(stream, &word, 4, 1);
    writeTo(stream, *(void**)((char*)obj + 0x34), 1, *(igS32*)(self + 0x30));
    VFN<void (*)(void*)>(stream, 0x5C)(stream);
    release(stream);
    release(obj);
    return 1;
}

// Reads a little endian texture from the stream, then recomputes the layout
// fields from the format. Releases the stream.
extern "C" igS32 fn_800BE758(void* self_, void* stream) {
    char* self = (char*)self_;
    readFrom(stream, self + 0x30, 4, 1);
    readFrom(stream, self + 0x10, 4, 1);
    readFrom(stream, self + 0x8, 4, 1);
    readFrom(stream, self + 0xC, 4, 1);
    *(igU32*)(self + 0x30) = bswap32(*(igU32*)(self + 0x30));
    *(igU32*)(self + 0x10) = bswap32(*(igU32*)(self + 0x10));
    *(igU32*)(self + 0x8) = bswap32(*(igU32*)(self + 0x8));
    *(igU32*)(self + 0xC) = bswap32(*(igU32*)(self + 0xC));
    *(igU32*)(self + 0x14) = 1;
    void* pool = fn_8005A8B4(self);
    *(void**)(self + 0x34) = VFN<void* (*)(void*, igU32, igU32)>(pool, 0xB8)(pool, *(igU32*)(self + 0x30), 0x80);
    *(igU8*)(self + 0x3C) = 1;
    readFrom(stream, *(void**)(self + 0x34), 1, *(igS32*)(self + 0x30));
    VFN<void (*)(void*)>(stream, 0x5C)(stream);
    *(igS32*)(self + 0x2C) = fn_800CBB2C(*(igS32*)(self + 0x10));
    fn_800CC298(self);
    igS32 size = 0;
    igS32 levels = 0;
    igS32 stride = *(igS32*)(self + 0x4C);
    igS32 fmt = *(igS32*)(self + 0x2C);
    igU32 height = *(igU32*)(self + 0xC);
    igU32 width = *(igU32*)(self + 0x8);
    fn_800CB130(self, fmt, width, height, &size, &levels, &stride);
    *(igS32*)(self + 0x4C) = stride;
    *(igU32*)(self + 0xC) = height;
    *(igU32*)(self + 0x8) = width;
    igS32 v[7];
    fn_800CB780(fmt, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6]);
    *(igS32*)(self + 0x40) = v[0];
    *(igS32*)(self + 0x48) = v[1];
    *(igS32*)(self + 0x1C) = v[2];
    *(igS32*)(self + 0x20) = v[3];
    *(igS32*)(self + 0x24) = v[4];
    *(igS32*)(self + 0x28) = v[5];
    *(igS32*)(self + 0x54) = v[6];
    *(igU32*)(self + 0x18) = 0x67;
    release(stream);
    return 1;
}

// Reorders the bytes of 32-bit pixels: by one rotation when *state is 100, by
// the reverse one otherwise.
extern "C" void fn_800BE990(void* self, igU8* p, igS32 n, igS32* state) {
    (void)self;
    igS32 i;
    if (*state == 100) {
        for (i = 0; i < n; i++, p += 4) {
            igU8 b0 = p[0], b1 = p[1], b2 = p[2], b3 = p[3];
            p[0] = b3;
            p[1] = b0;
            p[2] = b1;
            p[3] = b2;
        }
    } else {
        for (i = 0; i < n; i++, p += 4) {
            igU8 b0 = p[0], b1 = p[1], b2 = p[2], b3 = p[3];
            p[0] = b1;
            p[1] = b2;
            p[2] = b3;
            p[3] = b0;
        }
    }
}
