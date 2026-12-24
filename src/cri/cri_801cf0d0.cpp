// cri unit .text 0x801CF0D0-0x801CF6E4
// Copies every field of a parsed stream record into the caller's int array.

typedef unsigned char u8;

extern "C" {
int fn_801DDD9C(void* p, int* out);
int fn_801DD2A0(void* p, int* out);
int fn_801DD724(void* p, int* out);
int fn_801DD69C(void* p, int* out);
int fn_801DD604(void* p, int* out);
int fn_801DD56C(void* p, int* out);
int fn_801DD4E4(void* p, int* out);
int fn_801DD45C(void* p, int* out);
int fn_801DD3D4(void* p, int* out);
int fn_801DD34C(void* p, int* out);
int fn_801DD208(void* p, int* out);
int fn_801DD170(void* p, int* out);
int fn_801DD0D8(void* p, int* out);
int fn_801DD7BC(void* p, int* a, int* b);
int fn_801DC750(void* p, u8 c, int* out0, int* out1);
int fn_801DDCAC(void* p, u8 c, int* out);
int fn_801DCF90(void* p, u8 c, int* out);
int fn_801DCE34(void* p, u8 c, int* out);
int fn_801DCCEC(void* p, u8 c, int* out);
int fn_801DCB94(void* p, u8 c, int* out);
int fn_801DCA4C(void* p, u8 c, int* out);
int fn_801DC8DC(void* p, u8 c, int* out);
int fn_801DC598(void* p, u8 c, int* out);
int fn_801DD960(void* p, u8 c, int* out);
int fn_801DC418(void* p, u8 c, int* out);
int fn_801DC298(void* p, u8 c, int* out);
int fn_801DC114(void* p, u8 c, int* out);
int fn_801DBF90(void* p, u8 c, int* out);
int fn_801DBE10(void* p, u8 c, int* out);
int fn_801DBC7C(void* p, u8 c, int* out);
int fn_801DBAE8(void* p, u8 c, int* out);
}

// First stream id in [first, last] present in the record, or 0.
static inline int find_stream(void* p, int first, int last) {
    int c;
    for (c = first; c <= last; c++) {
        int v;
        if (fn_801DDCAC(p, (u8)c, &v) && v != 0) return c;
    }
    return 0;
}

extern "C" void fn_801CF0D0(void* p, int* o) {
    int flag;
    int a;
    int b;
    int v;
    int ver;
    int c;
    if (!fn_801DDD9C(p, &flag)) flag = 0;
    if (flag == 0) return;
    if (!fn_801DD7BC(p, &a, &b)) {
        a = 0;
        b = 0;
    }
    o[1] = a;
    o[2] = b;
    ver = o[1] * 100 + o[2];
    if (!fn_801DD2A0(p, &v)) v = 0;
    if (ver < 110) v = -v;
    o[3] = v;
    if (!fn_801DD724(p, &v)) v = -1;
    o[0x4] = v;
    if (!fn_801DD69C(p, &v)) v = -1;
    o[0x5] = v;
    if (!fn_801DD604(p, &v)) v = -1;
    o[0x6] = v;
    if (o[6] == -1) o[6] = 2;
    if (!fn_801DD56C(p, &v)) v = -1;
    o[0x7] = v;
    if (!fn_801DD4E4(p, &v)) v = -1;
    o[0x8] = v;
    if (!fn_801DD45C(p, &v)) v = -1;
    o[0x9] = v;
    if (!fn_801DD3D4(p, &v)) v = -1;
    o[0xa] = v;
    if (!fn_801DD34C(p, &v)) v = -1;
    o[0xb] = v;
    if (!fn_801DD208(p, &v)) v = -1;
    o[0xc] = v;
    if (!fn_801DD170(p, &v)) v = -1;
    o[0xd] = v;
    if (!fn_801DD0D8(p, &v)) v = -1;
    o[0xe] = v;
    o[0xf] = find_stream(p, 0xbd, 0xbd);
    o[0x10] = find_stream(p, 0xbf, 0xbf);
    o[0x11] = find_stream(p, 0xc0, 0xdf);
    o[0x12] = find_stream(p, 0xe0, 0xef);
    c = o[0x11];
    if (c != 0) {
        if (!fn_801DCF90(p, (u8)c, &v)) v = -1;
        o[0x13] = v;
        if (!fn_801DCE34(p, (u8)c, &v)) v = -1;
        o[0x14] = v;
        if (!fn_801DCCEC(p, (u8)c, &v)) v = -1;
        o[0x15] = v;
        if (!fn_801DCB94(p, (u8)c, &v)) v = -1;
        o[0x16] = v;
    }
    c = o[0x12];
    if (!fn_801DCA4C(p, (u8)c, &v)) v = -1;
    o[0x17] = v;
    if (!fn_801DC8DC(p, (u8)c, &v)) v = -1;
    o[0x18] = v;
    if (!fn_801DC750(p, (u8)c, &o[0x19], &o[0x1a])) {
        o[0x19] = -1;
        o[0x1a] = -1;
    }
    if (!fn_801DC598(p, (u8)c, &v)) v = -1;
    o[0x1b] = v;
    if (!fn_801DD960(p, (u8)c, &flag)) flag = 0;
    o[0x1c] = flag != 0;
    if (flag != 0) {
        if (!fn_801DC418(p, (u8)c, &v)) v = -1;
        o[0x1d] = v;
        if (!fn_801DC298(p, (u8)c, &v)) v = -1;
        o[0x1e] = v;
        if (!fn_801DC114(p, (u8)c, &v)) v = -1;
        o[0x1f] = v;
        if (!fn_801DBF90(p, (u8)c, &v)) v = -1;
        o[0x20] = v;
        if (!fn_801DBE10(p, (u8)c, &v)) v = -1;
        o[0x21] = v;
        if (!fn_801DBC7C(p, (u8)c, &v)) v = -1;
        o[0x22] = v;
        if (!fn_801DBAE8(p, (u8)c, &v)) v = -1;
        o[0x23] = v;
    }
    o[0] = 1;
}
