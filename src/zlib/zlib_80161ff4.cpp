// DOL unit .text 0x80161FF4..0x8016338C: zlib 1.1.3 adler32, crc32,
// deflateEnd, inflate_blocks_reset, inflate_blocks_new and inflate_blocks
// (the copy in main.dol). Same sources as src/rel/rel_140c00.cpp and
// rel_141a78.cpp. Flags: cflags_zlib.

typedef unsigned char Byte;
typedef Byte Bytef;
typedef unsigned int uInt;
typedef uInt uIntf;
typedef unsigned long uLong;
typedef uLong uLongf;
typedef unsigned short ush;
typedef void *voidpf;

#define Z_NULL 0
#define Z_OK 0
#define Z_STREAM_END 1
#define Z_NEED_DICT 2
#define Z_ERRNO (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR (-3)
#define Z_MEM_ERROR (-4)
#define Z_BUF_ERROR (-5)
#define Z_VERSION_ERROR (-6)
#define Z_FINISH 4
#define Z_DEFLATED 8
#define PRESET_DICT 0x20
#define DEF_WBITS 15
#define ZLIB_VERSION "1.1.3"
#define FAR
#define BMAX 15
#define MANY 1440
#define MAXBITS 15
#define N_MAX 288
#define exop word.what.Exop
#define bits word.what.Bits

#define Assert(exp, msg)
struct internal_state;

typedef voidpf (*alloc_func)(voidpf, uInt, uInt);
typedef void (*free_func)(voidpf, voidpf);

struct z_stream_s {
    Bytef *next_in;   // 0x00
    uInt avail_in;    // 0x04
    uLong total_in;   // 0x08
    Bytef *next_out;  // 0x0C
    uInt avail_out;   // 0x10
    uLong total_out;  // 0x14
    char *msg;        // 0x18
    struct internal_state *state;  // 0x1C
    alloc_func zalloc;             // 0x20
    free_func zfree;               // 0x24
    voidpf opaque;                 // 0x28
    int data_type;                 // 0x2C
    uLong adler;                   // 0x30
    uLong reserved;                // 0x34
};
typedef struct z_stream_s z_stream;
typedef z_stream *z_streamp;

typedef struct inflate_huft_s inflate_huft;
struct inflate_huft_s {
    union {
        struct {
            Byte Exop;
            Byte Bits;
        } what;
        uInt pad;
    } word;
    uInt base;
};

struct inflate_codes_state;
typedef struct inflate_codes_state inflate_codes_statef;

struct inflate_blocks_state;
typedef struct inflate_blocks_state inflate_blocks_statef;

typedef uLong (*check_func)(uLong, const Bytef *, uInt);

// infutil.h
struct inflate_blocks_state {
    int mode;  // 0x00
    union {
        uInt left;
        struct {
            uInt table;
            uInt index;
            uIntf *blens;
            uInt bb;
            inflate_huft *tb;
        } trees;
        struct {
            inflate_codes_statef *codes;
        } decode;
    } sub;               // 0x04
    uInt last;           // 0x18
    uInt bitk;           // 0x1C
    uLong bitb;          // 0x20
    inflate_huft *hufts;  // 0x24
    Bytef *window;       // 0x28
    Bytef *end;          // 0x2C
    Bytef *read;         // 0x30
    Bytef *write;        // 0x34
    check_func checkfn;  // 0x38
    uLong check;         // 0x3C
};

// inflate.c
struct internal_state {
    int mode;  // 0x00
    union {
        uInt method;
        struct {
            uLong was;
            uLong need;
        } check;
        uInt marker;
    } sub;            // 0x04
    int nowrap;       // 0x0C
    uInt wbits;       // 0x10
    inflate_blocks_statef *blocks;  // 0x14
};

// infcodes.c
struct inflate_codes_state {
    int mode;  // 0x00
    uInt len;  // 0x04
    union {
        struct {
            inflate_huft *tree;
            uInt need;
        } code;
        uInt lit;
        struct {
            uInt get;
            uInt dist;
        } copy;
    } sub;                // 0x08
    Byte lbits;           // 0x10
    Byte dbits;           // 0x11
    inflate_huft *ltree;  // 0x14
    inflate_huft *dtree;  // 0x18
};

enum { TYPE, LENS, STORED, TABLE, BTREE, DTREE, CODES, DRY, DONE, BAD };

#define ZALLOC(strm, items, size) (*(strm)->zalloc)((strm)->opaque, (items), (size))
#define ZFREE(strm, addr) (*(strm)->zfree)((strm)->opaque, (voidpf)(addr))

// infutil.h input/output macros
#define UPDBITS {s->bitb = b; s->bitk = k;}
#define UPDIN {z->avail_in = n; z->total_in += p - z->next_in; z->next_in = p;}
#define UPDOUT {s->write = q;}
#define UPDATE {UPDBITS UPDIN UPDOUT}
#define LEAVE {UPDATE return fn_80165474(s, z, r);}
#define LOADIN {p = z->next_in; n = z->avail_in; b = s->bitb; k = s->bitk;}
#define NEEDBYTE {if (n) r = Z_OK; else LEAVE}
#define NEXTBYTE (n--, *p++)
#define NEEDBITS(j) {while (k < (j)) {NEEDBYTE; b |= ((uLong)NEXTBYTE) << k; k += 8;}}
#define DUMPBITS(j) {b >>= (j); k -= (j);}
#define WAVAIL (uInt)(q < s->read ? s->read - q - 1 : s->end - q)
#define LOADOUT {q = s->write; m = (uInt)WAVAIL;}
#define WRAP {if (q == s->end && s->read != s->window) {q = s->window; m = (uInt)WAVAIL;}}
#define FLUSH {UPDOUT r = fn_80165474(s, z, r); LOADOUT}
#define NEEDOUT {if (m == 0) {WRAP if (m == 0) {FLUSH WRAP if (m == 0) LEAVE}} r = Z_OK;}
#define OUTBYTE(a) {*q++ = (Byte)(a); m--;}
#define LOAD {LOADIN LOADOUT}

extern "C" {
void *memcpy(void *, const void *, unsigned long);
extern const uInt lbl_801E8420[];  // border (bit length code order)
extern uInt lbl_802242F8[];        // inflate_mask
extern char lbl_80222F28[];        // error strings
void fn_80165444(uInt *, uInt *, inflate_huft **, inflate_huft **, z_streamp);  // inflate_trees_fixed
int fn_80165170(uIntf *, uInt *, inflate_huft **, inflate_huft *, z_streamp);   // inflate_trees_bits
int fn_80165268(uInt, uInt, uIntf *, uInt *, uInt *, inflate_huft **,
                inflate_huft **, inflate_huft *, z_streamp);  // inflate_trees_dynamic
inflate_codes_statef *fn_80163408(uInt, uInt, inflate_huft *, inflate_huft *, z_streamp);
int inflate_codes(inflate_blocks_statef *, z_streamp, int);
void fn_80163DC8(inflate_codes_statef *, z_streamp);  // inflate_codes_free
int fn_80165474(inflate_blocks_statef *, z_streamp, int);  // inflate_flush
}

#define border lbl_801E8420
#define inflate_mask lbl_802242F8

// ---- adler32 (zlib 1.1.3 adler32.c) ----
#define BASE 65521
#define NMAX 5552
#define DO1(buf, i) { s1 += buf[i]; s2 += s1; }
#define DO2(buf, i) DO1(buf, i) DO1(buf, i + 1)
#define DO4(buf, i) DO2(buf, i) DO2(buf, i + 2)
#define DO8(buf, i) DO4(buf, i) DO4(buf, i + 4)
#define DO16(buf) DO8(buf, 0) DO8(buf, 8)

extern "C" uLong fn_80161FF4(uLong adler, const Bytef *buf, uInt len) {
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

// ---- crc32 (zlib 1.1.3 crc32.c) ----
extern "C" const uLong lbl_801E8020[256];
#define CRC_DO1(buf) crc = lbl_801E8020[((int)crc ^ (*buf++)) & 0xff] ^ (crc >> 8);
#define CRC_DO2(buf) CRC_DO1(buf) CRC_DO1(buf)
#define CRC_DO4(buf) CRC_DO2(buf) CRC_DO2(buf)
#define CRC_DO8(buf) CRC_DO4(buf) CRC_DO4(buf)

extern "C" uLong fn_80162180(uLong crc, const Bytef *buf, uInt len) {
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

// ---- deflate.c ----
struct internal_state_deflate {
    z_streamp strm;      // 0x00
    int status;          // 0x04
    Bytef *pending_buf;  // 0x08
    Byte pad0C[0x24];
    Bytef *window;       // 0x30
    Byte pad34[4];
    Bytef *prev;         // 0x38
    Bytef *head;         // 0x3C
};
#define INIT_STATE 42
#define BUSY_STATE 113
#define FINISH_STATE 666

// zlib 1.1.3 deflateEnd
extern "C" int fn_801622BC(z_streamp strm) {
    int status;
    internal_state_deflate *s;

    if (strm == 0 || strm->state == 0) return Z_STREAM_ERROR;
    s = (internal_state_deflate *)strm->state;
    status = s->status;
    if (status != INIT_STATE && status != BUSY_STATE && status != FINISH_STATE) {
        return Z_STREAM_ERROR;
    }
    if (s->pending_buf) ZFREE(strm, s->pending_buf);
    s = (internal_state_deflate *)strm->state;
    if (s->head) ZFREE(strm, s->head);
    s = (internal_state_deflate *)strm->state;
    if (s->prev) ZFREE(strm, s->prev);
    s = (internal_state_deflate *)strm->state;
    if (s->window) ZFREE(strm, s->window);
    ZFREE(strm, strm->state);
    strm->state = 0;
    return status == BUSY_STATE ? Z_DATA_ERROR : Z_OK;
}

// ---- infblock.c ----
// inflate_blocks_reset
extern "C" void fn_801623D8(inflate_blocks_state *s, z_streamp z, uLong *c) {
    if (c != 0) *c = s->check;
    if (s->mode == BTREE || s->mode == DTREE) ZFREE(z, s->sub.trees.blens);
    if (s->mode == CODES) fn_80163DC8(s->sub.decode.codes, z);
    s->mode = TYPE;
    s->bitk = 0;
    s->bitb = 0;
    s->read = s->write = s->window;
    if (s->checkfn != 0) z->adler = s->check = (*s->checkfn)(0L, (const Bytef *)0, 0);
}

// inflate_blocks_new
#pragma dont_inline on
extern "C" inflate_blocks_state *fn_801624A0(z_streamp z, check_func c, uInt w) {
    inflate_blocks_state *s;
    if ((s = (inflate_blocks_state *)ZALLOC(z, 1, sizeof(inflate_blocks_state))) == 0) return s;
    if ((s->hufts = (inflate_huft *)ZALLOC(z, sizeof(inflate_huft), 1440)) == 0) {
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
    fn_801623D8(s, z, 0);
    return s;
}
#pragma dont_inline reset

// zlib 1.1.3 infblock.c inflate_blocks (same source as fn_1_141A78 in src/rel/rel_141a78.cpp)
extern "C" int inflate_blocks(inflate_blocks_statef *s, z_streamp z, int r)
{
  uInt t;
  uLong b;
  uInt k;
  Bytef *p;
  uInt n;
  Bytef *q;
  uInt m;

  LOAD

  while (1) switch (s->mode)
  {
    case TYPE:
      NEEDBITS(3)
      t = (uInt)b & 7;
      s->last = t & 1;
      switch (t >> 1)
      {
        case 0:
          DUMPBITS(3)
          t = k & 7;
          DUMPBITS(t)
          s->mode = LENS;
          break;
        case 1:
          {
            uInt bl, bd;
            inflate_huft *tl, *td;

            fn_80165444(&bl, &bd, &tl, &td, z);
            s->sub.decode.codes = fn_80163408(bl, bd, tl, td, z);
            if (s->sub.decode.codes == Z_NULL)
            {
              r = Z_MEM_ERROR;
              LEAVE
            }
          }
          DUMPBITS(3)
          s->mode = CODES;
          break;
        case 2:
          DUMPBITS(3)
          s->mode = TABLE;
          break;
        case 3:
          DUMPBITS(3)
          s->mode = BAD;
          z->msg = lbl_80222F28;
          r = Z_DATA_ERROR;
          LEAVE
      }
      break;
    case LENS:
      NEEDBITS(32)
      if ((((~b) >> 16) & 0xffff) != (b & 0xffff))
      {
        s->mode = BAD;
        z->msg = lbl_80222F28 + 0x14;
        r = Z_DATA_ERROR;
        LEAVE
      }
      s->sub.left = (uInt)b & 0xffff;
      b = k = 0;
      s->mode = s->sub.left ? STORED : (s->last ? DRY : TYPE);
      break;
    case STORED:
      if (n == 0)
        LEAVE
      NEEDOUT
      t = s->sub.left;
      if (t > n) t = n;
      if (t > m) t = m;
      memcpy(q, p, t);
      p += t;  n -= t;
      q += t;  m -= t;
      if ((s->sub.left -= t) != 0)
        break;
      s->mode = s->last ? DRY : TYPE;
      break;
    case TABLE:
      NEEDBITS(14)
      s->sub.trees.table = t = (uInt)b & 0x3fff;
      if ((t & 0x1f) > 29 || ((t >> 5) & 0x1f) > 29)
      {
        s->mode = BAD;
        z->msg = lbl_80222F28 + 0x34;
        r = Z_DATA_ERROR;
        LEAVE
      }
      t = 258 + (t & 0x1f) + ((t >> 5) & 0x1f);
      if ((s->sub.trees.blens = (uIntf *)ZALLOC(z, t, sizeof(uInt))) == Z_NULL)
      {
        r = Z_MEM_ERROR;
        LEAVE
      }
      DUMPBITS(14)
      s->sub.trees.index = 0;
      s->mode = BTREE;
    case BTREE:
      while (s->sub.trees.index < 4 + (s->sub.trees.table >> 10))
      {
        NEEDBITS(3)
        s->sub.trees.blens[border[s->sub.trees.index++]] = (uInt)b & 7;
        DUMPBITS(3)
      }
      while (s->sub.trees.index < 19)
        s->sub.trees.blens[border[s->sub.trees.index++]] = 0;
      s->sub.trees.bb = 7;
      t = fn_80165170(s->sub.trees.blens, &s->sub.trees.bb,
                      &s->sub.trees.tb, s->hufts, z);
      if (t != Z_OK)
      {
        ZFREE(z, s->sub.trees.blens);
        r = t;
        if (r == Z_DATA_ERROR)
          s->mode = BAD;
        LEAVE
      }
      s->sub.trees.index = 0;
      s->mode = DTREE;
    case DTREE:
      while (t = s->sub.trees.table,
             s->sub.trees.index < 258 + (t & 0x1f) + ((t >> 5) & 0x1f))
      {
        inflate_huft *h;
        uInt i, j, c;

        t = s->sub.trees.bb;
        NEEDBITS(t)
        h = s->sub.trees.tb + ((uInt)b & inflate_mask[t]);
        t = h->bits;
        c = h->base;
        if (c < 16)
        {
          DUMPBITS(t)
          s->sub.trees.blens[s->sub.trees.index++] = c;
        }
        else
        {
          i = c == 18 ? 7 : c - 14;
          j = c == 18 ? 11 : 3;
          NEEDBITS(t + i)
          DUMPBITS(t)
          j += (uInt)b & inflate_mask[i];
          DUMPBITS(i)
          i = s->sub.trees.index;
          t = s->sub.trees.table;
          if (i + j > 258 + (t & 0x1f) + ((t >> 5) & 0x1f) ||
              (c == 16 && i < 1))
          {
            ZFREE(z, s->sub.trees.blens);
            s->mode = BAD;
            z->msg = lbl_80222F28 + 0x58;
            r = Z_DATA_ERROR;
            LEAVE
          }
          c = c == 16 ? s->sub.trees.blens[i - 1] : 0;
          do {
            s->sub.trees.blens[i++] = c;
          } while (--j);
          s->sub.trees.index = i;
        }
      }
      s->sub.trees.tb = Z_NULL;
      {
        uInt bl, bd;
        inflate_huft *tl, *td;
        inflate_codes_statef *c;

        bl = 9;
        bd = 6;
        t = s->sub.trees.table;
        t = fn_80165268(257 + (t & 0x1f), 1 + ((t >> 5) & 0x1f),
                        s->sub.trees.blens, &bl, &bd, &tl, &td, s->hufts, z);
        ZFREE(z, s->sub.trees.blens);
        if (t != Z_OK)
        {
          if (t == (uInt)Z_DATA_ERROR)
            s->mode = BAD;
          r = t;
          LEAVE
        }
        if ((c = fn_80163408(bl, bd, tl, td, z)) == Z_NULL)
        {
          r = Z_MEM_ERROR;
          LEAVE
        }
        s->sub.decode.codes = c;
      }
      s->mode = CODES;
    case CODES:
      UPDATE
      if ((r = inflate_codes(s, z, r)) != Z_STREAM_END)
        return fn_80165474(s, z, r);
      r = Z_OK;
      fn_80163DC8(s->sub.decode.codes, z);
      LOAD
      if (!s->last)
      {
        s->mode = TYPE;
        break;
      }
      s->mode = DRY;
    case DRY:
      FLUSH
      if (s->read != s->write)
        LEAVE
      s->mode = DONE;
    case DONE:
      r = Z_STREAM_END;
      LEAVE
    case BAD:
      r = Z_DATA_ERROR;
      LEAVE
    default:
      r = Z_STREAM_ERROR;
      LEAVE
  }
}
