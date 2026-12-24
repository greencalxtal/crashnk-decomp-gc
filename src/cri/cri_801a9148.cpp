// CRI ADX stream DVD slots: the completion scan, the state reset, the flag setter and the
// debug print (.text 0x801A9148..0x801A93F8)
#include "sdk/msl/stdarg.h"

// one stream: the fields below, the DVD command block at +0x28 (100 bytes)
struct Stm {
    unsigned char b0;   // +0x0 slot in use (1)
    char pad1;
    unsigned char b2;   // +0x2 state: 0 idle, 1 done, 2 reading, 3 error
    char pad3[5];
    void* buf;          // +0x8
    int status;         // +0xC DVD command status
    int x10;            // +0x10 block size
    int x14;            // +0x14 limit
    int x18;
    int x1C;            // +0x1C position in blocks
    int x20;            // +0x20 bytes of the current transfer
    int x24;            // +0x24 length
    char cb[0x3C];      // +0x28 DVD command block
};

// the DVD state: the error callback (obj at +0xC, func at +0x10) and the 40 slots
struct AdxDvd {
    int st;             // +0x0
    unsigned char f4;   // +0x4
    char pad5[3];
    int f8;             // +0x8
    void* obj;          // +0xC
    void (*func)(void* obj, const char* m, int lvl);  // +0x10
    Stm slots[40];      // +0x14
};

// the debug print buffer: callback at +0, its context at +4, the text at +8
struct DbgOut {
    void (*func)(void* ctx, const char* msg);
    void* ctx;
    char buf[0x100];
};

extern "C" {
extern AdxDvd lbl_8026DB28;
extern int lbl_8022D4B8;
extern DbgOut lbl_8026EBE0;
extern char lbl_8026EAE0[];
extern char lbl_8022D450[];

int DVDGetCommandBlockStatus(const void* block);
int DVDGetTransferredSize(void* block);
void DCInvalidateRange(void* addr, unsigned int n);
void DCStoreRange(void* addr, unsigned int n);
void* memset(void* d, int c, unsigned long n);
int vsprintf(char* d, const char* fmt, va_list ap);
}

// one slot of the stream read: a finished read is cleared, an error is flagged
static void adxSlotStep(AdxDvd* d, Stm* s) {
    s->status = DVDGetCommandBlockStatus(s->cb);
    d->st = s->status;
    if (s->status == 0) {
        int nbytes = s->x24 * s->x10;
        DCInvalidateRange(s->buf, nbytes);
        s->x20 = nbytes;
        s->x1C += s->x24;
        if (s->x1C * s->x10 > s->x14) {
            int excess = s->x1C * s->x10 - s->x14;
            unsigned char* p = (unsigned char*)s->buf + s->x20 - excess;
            memset(p, 0, excess);
            DCStoreRange(p, excess);
        }
        s->b2 = 1;
        d->f4 = 1;
    } else if (s->status == 10) {
        int got = DVDGetTransferredSize(s->cb);
        DCInvalidateRange(s->buf, got);
        d->f4 = 0;
        s->x20 = (got / s->x10) * s->x10;
        s->x1C += got / s->x10;
        s->b2 = 0;
    } else if (s->status == -1) {
        s->b2 = 3;
        d->f4 = 3;
    }
}

extern "C" {

void fn_801A9148(void) {
    AdxDvd* d = &lbl_8026DB28;
    for (int k = 0; k < 40; k++) {
        Stm* s = &d->slots[k];
        if (s->b0 == 1 && s->b2 == 2) adxSlotStep(d, s);
    }
}

void* fn_801A92C0(void) {
    AdxDvd* d = &lbl_8026DB28;
    memset(lbl_8026EAE0, 0, 0x100);
    volatile int* keep = (volatile int*)((char*)d + 0xFB4);
    *keep = *keep;
    d->func = 0;
    d->obj = 0;
    memset(d, 0, 0xC);
    return lbl_8022D450;
}

void fn_801A932C(int a, int b, int c, int v) {
    lbl_8022D4B8 = v;
}

void fn_801A9338(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsprintf(lbl_8026EBE0.buf, fmt, ap);
    va_end(ap);
    if (lbl_8026EBE0.func) lbl_8026EBE0.func(lbl_8026EBE0.ctx, lbl_8026EBE0.buf);
}

}
