// REL unit .text 0x13F804..0x1448E8: zlib 1.1.3 inflate code
// (docs/CENSUS.md "zlib 1.1.3"). This file covers the functions
// 0x14283C..0x143FA0, reconstructed from the public zlib 1.1.3 sources
// (inflate.c, infblock.c, infcodes.c, inffast.c, inftrees.c, infutil.c).
// The retail symbol names fn_1_* are kept.
//
// Mapping to zlib 1.1.3 (by code shape and call graph):
//   fn_1_14283C inflate_blocks_free (inflate_blocks_reset inlined)
//   fn_1_142934 inflate_codes_new
//   fn_1_1429A8 inflate_codes
//   fn_1_1432E4 inflate_codes_free
//   fn_1_143318 inflate_fast
//   fn_1_143784 inflateEnd
//   fn_1_143804 inflateInit_ (inflateInit2_ inlined, DEF_WBITS = 15)
//   fn_1_1439E0 inflate
//   fn_1_143FA0 huft_build
//
// Flags (cflags_rel, GC/2.7):
//     -O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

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
#define Tracev(x)
#define Tracevv(x)
#define local static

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

// enum values of the separate zlib objects that now share this unit:
// infcodes.c and inflate.c both use DONE and BAD, so theirs are prefixed.
enum { TYPE, LENS, STORED, TABLE, BTREE, DTREE, CODES, DRY, BLOCKS_DONE, BLOCKS_BAD };
enum { C_START, C_LEN, C_LENEXT, C_DIST, C_DISTEXT, C_COPY, C_LIT, C_WASH, C_END, C_BADCODE };
enum { METHOD, FLAG, DICT4, DICT3, DICT2, DICT1, DICT0, BLOCKS, CHECK4, CHECK3, CHECK2, CHECK1,
       INFLATE_DONE, INFLATE_BAD };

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
#define GRABBITS(j) {while (k < (j)) {b |= ((uLong)NEXTBYTE) << k; k += 8;}}
#define UNGRAB {c = z->avail_in - n; c = (k >> 3) < c ? k >> 3 : c; n += c; p -= c; k -= c << 3;}
#define NEEDBYTE_Z {if (z->avail_in == 0) return r; r = f;}
#define NEXTBYTE_Z (z->avail_in--, z->total_in++, *z->next_in++)

static const uInt inflate_mask[17] = {
    0x00000000, 0x00000001, 0x00000003, 0x00000007, 0x0000000f,
    0x0000001f, 0x0000003f, 0x0000007f, 0x000000ff, 0x000001ff,
    0x000003ff, 0x000007ff, 0x00000fff, 0x00001fff, 0x00003fff,
    0x00007fff, 0x0000ffff,
};

extern "C" {
int fn_1_14283C(inflate_blocks_statef *, z_streamp);
inflate_codes_statef *fn_1_142934(uInt, uInt, inflate_huft *, inflate_huft *, z_streamp);
int fn_1_1429A8(inflate_blocks_statef *, z_streamp, int);
void fn_1_1432E4(inflate_codes_statef *, z_streamp);
int fn_1_143318(uInt, uInt, inflate_huft *, inflate_huft *, inflate_blocks_statef *, z_streamp);
int fn_1_143784(z_streamp);
int fn_1_143804(z_streamp, const char *, int);
int fn_1_1439E0(z_streamp, int);
int fn_1_143FA0(uIntf *, uInt, uInt, const uIntf *, const uIntf *, inflate_huft **, uIntf *, inflate_huft *, uInt *, uIntf *);
int fn_1_144760(inflate_blocks_statef *, z_streamp, int);
int fn_1_141A78(inflate_blocks_statef *, z_streamp, int);
void fn_1_141820(inflate_blocks_statef *, z_streamp, uLongf *);
inflate_blocks_statef *fn_1_1418E8(z_streamp, check_func, uInt);
uLong fn_1_141558(uLong, const Bytef *, uInt);
voidpf fn_1_1448E8(voidpf, uInt, uInt);
void fn_1_144910(voidpf, voidpf);
}

// fn_1_143784 = zlib 1.1.3 inflateEnd
extern "C" int fn_1_143784(z_streamp z)
{
  if (z == Z_NULL || z->state == Z_NULL || z->zfree == Z_NULL)
    return Z_STREAM_ERROR;
  if (z->state->blocks != Z_NULL)
    fn_1_14283C(z->state->blocks, z);
  ZFREE(z, z->state);
  z->state = Z_NULL;
  Tracev((stderr, "fn_1_1439E0: end\n"));
  return Z_OK;
}

// fn_1_14283C = zlib 1.1.3 inflate_blocks_free
#pragma dont_inline on
extern "C" int fn_1_14283C(inflate_blocks_statef *s, z_streamp z)
{
  // inflate_blocks_reset(s, z, Z_NULL), inlined as in retail
  if (s->mode == BTREE || s->mode == DTREE)
    ZFREE(z, s->sub.trees.blens);
  if (s->mode == CODES)
    fn_1_1432E4(s->sub.decode.codes, z);
  s->mode = TYPE;
  s->bitk = 0;
  s->bitb = 0;
  s->read = s->write = s->window;
  if (s->checkfn != Z_NULL)
    z->adler = s->check = (*s->checkfn)(0L, (const Bytef *)Z_NULL, 0);
  ZFREE(z, s->window);
  ZFREE(z, s->hufts);
  ZFREE(z, s);
  Tracev((stderr, "fn_1_1439E0:   blocks freed\n"));
  return Z_OK;
}
#pragma dont_inline reset

// fn_1_142934 = zlib 1.1.3 inflate_codes_new
extern "C" inflate_codes_statef *fn_1_142934(uInt bl, uInt bd, inflate_huft *tl, inflate_huft *td, z_streamp z)
{
  inflate_codes_statef *c;

  if ((c = (inflate_codes_statef *)
       ZALLOC(z,1,sizeof(struct inflate_codes_state))) != Z_NULL)
  {
    c->mode = C_START;
    c->lbits = (Byte)bl;
    c->dbits = (Byte)bd;
    c->ltree = tl;
    c->dtree = td;
    Tracev((stderr, "fn_1_1439E0:       codes new\n"));
  }
  return c;
}

// fn_1_1429A8 = zlib 1.1.3 inflate_codes
extern "C" int fn_1_1429A8(inflate_blocks_statef *s, z_streamp z, int r)
{
  uInt j;               /* temporary storage */
  inflate_huft *t;      /* temporary pointer */
  uInt e;               /* extra bits or operation */
  uLong b;              /* bit buffer */
  uInt k;               /* bits in bit buffer */
  Bytef *p;             /* input data pointer */
  uInt n;               /* bytes available there */
  Bytef *q;             /* output window write pointer */
  uInt m;               /* bytes to end of window or read pointer */
  Bytef *f;             /* pointer to copy strings from */
  inflate_codes_statef *c = s->sub.decode.codes;  /* codes state */

  /* copy input/output information to locals (UPDATE macro restores) */
  LOAD

  /* process input and output based on current state */
  while (1) switch (c->mode)
  {             /* waiting for "i:"=input, "o:"=output, "x:"=nothing */
    case C_START:         /* x: set up for C_LEN */
#ifndef SLOW
      if (m >= 258 && n >= 10)
      {
        UPDATE
        r = fn_1_143318(c->lbits, c->dbits, c->ltree, c->dtree, s, z);
        LOAD
        if (r != Z_OK)
        {
          c->mode = r == Z_STREAM_END ? C_WASH : C_BADCODE;
          break;
        }
      }
#endif /* !SLOW */
      c->sub.code.need = c->lbits;
      c->sub.code.tree = c->ltree;
      c->mode = C_LEN;
    case C_LEN:           /* i: get length/literal/eob next */
      j = c->sub.code.need;
      NEEDBITS(j)
      t = c->sub.code.tree + ((uInt)b & inflate_mask[j]);
      DUMPBITS(t->bits)
      e = (uInt)(t->exop);
      if (e == 0)               /* literal */
      {
        c->sub.lit = t->base;
        Tracevv((stderr, t->base >= 0x20 && t->base < 0x7f ?
                 "fn_1_1439E0:         literal '%c'\n" :
                 "fn_1_1439E0:         literal 0x%02x\n", t->base));
        c->mode = C_LIT;
        break;
      }
      if (e & 16)               /* length */
      {
        c->sub.copy.get = e & 15;
        c->len = t->base;
        c->mode = C_LENEXT;
        break;
      }
      if ((e & 64) == 0)        /* next table */
      {
        c->sub.code.need = e;
        c->sub.code.tree = t + t->base;
        break;
      }
      if (e & 32)               /* end of block */
      {
        Tracevv((stderr, "fn_1_1439E0:         end of block\n"));
        c->mode = C_WASH;
        break;
      }
      c->mode = C_BADCODE;        /* invalid code */
      z->msg = (char*)"invalid literal/length code";
      r = Z_DATA_ERROR;
      LEAVE
    case C_LENEXT:        /* i: getting length extra (have base) */
      j = c->sub.copy.get;
      NEEDBITS(j)
      c->len += (uInt)b & inflate_mask[j];
      DUMPBITS(j)
      c->sub.code.need = c->dbits;
      c->sub.code.tree = c->dtree;
      Tracevv((stderr, "fn_1_1439E0:         length %u\n", c->len));
      c->mode = C_DIST;
    case C_DIST:          /* i: get distance next */
      j = c->sub.code.need;
      NEEDBITS(j)
      t = c->sub.code.tree + ((uInt)b & inflate_mask[j]);
      DUMPBITS(t->bits)
      e = (uInt)(t->exop);
      if (e & 16)               /* distance */
      {
        c->sub.copy.get = e & 15;
        c->sub.copy.dist = t->base;
        c->mode = C_DISTEXT;
        break;
      }
      if ((e & 64) == 0)        /* next table */
      {
        c->sub.code.need = e;
        c->sub.code.tree = t + t->base;
        break;
      }
      c->mode = C_BADCODE;        /* invalid code */
      z->msg = (char*)"invalid distance code";
      r = Z_DATA_ERROR;
      LEAVE
    case C_DISTEXT:       /* i: getting distance extra */
      j = c->sub.copy.get;
      NEEDBITS(j)
      c->sub.copy.dist += (uInt)b & inflate_mask[j];
      DUMPBITS(j)
      Tracevv((stderr, "fn_1_1439E0:         distance %u\n", c->sub.copy.dist));
      c->mode = C_COPY;
    case C_COPY:          /* o: copying bytes in window, waiting for space */
#ifndef __TURBOC__ /* Turbo C bug for following expression */
      f = (uInt)(q - s->window) < c->sub.copy.dist ?
          s->end - (c->sub.copy.dist - (q - s->window)) :
          q - c->sub.copy.dist;
#else
      f = q - c->sub.copy.dist;
      if ((uInt)(q - s->window) < c->sub.copy.dist)
        f = s->end - (c->sub.copy.dist - (uInt)(q - s->window));
#endif
      while (c->len)
      {
        NEEDOUT
        OUTBYTE(*f++)
        if (f == s->end)
          f = s->window;
        c->len--;
      }
      c->mode = C_START;
      break;
    case C_LIT:           /* o: got literal, waiting for output space */
      NEEDOUT
      OUTBYTE(c->sub.lit)
      c->mode = C_START;
      break;
    case C_WASH:          /* o: got eob, possibly more output */
      if (k > 7)        /* return unused byte, if any */
      {
        Assert(k < 16, "fn_1_1429A8 grabbed too many bytes")
        k -= 8;
        n++;
        p--;            /* can always return one */
      }
      FLUSH
      if (s->read != s->write)
        LEAVE
      c->mode = C_END;
    case C_END:
      r = Z_STREAM_END;
      LEAVE
    case C_BADCODE:       /* x: got error */
      r = Z_DATA_ERROR;
      LEAVE
    default:
      r = Z_STREAM_ERROR;
      LEAVE
  }
#ifdef NEED_DUMMY_RETURN
  return Z_STREAM_ERROR;  /* Some dumb compilers complain without this */
#endif
}

// fn_1_1432E4 = zlib 1.1.3 inflate_codes_free
extern "C" void fn_1_1432E4(inflate_codes_statef *c, z_streamp z)
{
  ZFREE(z, c);
  Tracev((stderr, "fn_1_1439E0:       codes free\n"));
}

// fn_1_143318 = zlib 1.1.3 inflate_fast
extern "C" int fn_1_143318(uInt bl, uInt bd, inflate_huft *tl, inflate_huft *td, inflate_blocks_statef *s, z_streamp z)
{
  inflate_huft *t;      /* temporary pointer */
  uInt e;               /* extra bits or operation */
  uLong b;              /* bit buffer */
  uInt k;               /* bits in bit buffer */
  Bytef *p;             /* input data pointer */
  uInt n;               /* bytes available there */
  Bytef *q;             /* output window write pointer */
  uInt m;               /* bytes to end of window or read pointer */
  uInt ml;              /* mask for literal/length tree */
  uInt md;              /* mask for distance tree */
  uInt c;               /* bytes to copy */
  uInt d;               /* distance back to copy from */
  Bytef *r;             /* copy source pointer */

  /* load input, output, bit values */
  LOAD

  /* initialize masks */
  ml = inflate_mask[bl];
  md = inflate_mask[bd];

  /* do until not enough input or output space for fast loop */
  do {                          /* assume called with m >= 258 && n >= 10 */
    /* get literal/length code */
    GRABBITS(20)                /* max bits for literal/length code */
    if ((e = (t = tl + ((uInt)b & ml))->exop) == 0)
    {
      DUMPBITS(t->bits)
      Tracevv((stderr, t->base >= 0x20 && t->base < 0x7f ?
                "fn_1_1439E0:         * literal '%c'\n" :
                "fn_1_1439E0:         * literal 0x%02x\n", t->base));
      *q++ = (Byte)t->base;
      m--;
      continue;
    }
    do {
      DUMPBITS(t->bits)
      if (e & 16)
      {
        /* get extra bits for length */
        e &= 15;
        c = t->base + ((uInt)b & inflate_mask[e]);
        DUMPBITS(e)
        Tracevv((stderr, "fn_1_1439E0:         * length %u\n", c));

        /* decode distance base of block to copy */
        GRABBITS(15);           /* max bits for distance code */
        e = (t = td + ((uInt)b & md))->exop;
        do {
          DUMPBITS(t->bits)
          if (e & 16)
          {
            /* get extra bits to add to distance base */
            e &= 15;
            GRABBITS(e)         /* get extra bits (up to 13) */
            d = t->base + ((uInt)b & inflate_mask[e]);
            DUMPBITS(e)
            Tracevv((stderr, "fn_1_1439E0:         * distance %u\n", d));

            /* do the copy */
            m -= c;
            if ((uInt)(q - s->window) >= d)     /* offset before dest */
            {                                   /*  just copy */
              r = q - d;
              *q++ = *r++;  c--;        /* minimum count is three, */
              *q++ = *r++;  c--;        /*  so unroll loop a little */
            }
            else                        /* else offset after destination */
            {
              e = d - (uInt)(q - s->window); /* bytes from offset to end */
              r = s->end - e;           /* pointer to offset */
              if (c > e)                /* if source crosses, */
              {
                c -= e;                 /* copy to end of window */
                do {
                  *q++ = *r++;
                } while (--e);
                r = s->window;          /* copy rest from start of window */
              }
            }
            do {                        /* copy all or what's left */
              *q++ = *r++;
            } while (--c);
            break;
          }
          else if ((e & 64) == 0)
          {
            t += t->base;
            e = (t += ((uInt)b & inflate_mask[e]))->exop;
          }
          else
          {
            z->msg = (char*)"invalid distance code";
            UNGRAB
            UPDATE
            return Z_DATA_ERROR;
          }
        } while (1);
        break;
      }
      if ((e & 64) == 0)
      {
        t += t->base;
        if ((e = (t += ((uInt)b & inflate_mask[e]))->exop) == 0)
        {
          DUMPBITS(t->bits)
          Tracevv((stderr, t->base >= 0x20 && t->base < 0x7f ?
                    "fn_1_1439E0:         * literal '%c'\n" :
                    "fn_1_1439E0:         * literal 0x%02x\n", t->base));
          *q++ = (Byte)t->base;
          m--;
          break;
        }
      }
      else if (e & 32)
      {
        Tracevv((stderr, "fn_1_1439E0:         * end of block\n"));
        UNGRAB
        UPDATE
        return Z_STREAM_END;
      }
      else
      {
        z->msg = (char*)"invalid literal/length code";
        UNGRAB
        UPDATE
        return Z_DATA_ERROR;
      }
    } while (1);
  } while (m >= 258 && n >= 10);

  /* not enough input or output--restore pointers and return */
  UNGRAB
  UPDATE
  return Z_OK;
}

#pragma auto_inline on

// fn_1_1439E0 = zlib 1.1.3 inflate
extern "C" int fn_1_1439E0(z_streamp z, int f)
{
  int r;
  uInt b;

  if (z == Z_NULL || z->state == Z_NULL || z->next_in == Z_NULL)
    return Z_STREAM_ERROR;
  f = f == Z_FINISH ? Z_BUF_ERROR : Z_OK;
  r = Z_BUF_ERROR;
  while (1) switch (z->state->mode)
  {
    case METHOD:
      NEEDBYTE_Z
      if (((z->state->sub.method = NEXTBYTE_Z) & 0xf) != Z_DEFLATED)
      {
        z->state->mode = INFLATE_BAD;
        z->msg = (char*)"unknown compression method";
        z->state->sub.marker = 5;       /* can't try inflateSync */
        break;
      }
      if ((z->state->sub.method >> 4) + 8 > z->state->wbits)
      {
        z->state->mode = INFLATE_BAD;
        z->msg = (char*)"invalid window size";
        z->state->sub.marker = 5;       /* can't try inflateSync */
        break;
      }
      z->state->mode = FLAG;
    case FLAG:
      NEEDBYTE_Z
      b = NEXTBYTE_Z;
      if (((z->state->sub.method << 8) + b) % 31)
      {
        z->state->mode = INFLATE_BAD;
        z->msg = (char*)"incorrect header check";
        z->state->sub.marker = 5;       /* can't try inflateSync */
        break;
      }
      Tracev((stderr, "fn_1_1439E0: zlib header ok\n"));
      if (!(b & PRESET_DICT))
      {
        z->state->mode = BLOCKS;
        break;
      }
      z->state->mode = DICT4;
    case DICT4:
      NEEDBYTE_Z
      z->state->sub.check.need = (uLong)NEXTBYTE_Z << 24;
      z->state->mode = DICT3;
    case DICT3:
      NEEDBYTE_Z
      z->state->sub.check.need += (uLong)NEXTBYTE_Z << 16;
      z->state->mode = DICT2;
    case DICT2:
      NEEDBYTE_Z
      z->state->sub.check.need += (uLong)NEXTBYTE_Z << 8;
      z->state->mode = DICT1;
    case DICT1:
      NEEDBYTE_Z
      z->state->sub.check.need += (uLong)NEXTBYTE_Z;
      z->adler = z->state->sub.check.need;
      z->state->mode = DICT0;
      return Z_NEED_DICT;
    case DICT0:
      z->state->mode = INFLATE_BAD;
      z->msg = (char*)"need dictionary";
      z->state->sub.marker = 0;       /* can try inflateSync */
      return Z_STREAM_ERROR;
    case BLOCKS:
      r = fn_1_141A78(z->state->blocks, z, r);
      if (r == Z_DATA_ERROR)
      {
        z->state->mode = INFLATE_BAD;
        z->state->sub.marker = 0;       /* can try inflateSync */
        break;
      }
      if (r == Z_OK)
        r = f;
      if (r != Z_STREAM_END)
        return r;
      r = f;
      fn_1_141820(z->state->blocks, z, &z->state->sub.check.was);
      if (z->state->nowrap)
      {
        z->state->mode = INFLATE_DONE;
        break;
      }
      z->state->mode = CHECK4;
    case CHECK4:
      NEEDBYTE_Z
      z->state->sub.check.need = (uLong)NEXTBYTE_Z << 24;
      z->state->mode = CHECK3;
    case CHECK3:
      NEEDBYTE_Z
      z->state->sub.check.need += (uLong)NEXTBYTE_Z << 16;
      z->state->mode = CHECK2;
    case CHECK2:
      NEEDBYTE_Z
      z->state->sub.check.need += (uLong)NEXTBYTE_Z << 8;
      z->state->mode = CHECK1;
    case CHECK1:
      NEEDBYTE_Z
      z->state->sub.check.need += (uLong)NEXTBYTE_Z;

      if (z->state->sub.check.was != z->state->sub.check.need)
      {
        z->state->mode = INFLATE_BAD;
        z->msg = (char*)"incorrect data check";
        z->state->sub.marker = 5;       /* can't try inflateSync */
        break;
      }
      Tracev((stderr, "fn_1_1439E0: zlib check ok\n"));
      z->state->mode = INFLATE_DONE;
    case INFLATE_DONE:
      return Z_STREAM_END;
    case INFLATE_BAD:
      return Z_DATA_ERROR;
    default:
      return Z_STREAM_ERROR;
  }
#ifdef NEED_DUMMY_RETURN
  return Z_STREAM_ERROR;  /* Some dumb compilers complain without this */
#endif
}

// fn_1_143FA0 = zlib 1.1.3 huft_build
extern "C" int fn_1_143FA0(uIntf *b, uInt n, uInt s, const uIntf *d, const uIntf *e, inflate_huft **t, uIntf *m, inflate_huft *hp, uInt *hn, uIntf *v)
{

  uInt a;                       /* counter for codes of length k */
  uInt c[BMAX+1];               /* bit length count table */
  uInt f;                       /* i repeats in table every f entries */
  int g;                        /* maximum code length */
  int h;                        /* table level */
  register uInt i;              /* counter, current code */
  register uInt j;              /* counter */
  register int k;               /* number of bits in current code */
  int l;                        /* bits per table (returned in m) */
  uInt mask;                    /* (1 << w) - 1, to avoid cc -O bug on HP */
  register uIntf *p;            /* pointer into c[], b[], or v[] */
  inflate_huft *q;              /* points to current table */
  struct inflate_huft_s r;      /* table entry for structure assignment */
  inflate_huft *u[BMAX];        /* table stack */
  register int w;               /* bits before this table == (l * h) */
  uInt x[BMAX+1];               /* bit offsets, then code stack */
  uIntf *xp;                    /* pointer into x */
  int y;                        /* number of dummy codes added */
  uInt z;                       /* number of entries in current table */


  /* Generate counts for each bit length */
  p = c;
#define C0 *p++ = 0;
#define C2 C0 C0 C0 C0
#define C4 C2 C2 C2 C2
  C4                            /* clear c[]--assume BMAX+1 is 16 */
  p = b;  i = n;
  do {
    c[*p++]++;                  /* assume all entries <= BMAX */
  } while (--i);
  if (c[0] == n)                /* null input--all zero length codes */
  {
    *t = (inflate_huft *)Z_NULL;
    *m = 0;
    return Z_OK;
  }


  /* Find minimum and maximum length, bound *m by those */
  l = *m;
  for (j = 1; j <= BMAX; j++)
    if (c[j])
      break;
  k = j;                        /* minimum code length */
  if ((uInt)l < j)
    l = j;
  for (i = BMAX; i; i--)
    if (c[i])
      break;
  g = i;                        /* maximum code length */
  if ((uInt)l > i)
    l = i;
  *m = l;


  /* Adjust last length count to fill out codes, if needed */
  for (y = 1 << j; j < i; j++, y <<= 1)
    if ((y -= c[j]) < 0)
      return Z_DATA_ERROR;
  if ((y -= c[i]) < 0)
    return Z_DATA_ERROR;
  c[i] += y;


  /* Generate starting offsets into the value table for each length */
  x[1] = j = 0;
  p = c + 1;  xp = x + 2;
  while (--i) {                 /* note that i == g from above */
    *xp++ = (j += *p++);
  }


  /* Make a table of values in order of bit lengths */
  p = b;  i = 0;
  do {
    if ((j = *p++) != 0)
      v[x[j]++] = i;
  } while (++i < n);
  n = x[g];                     /* set n to length of v */


  /* Generate the Huffman codes and for each, make the table entries */
  x[0] = i = 0;                 /* first Huffman code is zero */
  p = v;                        /* grab values in bit order */
  h = -1;                       /* no tables yet--level -1 */
  w = -l;                       /* bits decoded == (l * h) */
  u[0] = (inflate_huft *)Z_NULL;        /* just to keep compilers happy */
  q = (inflate_huft *)Z_NULL;   /* ditto */
  z = 0;                        /* ditto */

  /* go through the bit lengths (k already is bits in shortest code) */
  for (; k <= g; k++)
  {
    a = c[k];
    while (a--)
    {
      /* here i is the Huffman code of length k bits for value *p */
      /* make tables up to required level */
      while (k > w + l)
      {
        h++;
        w += l;                 /* previous table always l bits */

        /* compute minimum size table less than or equal to l bits */
        z = g - w;
        z = z > (uInt)l ? l : z;        /* table size upper limit */
        if ((f = 1 << (j = k - w)) > a + 1)     /* try a k-w bit table */
        {                       /* too few codes for k-w bit table */
          f -= a + 1;           /* deduct codes from patterns left */
          xp = c + k;
          if (j < z)
            while (++j < z)     /* try smaller tables up to z bits */
            {
              if ((f <<= 1) <= *++xp)
                break;          /* enough codes to use up j bits */
              f -= *xp;         /* else deduct codes from patterns */
            }
        }
        z = 1 << j;             /* table entries for j-bit table */

        /* allocate new table */
        if (*hn + z > MANY)     /* (note: doesn't matter for fixed) */
          return Z_MEM_ERROR;   /* not enough memory */
        u[h] = q = hp + *hn;
        *hn += z;

        /* connect to last table, if there is one */
        if (h)
        {
          x[h] = i;             /* save pattern for backing up */
          r.bits = (Byte)l;     /* bits to dump before this table */
          r.exop = (Byte)j;     /* bits in this table */
          j = i >> (w - l);
          r.base = (uInt)(q - u[h-1] - j);   /* offset to this table */
          u[h-1][j] = r;        /* connect to last table */
        }
        else
          *t = q;               /* first table is returned result */
      }

      /* set up table entry in r */
      r.bits = (Byte)(k - w);
      if (p >= v + n)
        r.exop = 128 + 64;      /* out of values--invalid code */
      else if (*p < s)
      {
        r.exop = (Byte)(*p < 256 ? 0 : 32 + 64);     /* 256 is end-of-block */
        r.base = *p++;          /* simple code is just the value */
      }
      else
      {
        r.exop = (Byte)(e[*p - s] + 16 + 64);/* non-simple--look up in lists */
        r.base = d[*p++ - s];
      }

      /* fill code-like entries with r */
      f = 1 << (k - w);
      for (j = i >> w; j < z; j += f)
        q[j] = r;

      /* backwards increment the k-bit code i */
      for (j = 1 << (k - 1); i & j; j >>= 1)
        i ^= j;
      i ^= j;

      /* backup over finished tables */
      mask = (1 << w) - 1;      /* needed on HP, cc -O bug */
      while ((i & mask) != x[h])
      {
        h--;                    /* don't need to update q */
        w -= l;
        mask = (1 << w) - 1;
      }
    }
  }


  /* Return Z_BUF_ERROR if we were given an incomplete table */
  return y != 0 && g != 1 ? Z_BUF_ERROR : Z_OK;
}

// fn_1_143804 = zlib 1.1.3 inflateInit_ (inflateInit2_ with w = 15)
extern "C" int fn_1_143804(z_streamp z, const char *version, int stream_size)
{
    int w = DEF_WBITS;

  if (version == Z_NULL || version[0] != ZLIB_VERSION[0] ||
      stream_size != sizeof(z_stream))
      return Z_VERSION_ERROR;

  /* initialize state */
  if (z == Z_NULL)
    return Z_STREAM_ERROR;
  z->msg = Z_NULL;
  if (z->zalloc == Z_NULL)
  {
    z->zalloc = fn_1_1448E8;
    z->opaque = (voidpf)0;
  }
  if (z->zfree == Z_NULL) z->zfree = fn_1_144910;
  if ((z->state = (struct internal_state FAR *)
       ZALLOC(z,1,sizeof(struct internal_state))) == Z_NULL)
    return Z_MEM_ERROR;
  z->state->blocks = Z_NULL;

  /* handle undocumented nowrap option (no zlib header or check) */
  z->state->nowrap = 0;
  if (w < 0)
  {
    w = - w;
    z->state->nowrap = 1;
  }

  /* set window size */
  if (w < 8 || w > 15)
  {
    fn_1_143784(z);
    return Z_STREAM_ERROR;
  }
  z->state->wbits = (uInt)w;

  /* create fn_1_141A78 state */
  if ((z->state->blocks =
      fn_1_1418E8(z, z->state->nowrap ? Z_NULL : fn_1_141558, (uInt)1 << w))
      == Z_NULL)
  {
    fn_1_143784(z);
    return Z_MEM_ERROR;
  }
  Tracev((stderr, "fn_1_1439E0: allocated\n"));

  /* reset state */
  if (z == Z_NULL || z->state == Z_NULL)
    return Z_STREAM_ERROR;
  z->total_in = z->total_out = 0;
  z->msg = Z_NULL;
  z->state->mode = z->state->nowrap ? 7 : 0;
  fn_1_141820(z->state->blocks, z, Z_NULL);
  return Z_OK;
}

