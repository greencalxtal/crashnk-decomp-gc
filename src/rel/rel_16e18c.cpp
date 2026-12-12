// REL unit .text 0x16E18C..0x16E3E8 and 0x16E650..0x16E860.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// VV network stream readers. Both functions pull one 0x18-byte record header
// out of a ring buffer (the +0x3C / +0x40 stream of the object, buffer at +4
// with data +4 and size +8, read cursor +8, write cursor +0xC) and, when the
// header's first word is at or below lbl_1_bss_49064->0x9E8, consume the
// header and the payload of header.size bytes.
// fn_1_16E18C sends one local record first (fn_1_16E860 through the +0x3C
// stream when the +4 object reports a non-zero size), then reads one record
// into arg1 and writes the header's +0xC word and +0x10 s16 to arg3,
// returning the payload size. fn_1_16E650 loops over the +0x40 stream, each
// record delivered through the +4 object's vtable slot 0x18 with the header
// size, second word, timestamp pointer and kind byte. With the +0x20 byte
// clear they forward to slot 0x14 instead.
// Names are local placeholders: only offsets, slots and call targets are
// verified from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef signed char s8;

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
void fn_1_1789D0(void* out);
void fn_1_16E860(void* self, void* stream, u32 limit, void* out, u32 size, s32 arg2,
                 void* info, s8 kind);
}

struct Global {
    u8 pad0000[0x9E8];
    u32 limit;  // 0x9E8
};

extern "C" Global* lbl_1_bss_49064;

struct Ring {
    u8 pad00[4];
    u8* base;   // 0x04
    u32 size;   // 0x08
};

struct Stream {
    u8 pad00[4];
    Ring* ring;  // 0x04
    u32 read;    // 0x08
    u32 write;   // 0x0C
};

struct StreamHolder {
    u8 pad00[4];
    Stream* stream;  // 0x04
};

struct Vt {
    u8 pad00[0x14];
    u32 (*m14)(void* self);                                  // 0x14
    void (*m18)(void* self, void* out, u32 size, u32 w2,
                void* stamp, u8 kind);                       // 0x18
};

struct Inner {
    u8 pad00[4];
    Vt* vt;  // 0x04
};

struct Obj {
    u8 pad00[4];
    Inner* inner;   // 0x04
    u8 pad08[0x18];
    u8 flag20;      // 0x20
    u8 pad21[0x1B];
    StreamHolder* stream3C;  // 0x3C
    StreamHolder* stream40;  // 0x40
    void* out44;              // 0x44
};

struct Header {
    u32 w0;      // 0x00
    u32 size;    // 0x04
    u32 w2;      // 0x08
    u32 w3;      // 0x0C
    s16 kind;    // 0x10
    u8 kind14;   // 0x14
    u8 pad15[3];
};

struct Info {
    u32 stamp;  // 0x00
    s16 kind;   // 0x04
};

static inline u32 ringAvailable(Stream* s) {
    Ring* r = s->ring;
    u32 w = s->write;
    u32 rd = s->read;
    if (w >= rd) {
        return w - rd;
    }
    return (r->size - rd) + w;
}

static inline void ringRead(Stream* s, u8* dst, u32 n) {
    Ring* r = s->ring;
    u32 avail = r->size - s->read;
    if (avail > n) {
        avail = n;
    }
    memcpy(dst, r->base + s->read, avail);
    u32 src = s->read + avail;
    if (src >= r->size) {
        src = 0;
    }
    u32 rest = n - avail;
    if (rest != 0) {
        memcpy(dst + avail, r->base + src, rest);
    }
    s->read = (s->read + n) % r->size;
}

// Read a 0x18-byte header; returns 1 when one is available and accepted.
static inline u32 ringReadHeader(Stream* s, Header* h, u32 limit) {
    if (ringAvailable(s) == 0) {
        return 0;
    }
    ringRead(s, (u8*)h, 0x18);
    if (h->w0 > limit) {
        return 0;
    }
    s->read = (s->read + 0x18) % s->ring->size;
    return 1;
}

extern "C" u32 fn_1_16E18C(Obj* self, u8* out, s32 arg2, Info* info) {
    if (self->flag20 == 0) {
        Inner* in = self->inner;
        return in->vt->m14(in);
    }
    u32 limit = lbl_1_bss_49064->limit;
    u32 size = self->inner->vt->m14(self->inner);
    if (size != 0) {
        fn_1_16E860(self, self->stream3C, limit, out, size, arg2, info, 0);
    }
    Header h;
    fn_1_1789D0((u8*)&h + 0x0C);
    Stream* s = self->stream3C->stream;
    if (!ringReadHeader(s, &h, limit)) {
        return 0;
    }
    ringRead(s, out, h.size);
    info->stamp = h.w3;
    info->kind = h.kind;
    return h.size;
}
