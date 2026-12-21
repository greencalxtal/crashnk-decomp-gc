// CRI MPS (MPEG system) helpers (.text 0x801B1880..0x801B1BFC): stream-id
// classifiers and accessors of the demuxer context. Flags: cflags_engine in
// configure.py (GC/2.7).
//
// The context is reached by fixed byte offsets; it is valid while its state
// word (+0) is not 1 (1 = free pool entry, see cri_801b1c04.cpp).

extern "C" {
int fn_801B1DEC(void* ctx);
int fn_801B1ED0(void* ctx, int code);
}

struct W8 { int w[8]; };
struct Q { char pad[0x40]; W8 w; };
struct W3 { int w[3]; };

// word-wise copy (a struct assignment becomes a counted loop)
static inline void copy8(W8* d, const W8* s) {
    d->w[0] = s->w[0]; d->w[1] = s->w[1]; d->w[2] = s->w[2]; d->w[3] = s->w[3];
    d->w[4] = s->w[4]; d->w[5] = s->w[5]; d->w[6] = s->w[6]; d->w[7] = s->w[7];
}

// MPEG start code: big-endian 32-bit value read bytewise (order neutral).
static inline int startCode(const unsigned char* p) {
    return (((p[0] << 8 | p[1]) << 8 | p[2]) << 8) | p[3];
}

// Returns the stream class bit of an MPEG-PS start code.
#define CLASSIFY                                                            \
    int code = startCode(p);                                                \
    switch (code) {                                                         \
    case 0x1B9: return 0x80000;                                             \
    case 0x1BA: return 0x10000;                                             \
    case 0x1BB: return 0x20000;                                             \
    case 0x1BC: break;                                                      \
    case 0x1BD:                                                             \
    case 0x1BE:                                                             \
    case 0x1BF: return 0x40000;                                             \
    }                                                                       \
    if (code >= 0x1C0 && code <= 0x1EF) return 0x40000;                     \
    return 0;

extern "C" {

int fn_801B1880(const unsigned char* p) {
    CLASSIFY
}

int fn_801B1918(const unsigned char* p) {
    CLASSIFY
}

// copy 32 bytes at +0xA0
int fn_801B19B0(char* ctx, W8* out) {
    if (fn_801B1DEC(ctx)) return fn_801B1ED0(0, -0xFDFDFD);
    copy8(out, (W8*)(ctx + 0xA0));
    return 0;
}

int fn_801B1A48(char* ctx, W8* out) {
    if (fn_801B1DEC(ctx)) return fn_801B1ED0(0, -0xFDFDFE);
    copy8(out, (W8*)(ctx + 0x20));
    return 0;
}

int fn_801B1AE0(char* ctx, W8* out, int i) {
    if (fn_801B1DEC(ctx)) return fn_801B1ED0(0, -0xFDFDFE);
    copy8(out, &((Q*)(ctx + i * 32))->w);
    return 0;
}

int fn_801B1B8C(char* ctx, W3* out) {
    if (fn_801B1DEC(ctx)) return fn_801B1ED0(0, -0xFDFDFF);
    *out = *(W3*)(ctx + 0x14);
    return 0;
}

}
