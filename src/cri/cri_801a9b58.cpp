// CRI LSC (ADX linked stream control) and the SJ memory-stream basics
// (.text 0x801A9B58..0x801AA4C0).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

#pragma auto_inline off  // retail calls these, it does not inline them

extern "C" {
void* memset(void* p, int v, unsigned long n);
int OSDisableInterrupts(void);
int OSRestoreInterrupts(int level);
void fn_801A1650(void* stm, void* thr, void* ctx);
void fn_801A1CEC(void* stm, int arg);
void fn_801A1E6C(void* stm);
void fn_801A1F64(void* stm);
int fn_801A1FE8(void* stm);
void fn_801A2004(void* stm, int ofs);
int fn_801A2054(void* stm);
void fn_801A225C(void* stm);
void fn_801A23AC(void* stm, int a, int b, int c, int d);
void fn_801A9338(const char* fmt, ...);
void fn_801A93F8(int a, int b);
void fn_801A942C(int* lock);
void fn_801A944C(int* lock);
void fn_801A94A8(void);
void fn_801A9808(void* lsc, int a, int b, int c, int d);
void fn_801A9A80(void* lsc);
extern const char lbl_801EAD6C[];
extern const char lbl_801EAD98[];
extern const int lbl_801EADF8[];
extern const char lbl_801EAE00[];
extern int lbl_8026ECF8;
extern char lbl_8026ECFC[];
extern int lbl_80271080;
extern int lbl_80271084;
}

struct SjIf {
    void* pad[9];
    int (*getNumData)(void* sj, int id);  // +0x24
};

struct LscEnt {
    int x0;
    int name;   // +0x4
    int x8;
    int dir;    // +0xC
    int ofs;    // +0x10
    int nsct;   // +0x14
    int stat;   // +0x18
    int nread;  // +0x1C
};

struct Lsc {  // 0x238
    signed char used;  // +0x0
    unsigned char stat;  // +0x1
    signed char reading;  // +0x2
    unsigned char fromFile;  // +0x3
    unsigned char pause;  // +0x4
    char pad5[3];
    SjIf** sj;  // +0x8
    int padC[2];
    int thr;    // +0x14
    int total;  // +0x18
    int x1c;
    int rd;     // +0x20
    int num;    // +0x24
    void* stm;  // +0x28
    int nsct;   // +0x2C
    int pad30[2];
    LscEnt ent[16];  // +0x38
};

struct Ck {
    char* data;
    int len;
};

struct SjMem {
    void* vt;       // +0x0
    int used;       // +0x4
    const void* uuid;  // +0x8
    int num;        // +0xC
    int pos;        // +0x10
    char* buf;      // +0x14
    int size;       // +0x18
    void (*err)(void* obj, int code);  // +0x1C
    void* errobj;   // +0x20
};

extern "C" void* LSC_Create(SjIf** sj) {
    int lock;
    if (sj == 0) {
        fn_801A9338(lbl_801EAD6C);
        return 0;
    }
    fn_801A944C(&lock);
    Lsc* h = 0;
    for (int i = 0; i < 16; i++) {
        Lsc* t = &((Lsc*)lbl_8026ECFC)[i];
        if (t->used == 0) {
            h = t;
            break;
        }
    }
    if (h == 0) {
        fn_801A9338(lbl_801EAD98);
    } else {
        h->sj = sj;
        h->stat = 0;
        int a = (*sj)->getNumData(sj, 1);
        h->total = (*sj)->getNumData(sj, 0) + a;
        h->thr = h->total * 8 / 10;
        for (int i = 0; i < 16; i++)
            h->ent[i].stat = 0;
        h->used = 1;
    }
    fn_801A942C(&lock);
    return h;
}

extern "C" void fn_801A9CE4(void) {
    int lock;
    fn_801A944C(&lock);
    if (--lbl_8026ECF8 == 0) {
        Lsc* h = (Lsc*)lbl_8026ECFC;
        for (int i = 0; i < 16; i++, h++) {
            if (h->used == 1)
                fn_801A9A80(h);
        }
        memset(lbl_8026ECFC, 0, 0x2380);
        fn_801A93F8(0, 0);
    }
    fn_801A942C(&lock);
}

extern "C" void fn_801A9D88(void) {
    int lock;
    *(const volatile int*)lbl_801EADF8;  // keeps the version string linked
    fn_801A944C(&lock);
    if (lbl_8026ECF8 == 0) {
        memset(lbl_8026ECFC, 0, 0x2380);
        fn_801A93F8(0, 0);
    }
    lbl_8026ECF8++;
    fn_801A942C(&lock);
}

extern "C" void fn_801A9E00(Lsc* h) {
    if (h->pause == 1)
        return;
    if (h->stat != 2)
        return;
    if (h->num <= 0)
        return;
    LscEnt* e = &h->ent[h->rd];
    if (e->stat == 1) {
        if (h->stm == 0) {
            fn_801A9338(lbl_801EAE00);
        } else {
            int st = fn_801A2054(h->stm);
            if (st == 4) {
                h->stat = 3;
            } else if (st == 2) {
                e->nread = fn_801A1FE8(h->stm);
            } else if (st == 3) {
                e->nread = h->nsct;
                e->stat = 2;
            }
        }
    }
    e = &h->ent[h->rd];
    if (e->stat == 2) {
        int name = 0, dir = 0, ofs = 0, nsct = 0;
        if (h->stm != 0) {
            if (h->fromFile == 1) {
                e = &h->ent[h->rd];
                name = e->name;
                dir = e->dir;
                ofs = e->ofs;
                nsct = e->nsct;
            }
            h->num--;
            h->rd = (h->rd + 1) % 16;
            if (h->num <= 0) {
                fn_801A94A8();
                h->stat = 1;
            }
            if (h->fromFile == 1)
                fn_801A9808(h, name, dir, ofs, nsct);
        }
    }
    e = &h->ent[h->rd];
    if (e->stat == 0 && h->num > 0) {
        fn_801A1E6C(h->stm);
        fn_801A225C(h->stm);
        fn_801A23AC(h->stm, e->name, e->dir, e->ofs, e->nsct);
        fn_801A1CEC(h->stm, e->nsct);
        h->nsct = e->nsct;
        e->nread = 0;
        h->reading = 0;
        if (h->reading == 0) {
            fn_801A1650(h->stm, (void*)h->thr, (void*)h->total);
            fn_801A2004(h->stm, 0);
            fn_801A1F64(h->stm);
            h->reading = 1;
        }
        e->stat = 1;
    }
}

extern "C" void fn_801AA048(void) {
    lbl_80271080--;
    if (lbl_80271080 == 0)
        OSRestoreInterrupts(lbl_80271084);
}

extern "C" void fn_801AA094(void) {
    if (lbl_80271080 == 0)
        lbl_80271084 = OSDisableInterrupts();
    lbl_80271080++;
}

extern "C" int fn_801AA0E0(SjMem* h, int id, int nbyte, int* out) {
    int n;
    fn_801AA094();
    if (id == 0) {
        n = 0;
    } else if (id == 1) {
        n = h->num < nbyte ? h->num : nbyte;
    } else {
        n = 0;
        if (h->err)
            h->err(h->errobj, -3);
    }
    *out = n;
    fn_801AA048();
    return nbyte == n;
}

extern "C" void fn_801AA198(SjMem* h, int id, Ck* ck) {
    if (ck->len <= 0 || ck->data == 0)
        return;
    fn_801AA094();
    if (id == 0) {
        if (h->err)
            h->err(h->errobj, -3);
    } else if (id == 1) {
        int pos = h->pos - ck->len;
        if (pos < 0)
            pos = 0;
        h->pos = pos;
        int num = h->num + ck->len;
        h->num = h->size < num ? h->size : num;
        if (pos != ck->data - h->buf) {
            if (h->err)
                h->err(h->errobj, -3);
        }
    } else {
        ck->len = 0;
        ck->data = 0;
        if (h->err)
            h->err(h->errobj, -3);
    }
    fn_801AA048();
}

extern "C" void fn_801AA2C8(SjMem* h, unsigned int id, Ck* ck) {
    if (ck->len <= 0 || ck->data == 0)
        return;
    fn_801AA094();
    if (id > 1) {
        ck->len = 0;
        ck->data = 0;
        if (h->err)
            h->err(h->errobj, -3);
    }
    fn_801AA048();
}

extern "C" void fn_801AA35C(SjMem* h, int id, int nbyte, Ck* ck) {
    fn_801AA094();
    if (id == 0) {
        ck->len = 0;
        ck->data = 0;
    } else if (id == 1) {
        ck->len = h->num < nbyte ? h->num : nbyte;
        ck->data = h->buf + h->pos;
        h->pos += ck->len;
        h->num -= ck->len;
    } else {
        ck->len = 0;
        ck->data = 0;
        if (h->err)
            h->err(h->errobj, -3);
    }
    fn_801AA048();
}

extern "C" int fn_801AA444(SjMem* h, int id) {
    if (id == 1)
        return h->num;
    if (id == 0)
        return 0;
    if (h->err)
        h->err(h->errobj, -3);
    return 0;
}

extern "C" void fn_801AA4A0(SjMem* h) {
    h->num = h->size;
    h->pos = 0;
}

extern "C" void fn_801AA4B4(SjMem* h, void (*err)(void*, int), void* obj) {
    h->err = err;
    h->errobj = obj;
}
