// REL unit .text 0x140C00..0x141A78 (inside auto/tu_13f804): VV file-system
// block cache (fn_1_140C00..fn_1_14152C) followed by zlib 1.1.3 adler32,
// crc32, inflate_blocks_reset and inflate_blocks_new.
//
// Equivalent where not matching (see docs/EQUIVALENT.md).

typedef unsigned char Byte;
typedef Byte Bytef;
typedef unsigned int uInt;
typedef uInt uIntf;
typedef unsigned long uLong;
typedef void *voidpf;
typedef voidpf (*alloc_func)(voidpf, uInt, uInt);
typedef void (*free_func)(voidpf, voidpf);

struct z_stream_s {
    Bytef *next_in;
    uInt avail_in;
    uLong total_in;
    Bytef *next_out;
    uInt avail_out;
    uLong total_out;
    char *msg;
    struct internal_state *state;
    alloc_func zalloc;  // 0x20
    free_func zfree;    // 0x24
    voidpf opaque;      // 0x28
    int data_type;
    uLong adler;        // 0x30
    uLong reserved;
};
typedef z_stream_s z_stream;

struct inflate_huft_s {
    Byte exop, bits;
    uInt base;
};
struct inflate_codes_state;
typedef uLong (*check_func)(uLong, const Bytef *, uInt);

struct inflate_blocks_state {
    int mode;  // 0x00
    union {
        uInt left;
        struct {
            uInt table;
            uInt index;
            uIntf *blens;
            uInt bb;
            inflate_huft_s *tb;
        } trees;
        struct {
            inflate_codes_state *codes;
        } decode;
    } sub;                  // 0x04
    uInt last;              // 0x18
    uInt bitk;              // 0x1C
    uLong bitb;             // 0x20
    inflate_huft_s *hufts;  // 0x24
    Bytef *window;          // 0x28
    Bytef *end;             // 0x2C
    Bytef *read;            // 0x30
    Bytef *write;           // 0x34
    check_func checkfn;     // 0x38
    uLong check;            // 0x3C
};

enum { TYPE, LENS, STORED, TABLE, BTREE, DTREE, CODES };

#define ZALLOC(strm, items, size) (*(strm)->zalloc)((strm)->opaque, (items), (size))
#define ZFREE(strm, addr) (*(strm)->zfree)((strm)->opaque, (voidpf)(addr))

extern "C" void fn_1_1432E4(inflate_codes_state *c, z_stream_s *z);  // inflate_codes_free

// ---- VV file-system block cache ----
typedef signed char s8;
typedef unsigned short u16;
extern "C" {
void *memcpy(void *, const void *, unsigned long);
unsigned long strlen(const char *);
}

struct VVBlock {  // 0x10
    Byte *data;  // 0x00
    uInt id;     // 0x04, -1 = empty
    uInt lru;    // 0x08
    int len;     // 0x0C, decoded length, -1 = failed
};
struct VVSize {  // 0x0C, table at +0x34
    uInt size;
    uInt pad;
    uInt next;
};
struct VVName {  // 0x0C, table at +0x2C
    uInt hash;
    uInt pad;
    int state;  // -1 = unused
};
struct VVHandler {  // 0x10, array at +0xF4
    Byte type;
    Byte pad[11];
    int (*fn)(Byte *, uInt, Byte *, uInt *);
};
struct VVFile {  // 0x18, array at +0x128
    s8 used;
    uInt first;
    uInt cur;
    uInt boff;
    uInt pos;
    uInt size;
};
struct VVAux {  // 0x10
    void *raw;    // 0x00
    Byte *buf;    // 0x04, 0x40-aligned inside raw
    int idx;      // 0x08
    uInt size;    // 0x0C
};
struct VVMem {  // allocator callbacks
    void *(*alloc)(uInt);
    void (*free)(void *);
};
struct VV {
    void (*cb)(void *, int);  // 0x00
    int cbOn;                 // 0x04
    s8 inited;                // 0x08
    s8 flag9;                 // 0x09
    Byte pad0A[6];
    uInt pad10;
    uInt nNames;              // 0x14
    VVBlock *blocks;          // 0x18
    uInt nBlocks;             // 0x1C
    uInt counter;             // 0x20
    Byte *hdr;                // 0x24
    uInt pad28;
    VVName *names;            // 0x2C
    uInt pad30;
    VVSize *sizes;            // 0x34
    uInt *cksum;              // 0x38
    uInt *bitmap;             // 0x3C
    uInt pad40;
    char name[0x40];          // 0x44
    VVAux aux;                // 0x84
    VVMem mem;                // 0x94
    Byte pad9C[0x54];
    uInt nHandlers;           // 0xF0
    VVHandler handlers[3];    // 0xF4
    uInt pad124;
    VVFile files[16];         // 0x128
    uInt totalRead;           // 0x2A8
};
extern "C" VV lbl_1_bss_48C10;
extern "C" int lbl_1_bss_48C14;
extern "C" int lbl_1_data_1B398[];
extern "C" const Byte __lower_map[256];
extern "C" int fn_1_1408C8(uInt);
extern "C" uLong fn_1_141558(uLong adler, const Bytef *buf, uInt len);
extern "C" uLong fn_1_1416E4(uLong crc, const Bytef *buf, uInt len);

#define vv lbl_1_bss_48C10
#define VVFREE(p) { VVMem *m_ = &vv.mem; m_->free(p); }

extern "C" int fn_1_140C00(Byte *dst, uInt len, int h) {
    if (!vv.inited) return 0;
    if ((uInt)(lbl_1_data_1B398[0] + 0x10000) == 0xFFFF) return 0;
    VVFile *hd = &vv.files[h];
    if (!hd->used) return 0;
    uInt start = hd->pos;
    uInt fsize = hd->size;
    if (len + start > fsize) {
        len = fsize - start;
        if (len == 0) return 0;
    }
    uInt minLru = -1;
    int minIdx = -1;
    int i = 0;
    for (int n = vv.nBlocks; n > 0; n--, i++) {
        VVBlock *b = &vv.blocks[i];
        if (hd->cur == b->id) goto found;
        if (b->lru < minLru) {
            minLru = b->lru;
            minIdx = i;
        }
    }
    i = minIdx;
found:
    if (i < 0) return -1;
    for (;;) {
        VVBlock *b = &vv.blocks[i];
        if (b->id == hd->cur) {
            uInt boff = hd->boff;
            uInt n = b->len - boff;
            if (n > len) n = len;
            memcpy(dst + (hd->pos - start), b->data + boff, n);
            hd->pos += n;
            hd->boff += n;
            if (hd->boff == (uInt)vv.blocks[i].len) {
                hd->cur = vv.sizes[hd->cur].next;
                hd->boff = 0;
            }
            vv.blocks[i].lru = vv.counter++;
            len -= n;
            vv.totalRead += n;
            if (len == 0) break;
        }
        uInt id = hd->cur;
        vv.blocks[i].lru = vv.counter++;
        vv.blocks[i].id = id;
        uInt spC = id;
        Byte *data = vv.blocks[i].data;
        int ok = 0;
        for (int tries = 0; tries < 3; tries++) {
            int r = fn_1_1408C8(id);
            if (r >= 0) {
                if (vv.cksum != 0) {
                    if (fn_1_141558(fn_1_141558(0, 0, 0), vv.hdr, vv.sizes[id].size) != vv.cksum[id]) {
                        if (vv.flag9) vv.bitmap[id >> 5] &= ~(1u << (id & 31));
                        vv.aux.idx = -1;
                        continue;
                    }
                }
                if (r == 2) vv.bitmap[id >> 5] |= 1u << (id & 31);
                ok = 1;
                break;
            }
        }
        int result;
        uInt outsz = 0;
        if (!ok) {
            result = -1;
        } else {
            int k = 0;
            result = -1;
            for (; k < (int)vv.nHandlers; k++) {
                VVHandler *H = &vv.handlers[k];
                if (vv.hdr[4] == H->type) {
                    outsz = 0x10000;
                    if (H->fn(vv.hdr + 5, vv.sizes[spC].size - 9, data, &outsz) != 0) goto store;
                    break;
                }
            }
            if (k != (int)vv.nHandlers) {
                if (vv.cb != 0 && vv.cbOn == 1) vv.cb(&spC, 4);
                result = outsz;
            }
        }
    store:
        vv.blocks[i].len = result;
        if (vv.blocks[i].len == -1) {
            vv.blocks[i].id = -1;
            return -1;
        }
        if (vv.blocks[i].id != hd->cur) break;
    }
    return hd->pos - start;
}

extern "C" int fn_1_14103C(int h, uInt off, int whence, uInt *out) {
    if (!vv.inited) return 1;
    if ((uInt)(lbl_1_data_1B398[0] + 0x10000) == 0xFFFF) return 0xA;
    VVFile *files = vv.files;
    if (!files[h].used) return 0xA;
    switch (whence) {
    case 0:
        *out = off;
        break;
    case 1:
        *out = off + files[h].pos;
        break;
    case 2:
        *out = off + files[h].size;
        break;
    default:
        return 0xD;
    }
    if (*out > files[h].size) return 0xD;
    files[h].pos = *out;
    uInt *cur = &files[h].cur;
    VVSize *sz = vv.sizes;
    uInt n = *out >> 16;
    files[h].cur = files[h].first;
    while (n--) *cur = sz[*cur].next;
    files[h].boff = (u16)*out;
    return 0;
}

extern "C" int fn_1_141174(const char *name, Byte *exists) {
    if (!vv.inited) return 1;
    if ((uInt)(lbl_1_data_1B398[0] + 0x10000) == 0xFFFF) return 0xA;
    char *d = vv.name;
    int n = 0;
    Byte c;
    while ((s8)(c = *(const Byte *)name) != 0) {
        s8 v;
        if ((s8)c == -1) v = -1;
        else v = __lower_map[c];
        *d = v;
        n++;
        name++;
        d++;
    }
    vv.name[n] = 0;
    uLong crc = fn_1_1416E4(0, 0, 0);
    crc = fn_1_1416E4(crc, (const Bytef *)vv.name, strlen(vv.name));
    int i = 0;
    VVName *t = vv.names;
    for (uInt k = vv.nNames; k > 0; k--, i++) {
        if ((uInt)(t[i].state + 0x10000) != 0xFFFF && crc == t[i].hash) goto found;
    }
    i = -1;
found:
    if (i == -1) *exists = 0;
    else *exists = 1;
    return 0;
}

extern "C" int fn_1_1412D4(uInt n) {
    if (!vv.inited) return 1;
    if (n == vv.nBlocks) return 0;
    if (vv.blocks != 0) {
        for (uInt i = 0; i < vv.nBlocks; i++) {
            if (vv.blocks[i].data != 0) VVFREE(vv.blocks[i].data);
            vv.blocks[i].data = 0;
        }
        VVFREE(vv.blocks);
        vv.blocks = 0;
    }
    vv.nBlocks = 0;
    vv.blocks = (VVBlock *)vv.mem.alloc(n * 16);
    if (vv.blocks == 0) return 5;
    for (uInt i = 0; i < n; i++) {
        vv.blocks[i].data = (Byte *)vv.mem.alloc(0x10000);
        if (vv.blocks[i].data == 0) return 5;
        vv.blocks[i].len = 0;
        vv.blocks[i].lru = 0;
        vv.blocks[i].id = -1;
        vv.nBlocks++;
    }
    return 0;
}

extern "C" int fn_1_141454(uInt n) {
    if (!vv.inited) return 1;
    VVAux *a = &vv.aux;
    if (n == a->size) return 0;
    if (vv.aux.raw != 0) VVFREE(vv.aux.raw);
    void *raw = vv.mem.alloc(n + 0x40);
    vv.aux.raw = raw;
    if (raw == 0) return -1;
    VVAux *b = &vv.aux;
    b->idx = -1;
    b->buf = (Byte *)raw + (0x40 - ((uInt)raw & 0x3F));
    a->size = n;
    return 0;
}

extern "C" void fn_1_14151C(void (**p)(void *, int)) { vv.cb = *p; }

extern "C" int fn_1_14152C(void) {
    if (lbl_1_bss_48C14 == 0) return 0x10;
    lbl_1_bss_48C14 = 0;
    return 0;
}

// ---- adler32 (zlib 1.1.3 adler32.c) ----
#define BASE 65521
#define NMAX 5552
#define DO1(buf, i) { s1 += buf[i]; s2 += s1; }
#define DO2(buf, i) DO1(buf, i) DO1(buf, i + 1)
#define DO4(buf, i) DO2(buf, i) DO2(buf, i + 2)
#define DO8(buf, i) DO4(buf, i) DO4(buf, i + 4)
#define DO16(buf) DO8(buf, 0) DO8(buf, 8)

extern "C" uLong fn_1_141558(uLong adler, const Bytef *buf, uInt len) {
    unsigned long s1 = adler & 0xffff;
    unsigned long s2 = (adler >> 16) & 0xffff;
    int k;

    if (buf == 0) return 1L;

    while (len > 0) {
        k = len < NMAX ? len : NMAX;
        len -= k;
        while (k >= 16) {
            DO16(buf);
            buf += 16;
            k -= 16;
        }
        if (k != 0) do {
            s1 += *buf++;
            s2 += s1;
        } while (--k);
        s1 %= BASE;
        s2 %= BASE;
    }
    return (s2 << 16) | s1;
}

// ---- crc32 (zlib 1.1.3 crc32.c, table at rodata 0x16368) ----
extern "C" const uLong lbl_1_rodata_16368[256];
#define CRC_DO1(buf) crc = lbl_1_rodata_16368[((int)crc ^ (*buf++)) & 0xff] ^ (crc >> 8);
#define CRC_DO2(buf) CRC_DO1(buf) CRC_DO1(buf)
#define CRC_DO4(buf) CRC_DO2(buf) CRC_DO2(buf)
#define CRC_DO8(buf) CRC_DO4(buf) CRC_DO4(buf)

extern "C" uLong fn_1_1416E4(uLong crc, const Bytef *buf, uInt len) {
    if (buf == 0) return 0L;
    crc = crc ^ 0xffffffffL;
    while (len >= 8) {
        CRC_DO8(buf);
        len -= 8;
    }
    if (len) do {
        CRC_DO1(buf);
    } while (--len);
    return crc ^ 0xffffffffL;
}

// ---- infblock.c ----
static inline void inflate_blocks_reset(inflate_blocks_state *s, z_stream *z, uLong *c) {
    if (c != 0) *c = s->check;
    if (s->mode == BTREE || s->mode == DTREE) ZFREE(z, s->sub.trees.blens);
    if (s->mode == CODES) fn_1_1432E4(s->sub.decode.codes, z);
    s->mode = TYPE;
    s->bitk = 0;
    s->bitb = 0;
    s->read = s->write = s->window;
    if (s->checkfn != 0) z->adler = s->check = (*s->checkfn)(0L, (const Bytef *)0, 0);
}

extern "C" void fn_1_141820(inflate_blocks_state *s, z_stream *z, uLong *c) {
    inflate_blocks_reset(s, z, c);
}

extern "C" inflate_blocks_state *fn_1_1418E8(z_stream *z, check_func c, uInt w) {
    inflate_blocks_state *s;
    if ((s = (inflate_blocks_state *)ZALLOC(z, 1, sizeof(inflate_blocks_state))) == 0) return s;
    if ((s->hufts = (inflate_huft_s *)ZALLOC(z, sizeof(inflate_huft_s), 1440)) == 0) {
        ZFREE(z, s);
        return 0;
    }
    if ((s->window = (Bytef *)ZALLOC(z, 1, w)) == 0) {
        ZFREE(z, s->hufts);
        ZFREE(z, s);
        return 0;
    }
    s->end = s->window + w;
    s->checkfn = c;
    s->mode = TYPE;
    inflate_blocks_reset(s, z, 0);
    return s;
}
