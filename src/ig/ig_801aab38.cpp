// DOL .text 0x801AAB38..0x801AADAC: channel ring transfer and reset
// (fn_801AAB38, fn_801AACEC, fn_801AAD48, fn_801AADA0). The Chan layout is
// shared with ig_801aadb4.cpp (0x40-byte channels in lbl_80271514).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

extern "C" {
void fn_801AA048(void);
void fn_801AA094(void);
}

typedef void (*ChanCb)(void*, int);

struct Span {
    char* ptr;
    int n;
};

struct Chan {
    void* vt0;    // 0x00 lbl_8022D4F0
    int flag;     // 0x04 in use
    void* vt8;    // 0x08 lbl_801EAE68
    int avail1;   // 0x0C
    int avail0;   // 0x10
    int pos0;     // 0x14 ring read position, mode 0
    int pos1;     // 0x18 ring read position, mode 1
    char* base;   // 0x1C
    int size;     // 0x20 ring length
    int cap;      // 0x24
    int cnt0;     // 0x28
    int pad2c;    // 0x2C
    int cnt1;     // 0x30
    int pad34;    // 0x34
    ChanCb cb;    // 0x38
    void* cbctx;  // 0x3C
};

/* Hands out up to `limit` bytes from one side of the ring; the mode 0 and
 * mode 1 retail bodies are identical apart from the fields they touch. */
static void chan_take(Chan* c, int* pos, int* avail, int* acc, int limit, Span* out) {
    int n = *avail;
    int room = c->cap + c->size - *pos;
    if (n >= room)
        n = room;
    out->n = n;
    if (out->n >= limit)
        out->n = limit;
    out->ptr = c->base + *pos;
    *pos = (*pos + out->n) % c->size;
    *avail -= out->n;
    *acc += out->n;
}

extern "C" void fn_801AAB38(Chan* c, int mode, int limit, Span* out) {
    fn_801AA094();
    if (mode == 0) {
        chan_take(c, &c->pos0, &c->avail0, &c->cnt0, limit, out);
    } else if (mode == 1) {
        chan_take(c, &c->pos1, &c->avail1, &c->cnt1, limit, out);
    } else {
        out->ptr = 0;
        out->n = 0;
        if (c->cb)
            c->cb(c->cbctx, -3);
    }
    fn_801AA048();
}

extern "C" int fn_801AACEC(Chan* c, int which) {
    if (which == 1)
        return c->avail1;
    if (which == 0)
        return c->avail0;
    if (c->cb)
        c->cb(c->cbctx, -3);
    return 0;
}

extern "C" void fn_801AAD48(Chan* c) {
    fn_801AA094();
    c->avail1 = 0;
    c->avail0 = c->size;
    c->pos0 = 0;
    c->pos1 = 0;
    c->cnt0 = 0;
    c->pad2c = 0;
    c->cnt1 = 0;
    c->pad34 = 0;
    fn_801AA048();
}

extern "C" void fn_801AADA0(Chan* c, ChanCb cb, void* ctx) {
    c->cb = cb;
    c->cbctx = ctx;
}
