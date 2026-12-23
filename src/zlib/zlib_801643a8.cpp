// DOL unit .text 0x801643A8..0x80165170: zlib 1.1.3 inflate glue, inflateInit2,
// inflate and huft_build (the copy in main.dol, Velocity engine). Same zlib
// sources as the REL copy in src/rel/rel_14283c.cpp; the retail symbol names are
// kept. Mapping (by code shape and call graph):
//   fn_801643A8 inflateReset
//   fn_80164420 inflateEnd
//   fn_801644A0 inflateInit2_ (DEF_WBITS path via fn_80164620)
//   fn_80164620 inflateInit_
//   inflate
//   fn_80164C20 huft_build
// Flags: cflags_zlib (-O4,p as in zlib_8016338c.cpp).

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
int inflate_blocks(inflate_blocks_statef *, z_streamp, int);   // 0x801625CC
void fn_801623D8(inflate_blocks_statef *, z_streamp, uLongf *);  // inflate_blocks_reset
int fn_8016338C(inflate_blocks_statef *, z_streamp);           // inflate_blocks_free
inflate_blocks_statef *fn_801624A0(z_streamp, check_func, uInt); // inflate_blocks_new
uLong fn_80161FF4(uLong, const Bytef *, uInt);                 // adler32
voidpf fn_801655FC(voidpf, uInt, uInt);                        // zcalloc
void fn_80165624(voidpf, voidpf);                              // zcfree
}

// fn_801643A8 = zlib 1.1.3 inflateReset
extern "C" int fn_801643A8(z_streamp z)
{
  if (z == Z_NULL || z->state == Z_NULL)
    return Z_STREAM_ERROR;
  z->total_out = 0;
  z->total_in = 0;
  z->msg = Z_NULL;
  z->state->mode = z->state->nowrap ? BLOCKS : METHOD;
  fn_801623D8(z->state->blocks, z, Z_NULL);
  return Z_OK;
}

// fn_80164420 = zlib 1.1.3 inflateEnd
extern "C" int fn_80164420(z_streamp z)
{
  if (z == Z_NULL || z->state == Z_NULL || z->zfree == Z_NULL)
    return Z_STREAM_ERROR;
  if (z->state->blocks != Z_NULL)
    fn_8016338C(z->state->blocks, z);
  ZFREE(z, z->state);
  z->state = Z_NULL;
  return Z_OK;
}

// fn_801644A0 = zlib 1.1.3 inflateInit2_
extern "C" int fn_801644A0(z_streamp z, int windowBits, const char *version, int stream_size)
{
  if (version == Z_NULL || version[0] != ZLIB_VERSION[0] || stream_size != sizeof(z_stream))
    return Z_VERSION_ERROR;
  if (z == Z_NULL)
    return Z_STREAM_ERROR;
  z->msg = Z_NULL;
  if (z->zalloc == Z_NULL)
  {
    z->zalloc = fn_801655FC;
    z->opaque = Z_NULL;
  }
  if (z->zfree == Z_NULL)
    z->zfree = fn_80165624;
  z->state = (struct internal_state *)ZALLOC(z, 1, sizeof(struct internal_state));
  if (z->state == Z_NULL)
    return Z_MEM_ERROR;
  z->state->blocks = Z_NULL;
  z->state->nowrap = 0;
  if (windowBits < 0)
  {
    windowBits = -windowBits;
    z->state->nowrap = 1;
  }
  if (windowBits < 8 || windowBits > 15)
  {
    fn_80164420(z);
    return Z_STREAM_ERROR;
  }
  z->state->wbits = windowBits;
  z->state->blocks = fn_801624A0(z, z->state->nowrap ? Z_NULL : fn_80161FF4, (uInt)1 << windowBits);
  if (z->state->blocks == Z_NULL)
  {
    fn_80164420(z);
    return Z_MEM_ERROR;
  }
  fn_801643A8(z);
  return Z_OK;
}

// fn_80164620 = zlib 1.1.3 inflateInit_ (windowBits = DEF_WBITS)
extern "C" int fn_80164620(z_streamp z, const char *version, int stream_size)
{
  return fn_801644A0(z, DEF_WBITS, version, stream_size);
}

// inflate = zlib 1.1.3 inflate
extern "C" int inflate(z_streamp z, int f)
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
      Tracev((stderr, "inflate: zlib header ok\n"));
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
      r = inflate_blocks(z->state->blocks, z, r);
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
      fn_801623D8(z->state->blocks, z, &z->state->sub.check.was);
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
      Tracev((stderr, "inflate: zlib check ok\n"));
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

// fn_80164C20 = zlib 1.1.3 huft_build
extern "C" int fn_80164C20(uIntf *b, uInt n, uInt s, const uIntf *d, const uIntf *e, inflate_huft **t, uIntf *m, inflate_huft *hp, uInt *hn, uIntf *v)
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
