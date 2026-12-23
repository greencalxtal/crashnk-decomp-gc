// REL unit .text 0x2B4228..0x2B441C (carved from auto/tu_2b4228):
// builds the encoded block for arg1 into this->f0.  The size comes from
// arg1's vtable slot 3 plus this->f8; a temporary record at +0x1C, a header
// object at +0x28 and the 13-entry table object at +0x80 feed
// fn_1_2B5800, whose result becomes this->f0.  A buffer is allocated (or
// arg2 is reused when it is large enough), handed to arg1's slot 4, and the
// remainder is written through the +0x44 object; the compacted bytes go to
// slot 6 of the +0x80 object's vtable.  Reconstructed from the retail asm.
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define VFN(o, slot) ((*(void***)(o))[(slot) / 4])

struct VtObj {
    void **vt;
};

struct This4228 {
    void *f0;    // 0x00
    s32 f4;      // 0x04
    s32 f8;      // 0x08
};

struct BufC {
    s32 cap;     // 0x00
    s32 len;     // 0x04
    u8 *buf;     // 0x08
};

struct Hdr28 {
    void *vt;    // 0x00
    u8 pad[0x18];  // 0x04
};

struct Obj44 {
    u8 data[0x3c];
};

struct Obj80 {
    void *vt;         // 0x00
    u8 data[0x8c];
};

extern "C" {
u8 *fn_1_2B1A64(BufC *s, s32 size);
void fn_1_2B5744(void *o, void *src);
void fn_1_2B3E04(void *o, void *src, BufC *b, void *arg);
void *fn_1_236CD0(u32 size, s32 align);
void fn_1_236D24(void *p);
void fn_1_2B74E4(void *o);
void *fn_1_2B5800(void *o, void *arg1, void *hdr, void *table, void *p4, void *rec);
void fn_1_2B7488(void *o, s32 flags);
void fn_1_2B19C8(BufC *s, u8 v);
u8 *fn_1_2B100C(BufC *s);
void fn_1_2B3DA0(void *o, s32 flags);
extern void *lbl_1_data_38B38;
extern void *lbl_1_data_38AD0;
void *fn_1_2B4228(This4228 *self, VtObj *arg1, void *arg2, s32 arg3);
}

void *fn_1_2B4228(This4228 *self, VtObj *arg1, void *arg2, s32 arg3) {
    Obj80 obj80;
    Obj44 obj44;
    Hdr28 hdr;
    BufC buf;
    struct {
        void *p0;
        void *p1;
        void *p2;
    } rec;
    s32 n;
    s32 count;
    void *ptr;
    void *result;
    u8 *bytes;
    s32 i;

    n = ((s32(*)(VtObj *))VFN(arg1, 0xC))(arg1);
    count = self->f8 + n;
    fn_1_2B1A64(&buf, count * 0xC);
    fn_1_2B5744(&hdr, (u8 *)self + 0x18);
    fn_1_2B3E04(&obj80, (u8 *)self + 0x30, &buf, arg1);
    n = ((s32(*)(VtObj *))VFN(arg1, 0xC))(arg1);
    n = ((self->f8 + n) << 4) + 0x1B4000;
    if (arg2 != 0 && arg3 >= n) {
        ptr = arg2;
    } else {
        ptr = fn_1_236CD0(n, 0x16);
    }
    rec.p0 = ptr;
    rec.p1 = (u8 *)ptr + count * 0x10;
    rec.p2 = (u8 *)ptr + count * 0x10 + 0xF8000;
    ((void (*)(VtObj *, void *))VFN(arg1, 0x10))(arg1, ptr);
    fn_1_2B74E4(&obj44);
    result = fn_1_2B5800(&obj44, arg1, &hdr, &obj80, (u8 *)self + 4, &rec);
    ((void (*)(Obj80 *, void *, Obj44 *, s32))VFN(&obj80, 0x14))(&obj80, result, &obj44, 0x2000);
    fn_1_2B7488(&obj44, -1);
    if (ptr != arg2) {
        fn_1_236D24(ptr);
    }
    self->f0 = result;
    for (i = 0; i < 0x20; i++) {
        fn_1_2B19C8(&buf, 0);
    }
    bytes = fn_1_2B100C(&buf);
    *(s32 *)bytes = buf.cap;
    ((void (*)(Obj80 *, void *, u8 *))VFN(&obj80, 0x18))(&obj80, result, bytes + 0x10);
    fn_1_2B3DA0(&obj80, -1);
    hdr.vt = &lbl_1_data_38B38;
    hdr.vt = &lbl_1_data_38AD0;
    return bytes;
}
