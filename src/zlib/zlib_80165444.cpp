// DOL unit .text 0x80165444..0x80165658: zlib 1.1.3 inftrees.c
// inflate_trees_fixed, infutil.c inflate_flush and zutil.c zcalloc/zcfree.
// Flags: cflags_zlib.

extern "C" void *memcpy(void *, const void *, unsigned long);

typedef unsigned char Byte;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef unsigned char inflate_huft;

struct ZStream {
    Byte *next_in;       // 0x00
    uInt avail_in;       // 0x04
    uLong total_in;      // 0x08
    Byte *next_out;      // 0x0C
    uInt avail_out;      // 0x10
    uLong total_out;     // 0x14
    char *msg;           // 0x18
    void *state;         // 0x1C
    void *zalloc;        // 0x20
    void *zfree;         // 0x24
    void *opaque;        // 0x28
    int data_type;       // 0x2C
    uLong adler;         // 0x30
};

struct InflBlocks {
    Byte _00[0x28];
    Byte *window;        // 0x28
    Byte *end;           // 0x2C
    Byte *read;          // 0x30
    Byte *write;         // 0x34
    uLong (*checkfn)(uLong, const Byte *, uInt);  // 0x38
    uLong check;         // 0x3C
};

extern "C" {
__declspec(section ".sdata2") extern const uInt lbl_802973A8;  // fixed_bl
__declspec(section ".sdata2") extern const uInt lbl_802973AC;  // fixed_bd
extern inflate_huft lbl_802231F8[];  // fixed_tl
extern inflate_huft lbl_802241F8[];  // fixed_td
void *fn_80074008(uInt items, uInt size);  // calloc
void free(void *ptr);
}

extern "C" int fn_80165444(uInt *bl, uInt *bd, inflate_huft **tl, inflate_huft **td) {
    *bl = lbl_802973A8;
    *bd = lbl_802973AC;
    *tl = lbl_802231F8;
    *td = lbl_802241F8;
    return 0;
}

extern "C" int fn_80165474(InflBlocks *s, ZStream *z, int r) {
    uInt n;
    Byte *p;
    Byte *q;

    p = z->next_out;
    q = s->read;
    n = (uInt)((q <= s->write ? s->write : s->end) - q);
    if (n > z->avail_out)
        n = z->avail_out;
    if (n && r == -5)
        r = 0;
    z->avail_out -= n;
    z->total_out += n;
    if (s->checkfn != 0)
        z->adler = s->check = (*s->checkfn)(s->check, q, n);
    memcpy(p, q, n);
    p += n;
    q += n;
    if (q == s->end) {
        q = s->window;
        if (s->write == s->end)
            s->write = s->window;
        n = (uInt)(s->write - q);
        if (n > z->avail_out)
            n = z->avail_out;
        if (n && r == -5)
            r = 0;
        z->avail_out -= n;
        z->total_out += n;
        if (s->checkfn != 0)
            z->adler = s->check = (*s->checkfn)(s->check, q, n);
        memcpy(p, q, n);
        p += n;
        q += n;
    }
    z->next_out = p;
    s->read = q;
    return r;
}

extern "C" void *fn_801655FC(void *opaque, uInt items, uInt size) {
    return fn_80074008(items, size);
}

extern "C" void fn_80165624(void *opaque, void *ptr) {
    free(ptr);
    if (opaque)
        return;
}
