// CRI MPS/GC MPEG-1 decoder (.text 0x801B4E7C..0x801B58E8): the DC-only
// picture slice loop, the start-code scanners and classifier, a slice probe
// and the error reporter. Surrounding range: CRI middleware (docs/CENSUS.md).
// Flags: cflags_engine in configure.py (GC/2.7).
//
// `self` is the big CRI decoder context, reached by fixed byte offsets. The
// bit reader (window word, next word, bits consumed, pointer to the following
// word) is described in cri_801b34b8.cpp; stream words are big-endian, as in
// retail.

typedef unsigned int u32;
typedef unsigned char u8;

struct Range {
    int a, b;
};

// Stream object: vtable slots 0x18 (get a range), 0x1C (put back the tail)
// and 0x20 (put back the head).
struct Stream;
struct StreamVtbl {
    void* unk0[6];
    void (*get)(Stream* s, int mode, int n, Range* out);
    void (*putTail)(Stream* s, int mode, Range* r);
    void (*putHead)(Stream* s, int mode, Range* r);
};
struct Stream {
    StreamVtbl* vt;
};

// The part of the decoder context the slice loop reaches by name.
struct Ctx {
    char pad0[0x12C8];
    Range window;
};

typedef void (*ErrFn)(void* arg, int code);
struct ErrState {
    ErrFn fn;
    void* arg;
    int code;
    int unkC;
    int unk10;
};

extern "C" {
extern ErrState lbl_8027DE38;
extern short lbl_8022D830[];
extern short* lbl_8027F918;
extern short* lbl_8027F91C;

void fn_801AB328(void* src, int n, void* dst, void* rest);
int fn_801B6274(void* stream);
int fn_801B7C28(void* self);
int fn_801B5438(const void* p);
}

#define W(b, off) (*(int*)((char*)(b) + (off)))
#define CALL(b, off) (*(void (**)(void*))((char*)(b) + (off)))(b)

#define BIT_SKIP(n)          \
    do {                     \
        pos += (n);          \
        if (pos >= 32) {     \
            pos -= 32;       \
            w0 = w1 << pos;  \
            w1 = *ptr++;     \
        } else {             \
            w0 <<= (n);      \
        }                    \
    } while (0)

// peek n bits into v
#define BIT_PEEK(v, n)                                 \
    v = w0 >> (32 - (n));                              \
    if (pos > 32 - (n)) v |= w1 >> (64 - (n) - pos)

// read one bit into v
#define BIT_READ1(v)         \
    v = w0 >> 31;            \
    if (pos == 31) {         \
        w0 = w1;             \
        w1 = *ptr++;         \
        pos = 0;             \
    } else {                 \
        w0 <<= 1;            \
        pos++;               \
    }

// read n bits into v (at most one refill)
#define BIT_READ(v, n)                       \
    if (pos >= 32 - (n)) {                   \
        pos -= 32 - (n);                     \
        if (pos != 0) {                      \
            w0 |= w1 >> ((n) - pos);         \
            v = w0 >> (32 - (n));            \
            w0 = w1 << pos;                  \
        } else {                             \
            v = w0 >> (32 - (n));            \
            w0 = w1;                         \
        }                                    \
        w1 = *ptr++;                         \
    } else {                                 \
        v = w0 >> (32 - (n));                \
        w0 <<= (n);                          \
        pos += (n);                          \
    }

// start the reader at the window's first byte plus `bits`
#define BIT_LOAD(bits)                  \
    addr = (u32)self->window.a;        \
    ptr = (u32*)(addr & ~3u);           \
    pos = (int)(addr - (u32)ptr) * 8;   \
    w0 = ptr[0] << pos;                 \
    w1 = ptr[1];                        \
    ptr += 2;                           \
    BIT_SKIP(bits)

extern "C" {

// Retail fn_801B4E7C: slice loop of a DC-only (D) picture: macroblock address
// increment (escape 0x23, stuffing 0x22, error 0x24), optional quantiser
// scale, the two macroblock callbacks (+0x29C, +0x2A4) and the row counter
// hook. Same skeleton as fn_801B3D4C, without the end-of-macroblock bit.
int fn_801B4E7C(Ctx* self, Stream* stream) {
    u32 w0, w1, addr;
    int pos;
    u32* ptr;
    char* end;

    stream->vt->get(stream, 1, 0x7FFFFFFF, &self->window);
    BIT_LOAD(W(self, 0x12D0));
    for (;;) {
        u32 v;
        u32 inc;
        int bits, used;

        BIT_PEEK(v, 23);
        if (v == 0) break;
        inc = (u32)W(self, 0x308);
        for (;;) {
            u32 code;
            int e, val;
            BIT_PEEK(code, 12);
            if ((code >> 8) == 0)
                e = lbl_8027F91C[code];
            else
                e = lbl_8027F918[code >> 6];
            BIT_SKIP(e & 0xF);
            val = ((e >> 2) & 0xFF) >> 2;
            if (val == 0x22) continue;
            if (val == 0x23) {
                W(self, 0x308) += 0x21;
                continue;
            }
            if (val == 0x24) {
                inc = (u32)-2;
                break;
            }
            W(self, 0x308) += val;
            W(self, 0x310) = (int)((u32)e >> 10);
            if (W(self, 0x308) > W(self, 0x30C))
                inc = (u32)-2;
            else
                inc = (u32)W(self, 0x308) - inc;
            break;
        }
        if (inc == (u32)-2) break;
        if (W(self, 0x310) & 0x10) {
            u32 q;
            BIT_READ(q, 5);
            W(self, 0x2BC) = (int)q;
        }
        W(self, 0) = (int)w0;
        W(self, 4) = (int)w1;
        W(self, 8) = pos;
        W(self, 0xC) = (int)ptr;
        CALL(self, 0x29C);
        CALL(self, 0x2A4);
        if (--W(self, 0x12F4) <= 0) {
            W(self, 0x12F4) = W(self, 0x1AC);
            (*(void (**)(int))((char*)self + 0x1B0))(W(self, 0x1B4));
        }
        w0 = (u32)W(self, 0);
        w1 = (u32)W(self, 4);
        pos = W(self, 8);
        ptr = (u32*)W(self, 0xC);
        // fewer than 0x800 bytes left: hand the consumed part back and
        // restart the reader on the next window
        bits = pos & 7;
        end = (char*)ptr + ((pos - bits + 7) >> 3);
        used = (int)(end - 8) - self->window.a;
        if (self->window.b - used <= 0x800) {
            Range rest;
            fn_801AB328(&self->window, used, &self->window, &rest);
            stream->vt->putHead(stream, 0, &self->window);
            stream->vt->putTail(stream, 1, &rest);
            stream->vt->get(stream, 1, 0x7FFFFFFF, &self->window);
            BIT_LOAD(bits);
        }
    }
    {
        Range rest;
        W(self, 0x12D0) = pos & 7;
        end = (char*)ptr + ((pos - W(self, 0x12D0) + 7) >> 3);
        fn_801AB328(&self->window, (int)(end - 8) - self->window.a, &self->window, &rest);
        stream->vt->putHead(stream, 0, &self->window);
        stream->vt->putTail(stream, 1, &rest);
    }
    return fn_801B6274(stream);
}

// Retail fn_801B524C: first start code in p[0..len) whose class is in `mask`,
// or NULL.
const signed char* fn_801B524C(const signed char* p, int len, int mask) {
    const signed char* end = p + len;
    int state = 0;
    while (p < end) {
        int c = (u8)*p++;
        switch (state) {
        case 0:
            if ((signed char)c == 0) state = 1;
            break;
        case 1:
            if ((signed char)c == 0)
                state = 2;
            else
                state = 0;
            break;
        case 2:
            if ((signed char)c == 1)
                state = 3;
            else if ((signed char)c != 0)
                state = 0;
            break;
        case 3:
            if (mask & fn_801B5438(p - 4)) return p - 4;
            state = 0;
            break;
        }
    }
    return 0;
}

// Retail fn_801B5338: last start code in the `len` bytes before `p` whose
// class is in `mask`, or NULL.
const signed char* fn_801B5338(const signed char* p, int len, int mask) {
    const signed char* begin = p - len;
    int state = 0;
    while (begin < p) {
        int c = (u8)*--p;
        switch (state) {
        case 0:
            state = 1;
            break;
        case 1:
            if ((signed char)c == 1) state = 2;
            break;
        case 2:
            if ((signed char)c == 0)
                state = 3;
            else if ((signed char)c != 1)
                state = 1;
            break;
        case 3:
            if ((signed char)c == 0) {
                if (mask & fn_801B5438(p)) return p;
                state = 0;
            } else if ((signed char)c != 1) {
                state = 1;
            } else {
                state = 2;
            }
            break;
        }
    }
    return 0;
}

// Retail fn_801B5438: class bit of an MPEG video start code (picture 4, first
// slice 3, other slices 1, user data 0x20, sequence 0x40, extension 0x10,
// sequence end 0x80, group 8).
int fn_801B5438(const void* start) {
    const u8* p = (const u8*)start;
    int code = p[0] << 8 | p[1];
    code <<= 8;
    code |= p[2];
    code <<= 8;
    code |= p[3];
    if (code == 0x100) return 4;
    if (code == 0x101) return 3;
    if (code > 0x101 && code <= 0x1AF) return 1;
    if (code == 0x1B2) return 0x20;
    if (code == 0x1B3) return 0x40;
    if (code == 0x1B5) return 0x10;
    if (code == 0x1B7) return 0x80;
    switch (code) {
    case 0x1B8:
        return 8;
    default:
        return 0;
    }
}

// Retail fn_801B54E8: does p[0..len) start with an "empty" P slice of `count`
// macroblocks? First slice code, any quantiser, no extra bit, a first
// macroblock (increment 1) with a zero vector, the escapes and increment code
// (lbl_8022D830: code << 8 | length) that skip to the last one, and that
// last macroblock.
bool fn_801B54E8(const u8* p, int len, int count) {
    u32 w0, w1, v;
    int pos, e, n;
    u32* ptr = (u32*)((u32)p & ~3u);

    pos = (int)((u32)p - (u32)ptr) * 8;
    w0 = ptr[0] << pos;
    w1 = ptr[1];
    if (pos != 0) {
        v = w0 | (w1 >> (32 - pos));
        w0 = w1 << pos;
    } else {
        v = w0;
        w0 = w1;
    }
    w1 = ptr[2];
    ptr += 3;
    if (v != 0x101) return false;

    BIT_READ(v, 5);
    BIT_READ1(v);
    if (v != 0) return false;
    BIT_READ1(v);
    if (v == 0) return false;

#define SKIP_TYPE()                 \
    BIT_PEEK(v, 6);                 \
    switch ((int)v) {               \
    case 0x16:                      \
    case 0x17:                      \
        BIT_SKIP(5);                \
        break;                      \
    case 0xB:                       \
        BIT_SKIP(6);                \
        break;                      \
    default:                        \
        return false;               \
    }
    SKIP_TYPE();
    n = count - 1;
    do {
        BIT_PEEK(v, 11);
        if (v != 8) break;
        BIT_SKIP(11);
        n -= 33;
    } while (n > 33);
    if (n <= 0 || n > 33) return false;

    e = lbl_8022D830[n];
    n = e & 0xFF;
    BIT_READ(v, n);
    if (v != (u32)e >> 8) return false;
    SKIP_TYPE();
#undef SKIP_TYPE
    ptr = (u32*)((char*)ptr + ((pos + 7) >> 3));
    return (int)ptr - 8 - (int)p <= len;
}

// Retail fn_801B57D4: record an error code in `self`, or in the global state
// when self is NULL, call its handler and return the code.
int fn_801B57D4(void* self, int code) {
    if (self == 0) {
        lbl_8027DE38.code = code;
        if (code != 0 && lbl_8027DE38.fn != 0) lbl_8027DE38.fn(lbl_8027DE38.arg, code);
    } else {
        ErrState* s = (ErrState*)((char*)self + 0x220);
        s->code = code;
        if (code != 0 && s->fn != 0) s->fn(s->arg, code);
    }
    return code;
}

// Retail fn_801B585C: install the error handler of `self`.
int fn_801B585C(void* self, ErrFn fn, void* arg) {
    if (fn_801B7C28(self) != 0) return fn_801B57D4(0, (int)0xFF030203);
    ((ErrState*)((char*)self + 0x220))->fn = fn;
    ((ErrState*)((char*)self + 0x220))->arg = arg;
    return 0;
}
}
