// REL unit .text 0x1770B4..0x177380.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Ring-buffer read of a VV stream. The stream object (arg0's +0x94) keeps a
// buffer object at +4 (data at +4, size at +8) and a read cursor at +8 and a
// write cursor at +0xC. The available byte count is write - read when the
// write cursor is ahead, size - read + write after a wrap. The function reads
// a 4-byte value, a 2-byte value, a 4-byte value, then copies that many bytes
// to arg1 and returns it. Every read wraps at the buffer end and advances the
// cursor modulo the size (the divwu/mullw/subf sequence).
// Names are local placeholders: only offsets, call targets and the cursor
// arithmetic are verified from retail.

typedef unsigned char u8;
typedef signed int s32;

extern "C" {
void* memcpy(void* dst, const void* src, unsigned int n);
}

struct Ring {
    u8 pad00[4];
    void* base;  // 0x04
    s32 size;    // 0x08
};

struct Stream {
    u8 pad00[4];
    Ring* ring;  // 0x04
    s32 read;    // 0x08
    s32 write;   // 0x0C
};

struct Owner {
    u8 pad00[0x94];
    Stream* stream;  // 0x94
};

static inline s32 ringAvailable(Stream* s) {
    Ring* r = s->ring;
    s32 w = s->write;
    s32 rd = s->read;
    if (w >= rd) {
        return w - rd;
    }
    return (r->size - rd) + w;
}

// Copy n bytes out of the ring, wrapping at the buffer end, then advance the
// read cursor by n modulo the size.
static inline void ringRead(Stream* s, u8* dst, s32 n) {
    Ring* r = s->ring;
    s32 avail = r->size - s->read;
    if (avail > n) {
        avail = n;
    }
    memcpy(dst, (u8*) r->base + s->read, avail);
    s32 src = s->read + avail;
    if (src >= r->size) {
        src = 0;
    }
    s32 rest = n - avail;
    if (rest != 0) {
        memcpy(dst + avail, (u8*) r->base + src, rest);
    }
    s->read = (s->read + n) % r->size;
}

extern "C" s32 fn_1_1770B4(Owner* self, u8* out, s32 unused, u8* scratch) {
    Stream* s = self->stream;
    if (ringAvailable(s) == 0) {
        return 0;
    }
    ringRead(s, scratch, 4);
    ringRead(s, scratch + 4, 2);
    s32 value;
    ringRead(s, (u8*) &value, 4);
    ringRead(s, out, value);
    return value;
}
