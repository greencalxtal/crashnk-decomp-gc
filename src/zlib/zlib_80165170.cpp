// DOL unit .text 0x80165170..0x80165444: zlib 1.1.3 inftrees.c
// inflate_trees_bits and inflate_trees_dynamic (same source as
// src/rel/rel_14445c.cpp). Flags: cflags_zlib.

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef u32 uInt;
typedef u32 uIntf;
typedef unsigned long uLong;
typedef unsigned char Byte;
typedef u8 inflate_huft;

struct ZStream {
    u8 *next_in;                             // 0x00
    uInt avail_in;                           // 0x04
    uLong total_in;                          // 0x08
    u8 *next_out;                            // 0x0C
    uInt avail_out;                          // 0x10
    uLong total_out;                         // 0x14
    char *msg;                               // 0x18
    void *state;                             // 0x1C
    void *(*zalloc)(void *, uInt, uInt);     // 0x20
    void (*zfree)(void *, void *);           // 0x24
    void *opaque;                            // 0x28
    s32 data_type;                           // 0x2C
    uLong adler;                             // 0x30
};

struct InflBlocks {
    s32 mode;                                // 0x00
    u8 sub[0x14];                            // 0x04
    uInt last;                               // 0x18
    uInt bitk;                               // 0x1C
    uLong bitb;                              // 0x20
    inflate_huft *hufts;                     // 0x24
    u8 *window;                              // 0x28
    u8 *end;                                 // 0x2C
    u8 *read;                                // 0x30
    u8 *write;                               // 0x34
    uLong (*checkfn)(uLong, const Byte *, uInt);  // 0x38
    uLong check;                             // 0x3C
};

extern "C" {
extern "C" s32 fn_80164C20(uIntf *, uInt, uInt, const uIntf *, const uIntf *, inflate_huft **, uIntf *, inflate_huft *, uInt *, uIntf *);
extern u8 lbl_80223108[];
extern u8 lbl_80223130[];
extern u8 lbl_801E8470[];
}

// Code-length tree: 19 symbols, one table build.
extern "C" s32 fn_80165170(uIntf *a0, uIntf *a1, inflate_huft **a2, inflate_huft *a3, ZStream *z) {
    uInt hn = 0;
    void *buf = z->zalloc(z->opaque, 0x13, 4);
    if (buf == 0) {
        return -4;
    }
    s32 ret = fn_80164C20(a0, 0x13, 0x13, 0, 0, a2, a1, a3, &hn, (uIntf *)buf);
    if (ret == -3) {
        z->msg = (char *)lbl_80223108;
    } else if (ret == -5 || *a1 == 0) {
        ret = -3;
        z->msg = (char *)lbl_80223130;
    }
    z->zfree(z->opaque, buf);
    return ret;
}

// Literal/length tree (257 codes), then the distance tree (a0 - 257 + 1 codes).
extern "C" s32 fn_80165268(uInt a0, uInt a1, uIntf *a2, uIntf *a3, uIntf *a4,
                inflate_huft **a5, inflate_huft **a6, inflate_huft *a7, ZStream *z) {
    u8 *T = lbl_80223108;
    u8 *R = lbl_801E8470;
    uInt hn = 0;
    void *buf = z->zalloc(z->opaque, 0x120, 4);
    if (buf == 0) {
        return -4;
    }
    s32 ret = fn_80164C20(a2, a0, 0x101, (uIntf *)(R + 0x30), (uIntf *)(R + 0xAC),
                          a5, a3, a7, &hn, (uIntf *)buf);
    if (ret != 0 || *a3 == 0) {
        // first tree failed, or came back empty
        if (ret == -3) {
            z->msg = (char *)(T + 0x4C);
        } else if (ret != -4) {
            ret = -3;
            z->msg = (char *)(T + 0x70);
        }
        z->zfree(z->opaque, buf);
        return ret;
    }
    ret = fn_80164C20((uIntf *)((u8 *)a2 + a0 * 4), a1, 0, (uIntf *)(R + 0x128), (uIntf *)(R + 0x1A0),
                      a6, a4, a7, &hn, (uIntf *)buf);
    if (ret == 0 && (*a4 != 0 || a0 <= 0x101)) {
        z->zfree(z->opaque, buf);
        return 0;
    }
    if (ret == -3) {
        z->msg = (char *)(T + 0x90);
    } else if (ret == -5) {
        ret = -3;
        z->msg = (char *)(T + 0xB0);
    } else if (ret != -4) {
        ret = -3;
        z->msg = (char *)(T + 0xCC);
    }
    z->zfree(z->opaque, buf);
    return ret;
}
