// REL unit .text 0x2B100C..0x2B1AB8 (carved from auto/tu_2b100c): a
// backwards-growing byte buffer {cap, len, buf} and its writers.  Bytes are
// stored from the end of the buffer downwards (buf + cap - len - 1), and the
// buffer doubles when len reaches cap (copy the old cap bytes to the end of
// the new block, then free the old one).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct RevBuf {
    s32 cap;
    s32 len;
    u8 *buf;
} RevBuf;

extern "C" {
void *fn_1_236CD0(s32 size, s32 align);
void fn_1_236D24(void *ptr);
void fn_1_2396A0(void *dst, void *src, s32 n);

u8 *fn_1_2B100C(RevBuf *s);
void fn_1_2B108C(RevBuf *s, u8 a, u32 b);
void fn_1_2B12FC(RevBuf *s, u32 a);
void fn_1_2B1484(RevBuf *s, u8 a, u32 b);
void fn_1_2B1684(RevBuf *s, u8 a, s32 b);
void fn_1_2B1814(RevBuf *s, u8 a, u8 b);
void fn_1_2B1928(RevBuf *s, u8 a, u8 b);
void fn_1_2B19C8(RevBuf *s, u8 a);
RevBuf *fn_1_2B1A64(RevBuf *s, s32 size);
}

static inline void revbuf_put(RevBuf *s, u8 v) {
    s->buf[s->cap - s->len - 1] = v;
    s->len++;
    if (s->len >= s->cap) {
        u8 *nb = (u8 *)fn_1_236CD0(s->cap * 2, 0x15);
        fn_1_2396A0(nb + s->cap, s->buf, s->cap);
        s->cap *= 2;
        fn_1_236D24(s->buf);
        s->buf = nb;
    }
}

// Compact the buffer to exactly len bytes and reset it.  The new block is
// returned, not stored in the struct.
u8 *fn_1_2B100C(RevBuf *s) {
    u8 *nb;
    s32 len = s->len;
    nb = (u8 *)fn_1_236CD0(len, 0x15);
    fn_1_2396A0(nb, s->buf + (s->cap - s->len), len);
    fn_1_236D24(s->buf);
    s->len = 0;
    s->cap = len;
    return nb;
}

// Store a 5-byte record: a, then b big-endian.
void fn_1_2B108C(RevBuf *s, u8 a, u32 b) {
    revbuf_put(s, b);
    revbuf_put(s, b >> 8);
    revbuf_put(s, b >> 16);
    revbuf_put(s, b >> 24);
    revbuf_put(s, a);
}

// Store a as a 24-bit big-endian value.
void fn_1_2B12FC(RevBuf *s, u32 a) {
    revbuf_put(s, a);
    revbuf_put(s, a >> 8);
    revbuf_put(s, a >> 16);
}

// Store a 5-byte record: a, then b big-endian.
void fn_1_2B1484(RevBuf *s, u8 a, u32 b) {
    revbuf_put(s, b);
    revbuf_put(s, b >> 8);
    revbuf_put(s, b >> 16);
    revbuf_put(s, a);
}

// Store a, then b as a 16-bit big-endian value.
void fn_1_2B1684(RevBuf *s, u8 a, s32 b) {
    revbuf_put(s, b);
    revbuf_put(s, b >> 8);
    revbuf_put(s, a);
}

// Store a, then b.
void fn_1_2B1814(RevBuf *s, u8 a, u8 b) {
    revbuf_put(s, b);
    revbuf_put(s, a);
}

// Store the low byte of a + b.
void fn_1_2B1928(RevBuf *s, u8 a, u8 b) {
    revbuf_put(s, a + b);
}

// Store a.
void fn_1_2B19C8(RevBuf *s, u8 a) {
    revbuf_put(s, a);
}

// Construct a buffer of the given size.
RevBuf *fn_1_2B1A64(RevBuf *s, s32 size) {
    s->buf = (u8 *)fn_1_236CD0(size, 0x15);
    s->cap = size;
    s->len = 0;
    return s;
}
