// cri unit .text 0x801CF0D0-0x801CF6E4
// Fills the 0x90-byte stream descriptor `o` from the record at p: each field is one
// fn_801DD.../fn_801DC.../fn_801DB... query that yields -1 (or 0) when the query fails.
// Byte +0 is set to 1 when the descriptor is complete.

#define FI(p, off) (*(int*)((char*)(p) + (off)))

extern "C" {
int fn_801DDD9C(void* p, int* flag);
int fn_801DD7BC(void* p, int* a, int* b);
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
int fn_801DDCAC(void* p, int c, int* out);
int fn_801DCF90(void* p, int c, int* out);
int fn_801DCE34(void* p, int c, int* out);
int fn_801DCCEC(void* p, int c, int* out);
int fn_801DCB94(void* p, int c, int* out);
int fn_801DCA4C(void* p, int c, int* out);
int fn_801DC8DC(void* p, int c, int* out);
int fn_801DC750(void* p, int c, int* a, int* b);
int fn_801DC598(void* p, int c, int* out);
int fn_801DD960(void* p, int c, int* out);
int fn_801DC418(void* p, int c, int* out);
int fn_801DC298(void* p, int c, int* out);
int fn_801DC114(void* p, int c, int* out);
int fn_801DBF90(void* p, int c, int* out);
int fn_801DBE10(void* p, int c, int* out);
int fn_801DBC7C(void* p, int c, int* out);
int fn_801DBAE8(void* p, int c, int* out);
}

extern "C" void fn_801CF0D0(void* p, void* out) {
    char* o = (char*)out;
    int flag = 0;
    int a = 0, b = 0, v88 = 0, rate;
    int c44, c48, v;
    if (fn_801DDD9C(p, &flag) == 0) flag = 0;
    if (flag == 0) return;
    if (fn_801DD7BC(p, &a, &b) == 0) {
        a = 0;
        b = 0;
    }
    FI(o, 0x4) = a;
    FI(o, 0x8) = b;
    rate = b + a * 100;
    if (fn_801DD2A0(p, &v88) == 0) v88 = 0;
    if (rate < 0x6E) v88 = -v88;
    FI(o, 0xC) = v88;

    v = 0; FI(o, 0x10) = fn_801DD724(p, &v) ? v : -1;
    v = 0; FI(o, 0x14) = fn_801DD69C(p, &v) ? v : -1;
    v = 0; FI(o, 0x18) = fn_801DD604(p, &v) ? v : -1;
    if (FI(o, 0x18) == -1) FI(o, 0x18) = 2;
    v = 0; FI(o, 0x1C) = fn_801DD56C(p, &v) ? v : -1;
    v = 0; FI(o, 0x20) = fn_801DD4E4(p, &v) ? v : -1;
    v = 0; FI(o, 0x24) = fn_801DD45C(p, &v) ? v : -1;
    v = 0; FI(o, 0x28) = fn_801DD3D4(p, &v) ? v : -1;
    v = 0; FI(o, 0x2C) = fn_801DD34C(p, &v) ? v : -1;
    v = 0; FI(o, 0x30) = fn_801DD208(p, &v) ? v : -1;
    v = 0; FI(o, 0x34) = fn_801DD170(p, &v) ? v : -1;
    v = 0; FI(o, 0x38) = fn_801DD0D8(p, &v) ? v : -1;

    v = 0; FI(o, 0x3C) = (fn_801DDCAC(p, 0xBD, &v) && v != 0) ? 0xBD : 0;
    v = 0; FI(o, 0x40) = (fn_801DDCAC(p, 0xBF, &v) && v != 0) ? 0xBF : 0;

    c44 = 0xC0;
    for (;;) {
        v = 0;
        if (fn_801DDCAC(p, c44, &v) && v != 0) break;
        c44++;
        if (c44 > 0xDF) {
            c44 = 0;
            break;
        }
    }
    FI(o, 0x44) = c44;

    c48 = 0xE0;
    for (;;) {
        v = 0;
        if (fn_801DDCAC(p, c48, &v) && v != 0) break;
        c48++;
        if (c48 > 0xEF) {
            c48 = 0;
            break;
        }
    }
    FI(o, 0x48) = c48;

    if (c44 != 0) {
        v = 0; FI(o, 0x4C) = fn_801DCF90(p, c44, &v) ? v : -1;
        v = 0; FI(o, 0x50) = fn_801DCE34(p, c44, &v) ? v : -1;
        v = 0; FI(o, 0x54) = fn_801DCCEC(p, c44, &v) ? v : -1;
        v = 0; FI(o, 0x58) = fn_801DCB94(p, c44, &v) ? v : -1;
    }

    v = 0; FI(o, 0x5C) = fn_801DCA4C(p, c48, &v) ? v : -1;
    v = 0; FI(o, 0x60) = fn_801DC8DC(p, c48, &v) ? v : -1;
    if (fn_801DC750(p, c48, &FI(o, 0x64), &FI(o, 0x68)) == 0) {
        FI(o, 0x64) = -1;
        FI(o, 0x68) = -1;
    }
    v = 0; FI(o, 0x6C) = fn_801DC598(p, c48, &v) ? v : -1;

    v = 0;
    if (fn_801DD960(p, c48, &v) == 0) v = 0;
    FI(o, 0x70) = v != 0;
    if (v == 0) {
        o[0] = 1;
        return;
    }
    v = 0; FI(o, 0x74) = fn_801DC418(p, c48, &v) ? v : -1;
    v = 0; FI(o, 0x78) = fn_801DC298(p, c48, &v) ? v : -1;
    v = 0; FI(o, 0x7C) = fn_801DC114(p, c48, &v) ? v : -1;
    v = 0; FI(o, 0x80) = fn_801DBF90(p, c48, &v) ? v : -1;
    v = 0; FI(o, 0x84) = fn_801DBE10(p, c48, &v) ? v : -1;
    v = 0; FI(o, 0x88) = fn_801DBC7C(p, c48, &v) ? v : -1;
    v = 0; FI(o, 0x8C) = fn_801DBAE8(p, c48, &v) ? v : -1;
    o[0] = 1;
}
