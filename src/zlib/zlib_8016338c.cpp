// DOL unit .text 0x8016338C..0x801643A8: zlib 1.1.3 inflate code (the copy in
// the main.dol, Velocity engine). Same zlib sources as the REL copy in
// src/rel/rel_14283c.cpp; the retail symbol names are kept.
//   fn_8016338C inflate_blocks_free (inflate_blocks_reset called, not inlined)
//   fn_80163408 inflate_codes_new
//   inflate_codes
//   fn_80163DC8 inflate_codes_free
//   inflate_fast
// inflate_mask is the DOL table lbl_802242F8 (17 words used), not a local copy.
// Flags: cflags_engine (GC/2.7).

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
#define GRABBITS(j) {while (k < (j)) {b |= ((uLong)NEXTBYTE) << k; k += 8;}}
#define UNGRAB {c = z->avail_in - n; c = (k >> 3) < c ? k >> 3 : c; n += c; p -= c; k -= c << 3;}
#define NEEDBYTE_Z {if (z->avail_in == 0) return r; r = f;}
#define NEXTBYTE_Z (z->avail_in--, z->total_in++, *z->next_in++)

extern "C" {
int fn_80165474(inflate_blocks_statef *, z_streamp, int);   // inflate_flush
void fn_801623D8(inflate_blocks_statef *, z_streamp, uLongf *);  // inflate_blocks_reset
int inflate_fast(uInt, uInt, inflate_huft *, inflate_huft *, inflate_blocks_statef *, z_streamp);
}
extern const uInt lbl_802242F8[];   // inflate_mask
extern const char lbl_80222FC8[], lbl_80222FE4[], lbl_80223028[], lbl_80223040[];  // zlib messages

extern "C" int fn_8016338C(inflate_blocks_statef *s, z_streamp z)
{
  fn_801623D8(s, z, Z_NULL);
  ZFREE(z, s->window);
  ZFREE(z, s->hufts);
  ZFREE(z, s);
  return Z_OK;
}

// fn_80163408 = zlib 1.1.3 inflate_codes_new
extern "C" inflate_codes_statef *fn_80163408(uInt bl, uInt bd, inflate_huft *tl, inflate_huft *td, z_streamp z)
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
    Tracev((stderr, "inflate:       codes new\n"));
  }
  return c;
}

// inflate_codes = zlib 1.1.3 inflate_codes
extern "C" int inflate_codes(inflate_blocks_statef *s, z_streamp z, int r)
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
        r = inflate_fast(c->lbits, c->dbits, c->ltree, c->dtree, s, z);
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
      t = c->sub.code.tree + ((uInt)b & lbl_802242F8[j]);
      DUMPBITS(t->bits)
      e = (uInt)(t->exop);
      if (e == 0)               /* literal */
      {
        c->sub.lit = t->base;
        Tracevv((stderr, t->base >= 0x20 && t->base < 0x7f ?
                 "inflate:         literal '%c'\n" :
                 "inflate:         literal 0x%02x\n", t->base));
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
        Tracevv((stderr, "inflate:         end of block\n"));
        c->mode = C_WASH;
        break;
      }
      c->mode = C_BADCODE;        /* invalid code */
      z->msg = (char *)lbl_80222FC8;
      r = Z_DATA_ERROR;
      LEAVE
    case C_LENEXT:        /* i: getting length extra (have base) */
      j = c->sub.copy.get;
      NEEDBITS(j)
      c->len += (uInt)b & lbl_802242F8[j];
      DUMPBITS(j)
      c->sub.code.need = c->dbits;
      c->sub.code.tree = c->dtree;
      Tracevv((stderr, "inflate:         length %u\n", c->len));
      c->mode = C_DIST;
    case C_DIST:          /* i: get distance next */
      j = c->sub.code.need;
      NEEDBITS(j)
      t = c->sub.code.tree + ((uInt)b & lbl_802242F8[j]);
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
      z->msg = (char *)lbl_80222FE4;
      r = Z_DATA_ERROR;
      LEAVE
    case C_DISTEXT:       /* i: getting distance extra */
      j = c->sub.copy.get;
      NEEDBITS(j)
      c->sub.copy.dist += (uInt)b & lbl_802242F8[j];
      DUMPBITS(j)
      Tracevv((stderr, "inflate:         distance %u\n", c->sub.copy.dist));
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
        Assert(k < 16, "inflate_codes grabbed too many bytes")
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

// fn_80163DC8 = zlib 1.1.3 inflate_codes_free
extern "C" void fn_80163DC8(inflate_codes_statef *c, z_streamp z)
{
  ZFREE(z, c);
  Tracev((stderr, "inflate:       codes free\n"));
}

// inflate_fast = zlib 1.1.3 inflate_fast
extern "C" int inflate_fast(uInt bl, uInt bd, inflate_huft *tl, inflate_huft *td, inflate_blocks_statef *s, z_streamp z)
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
  ml = lbl_802242F8[bl];
  md = lbl_802242F8[bd];

  /* do until not enough input or output space for fast loop */
  do {                          /* assume called with m >= 258 && n >= 10 */
    /* get literal/length code */
    GRABBITS(20)                /* max bits for literal/length code */
    if ((e = (t = tl + ((uInt)b & ml))->exop) == 0)
    {
      DUMPBITS(t->bits)
      Tracevv((stderr, t->base >= 0x20 && t->base < 0x7f ?
                "inflate:         * literal '%c'\n" :
                "inflate:         * literal 0x%02x\n", t->base));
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
        c = t->base + ((uInt)b & lbl_802242F8[e]);
        DUMPBITS(e)
        Tracevv((stderr, "inflate:         * length %u\n", c));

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
            d = t->base + ((uInt)b & lbl_802242F8[e]);
            DUMPBITS(e)
            Tracevv((stderr, "inflate:         * distance %u\n", d));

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
            e = (t += ((uInt)b & lbl_802242F8[e]))->exop;
          }
          else
          {
            z->msg = (char *)lbl_80223028;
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
        if ((e = (t += ((uInt)b & lbl_802242F8[e]))->exop) == 0)
        {
          DUMPBITS(t->bits)
          Tracevv((stderr, t->base >= 0x20 && t->base < 0x7f ?
                    "inflate:         * literal '%c'\n" :
                    "inflate:         * literal 0x%02x\n", t->base));
          *q++ = (Byte)t->base;
          m--;
          break;
        }
      }
      else if (e & 32)
      {
        Tracevv((stderr, "inflate:         * end of block\n"));
        UNGRAB
        UPDATE
        return Z_STREAM_END;
      }
      else
      {
        z->msg = (char *)lbl_80223040;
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
