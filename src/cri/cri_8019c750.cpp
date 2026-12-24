// cri unit .text 0x8019C750-0x8019CDEC
// ADX header: read the format, derive the decryption keys, set up the decoder.

#include "include/cri_adxb.h"

#pragma optimize_for_size off
#pragma use_lmw_stmw on

extern "C" {
int sprintf(char* s, const char* fmt, ...);
void fn_8019E508(const char* msg, const char* name);
int fn_8019DCD8(unsigned char* data, int len, short* hdrSize, signed char* type, signed char* bits,
                signed char* blk, signed char* ch, int* rate, int* total, int* spb);
int fn_8019DC40(unsigned char* data, int len, unsigned char* version, unsigned char* flags);
int fn_8019DC90(unsigned char* data, int len, short* out);
int fn_8019DB70(unsigned char* data, int len, short* a, short* b);
void fn_801A53A4(void* dec, short a, short b, short c);
void fn_801A53FC(void* dec, int rate, int arg);
void fn_801A53D8(void* dec, const short* h0, const short* h1);
int fn_8019DA54(unsigned char* data, int len, int* a, short* b, short* c, int* d, int* e, int* f, int* g);
int fn_8019D8EC(unsigned char* data, int len, int* a, void* b, short* c, short* d);

extern const char lbl_801E8790[];  // +0x30: key table, +0x830: strings

struct AdxbGlobal {
    int count;
    int pad[2];
    short key[3];
};
extern AdxbGlobal lbl_80260980;

static inline short key(const short* table, const char* s, int start) {
    short k = table[start];
    for (int i = 0; i < 8; i++) {
        k = table[k * table[0x80 + (signed char)s[i]] % 0x400];
    }
    return k;
}

int fn_8019C750(Adxb* p, unsigned char* data, int len) {
    short hdrSize;
    p->x2 = 1;
    if (fn_8019DCD8(data, len, &hdrSize, &p->type, &p->bits, &p->blk, &p->ch, &p->rate, &p->total, &p->spb) < 0) {
        return 0;
    }
    if (p->type > 4) {
        if (p->xB0 == 0) {
            fn_8019E508(lbl_801E8790 + 0x838, lbl_801E8790 + 0x858);
            return -1;
        }
        p->bits = 8;
        p->blk = p->ch * 0xC0;
        p->spb = 0x60;
        p->fmt = 10;
        p->x1C = 0;
        p->x24 = 0;
        p->x26 = 0;
        p->x20 = 0;
        p->x28 = 0;
        p->x2C = 0;
        p->x30 = 0;
        p->x34 = 0;
        p->x88 = 0;
    } else {
        unsigned char version;
        unsigned char flags;
        short k1, k2, k3;
        if (fn_8019DC40(data, len, &version, &flags) < 0) {
            return 0;
        }
        if (version < 4) {
            k1 = 0;
            k2 = 0;
            k3 = 0;
        } else if (flags >= 0x10) {
            char str[0x10];
            sprintf(str, lbl_801E8790 + 0x830, p->total);
            if (lbl_80260980.count == 0) {
                lbl_80260980.count++;
            }
            const short* table = (const short*)(lbl_801E8790 + 0x30);
            k1 = key(table, str, 0x100);
            k2 = key(table, str, 0x200);
            k3 = key(table, str, 0x300);
        } else if (flags >= 8) {
            if (p->key[0] == 0 && p->key[1] == 0 && p->key[2] == 0) {
                p->key[0] = lbl_80260980.key[0];
                p->key[1] = lbl_80260980.key[1];
                p->key[2] = lbl_80260980.key[2];
            }
            k1 = p->key[0];
            k2 = p->key[1];
            k3 = p->key[2];
        } else {
            k1 = 0;
            k2 = 0;
            k3 = 0;
        }
        int err = 0;
        if (err < 0) {
            return -1;
        }
        fn_801A53A4(p->dec, k1, k2, k3);
        if (fn_8019DC90(data, len, &p->x1C) < 0) {
            return 0;
        }
        short h1[2];
        short h0[2];
        if (fn_8019DB70(data, len, h0, h1) < 0) {
            return 0;
        }
        fn_801A53FC(p->dec, p->rate, p->x1C);
        fn_801A53D8(p->dec, h0, h1);
        fn_8019DA54(data, len, &p->x20, &p->x24, &p->x26, &p->x28, &p->x2C, &p->x30, &p->x34);
        fn_8019D8EC(data, len, &p->xBC, p->xC0, &p->xD0, &p->xD2);
        p->fmt = 0;
    }
    p->x50 = p->ch;
    p->x54 = p->blk;
    p->x58 = p->spb;
    p->x5C = p->x3C;
    p->x60 = p->x40;
    p->x64 = p->x44;
    p->x8C = 0;
    return hdrSize;
}
}
