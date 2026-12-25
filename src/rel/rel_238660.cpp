// REL unit .text 0x238660..0x2388B0 (tu_238660).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): a buffered stream pair.
//  - fn_1_238660 writes n bytes through a ring buffer: the direct copy when
//    they fit, otherwise a full-buffer copy, the virtual flush at vtable
//    +0xC, and a retry; a short flush sets the error flag (+8) bit 2.
//  - fn_1_238788 is the mirror reader: virtual refill at vtable +0x10, a
//    short or empty read sets bit 1.
// The copies are memcpy (fn_1_2396A0). Offsets and vtable slots follow the
// retail asm (build/GCNE7D/main_rel/asm/auto/tu_238660.s).

typedef unsigned int u32;

extern "C" void fn_1_2396A0(void*, const void*, u32);   // memcpy wrapper

struct Stream {
    void** vt;   // +0
    u32 pad0;    // +4
    u32 flags;   // +8
};

struct Writer : Stream {
    char pad1[0x10];
    char* buf;   // +0x1C
    u32 pos;     // +0x20
    u32 cap;     // +0x24
    u32 total;   // +0x28
};

struct Reader : Stream {
    char* buf;   // +0xC
    u32 pos;     // +0x10
    u32 len;     // +0x14
    u32 avail;   // +0x18
};

extern "C" u32 fn_1_238660(Writer* w, const char* src, u32 n) {
    if (w->flags != 0)
        return 0;
    if (w->total != 0) {
        u32 done = 0;
        for (;;) {
            if (n - done <= w->cap - w->pos) {
                fn_1_2396A0(w->buf + w->pos, src + done, n - done);
                w->pos += n - done;
                return n;
            }
            fn_1_2396A0(w->buf + w->pos, src + done, w->cap - w->pos);
            done += w->cap - w->pos;
            u32 r = ((u32 (*)(Writer*, char*, u32))w->vt[3])(w, w->buf, w->total);
            w->pos = 0;
            if (r != w->total) {
                w->flags |= 2;
                return done;
            }
        }
    }
    u32 r = ((u32 (*)(Writer*, const char*, u32))w->vt[3])(w, src, n);
    if (r != n)
        w->flags |= 2;
    return r;
}

extern "C" u32 fn_1_238788(Reader* r, char* dst, u32 n) {
    if (r->flags != 0)
        return 0;
    if (r->avail != 0) {
        u32 done = 0;
        for (;;) {
            if (n - done <= r->len - r->pos) {
                fn_1_2396A0(dst + done, r->buf + r->pos, n - done);
                r->pos += n - done;
                return n;
            }
            fn_1_2396A0(dst + done, r->buf + r->pos, r->len - r->pos);
            done += r->len - r->pos;
            u32 got = ((u32 (*)(Reader*, char*, u32))r->vt[4])(r, r->buf, r->avail);
            r->len = got;
            r->pos = 0;
            if (got == 0) {
                r->flags |= 1;
                return done;
            }
        }
    }
    u32 got = ((u32 (*)(Reader*, char*, u32))r->vt[4])(r, dst, n);
    if (got != n)
        r->flags |= 1;
    return got;
}
