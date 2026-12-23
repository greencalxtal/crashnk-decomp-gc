// REL unit .text 0x141A78..0x14283C: zlib 1.1.3 inflate_blocks (infblock.c),
// reconstructed from the public sources. Types and macros as in rel_14283c.cpp.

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
#define LEAVE {UPDATE return fn_1_144760(s, z, r);}
#define LOADIN {p = z->next_in; n = z->avail_in; b = s->bitb; k = s->bitk;}
#define NEEDBYTE {if (n) r = Z_OK; else LEAVE}
#define NEXTBYTE (n--, *p++)
#define NEEDBITS(j) {while (k < (j)) {NEEDBYTE; b |= ((uLong)NEXTBYTE) << k; k += 8;}}
#define DUMPBITS(j) {b >>= (j); k -= (j);}
#define WAVAIL (uInt)(q < s->read ? s->read - q - 1 : s->end - q)
#define LOADOUT {q = s->write; m = (uInt)WAVAIL;}
#define WRAP {if (q == s->end && s->read != s->window) {q = s->window; m = (uInt)WAVAIL;}}
#define FLUSH {UPDOUT r = fn_1_144760(s, z, r); LOADOUT}
#define NEEDOUT {if (m == 0) {WRAP if (m == 0) {FLUSH WRAP if (m == 0) LEAVE}} r = Z_OK;}
#define OUTBYTE(a) {*q++ = (Byte)(a); m--;}
#define LOAD {LOADIN LOADOUT}

extern "C" {
void *memcpy(void *, const void *, unsigned long);
extern const uInt lbl_1_rodata_16768[];  // border (bit length code order)
extern uInt lbl_1_data_1C7A0[];          // inflate_mask
void fn_1_144730(uInt *, uInt *, inflate_huft **, inflate_huft **, z_streamp);  // inflate_trees_fixed
int fn_1_14445C(uIntf *, uInt *, inflate_huft **, inflate_huft *, z_streamp);   // inflate_trees_bits
int fn_1_144554(uInt, uInt, uIntf *, uInt *, uInt *, inflate_huft **,
                inflate_huft **, inflate_huft *, z_streamp);  // inflate_trees_dynamic
inflate_codes_statef *fn_1_142934(uInt, uInt, inflate_huft *, inflate_huft *, z_streamp);
int fn_1_1429A8(inflate_blocks_statef *, z_streamp, int);  // inflate_codes
void fn_1_1432E4(inflate_codes_statef *, z_streamp);       // inflate_codes_free
int fn_1_144760(inflate_blocks_statef *, z_streamp, int);  // inflate_flush
}

#define border lbl_1_rodata_16768
#define inflate_mask lbl_1_data_1C7A0

// fn_1_141A78 = zlib 1.1.3 inflate_blocks
extern "C" int fn_1_141A78(inflate_blocks_statef *s, z_streamp z, int r)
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

            fn_1_144730(&bl, &bd, &tl, &td, z);
            s->sub.decode.codes = fn_1_142934(bl, bd, tl, td, z);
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
          z->msg = (char *)"invalid block type";
          r = Z_DATA_ERROR;
          LEAVE
      }
      break;
    case LENS:
      NEEDBITS(32)
      if ((((~b) >> 16) & 0xffff) != (b & 0xffff))
      {
        s->mode = BAD;
        z->msg = (char *)"invalid stored block lengths";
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
        z->msg = (char *)"too many length or distance symbols";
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
      t = fn_1_14445C(s->sub.trees.blens, &s->sub.trees.bb,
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
            z->msg = (char *)"invalid bit length repeat";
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
        t = fn_1_144554(257 + (t & 0x1f), 1 + ((t >> 5) & 0x1f),
                        s->sub.trees.blens, &bl, &bd, &tl, &td, s->hufts, z);
        ZFREE(z, s->sub.trees.blens);
        if (t != Z_OK)
        {
          if (t == (uInt)Z_DATA_ERROR)
            s->mode = BAD;
          r = t;
          LEAVE
        }
        if ((c = fn_1_142934(bl, bd, tl, td, z)) == Z_NULL)
        {
          r = Z_MEM_ERROR;
          LEAVE
        }
        s->sub.decode.codes = c;
      }
      s->mode = CODES;
    case CODES:
      UPDATE
      if ((r = fn_1_1429A8(s, z, r)) != Z_STREAM_END)
        return fn_1_144760(s, z, r);
      r = Z_OK;
      fn_1_1432E4(s->sub.decode.codes, z);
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
