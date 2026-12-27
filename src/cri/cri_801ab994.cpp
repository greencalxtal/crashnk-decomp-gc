// CRI SVM (callbacks, critical section and error report) and the ADXT
// handle accessors (.text 0x801AB994..0x801AC554).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.
#include "stdarg.h"

#pragma auto_inline off  // retail calls these, it does not inline them

extern "C" {
void* memset(void* p, int v, unsigned long n);
char* strncpy(char* dst, const char* src, unsigned long n);
int vsprintf(char* s, const char* fmt, va_list arg);
void fn_801ABF68(const char* fmt, ...);

struct SvmCb {
    void (*func)(void* obj);
    void* obj;
};

struct SvmErrCb {
    void (*func)(void* obj, const char* msg);
    void* obj;
};

struct SvmErr3Cb {
    void (*func)(void* obj, const char* msg, int arg);
    void* obj;
};

struct SvmFunc {
    int (*func)(void* obj);
    void* obj;
};

struct Svm {
    int x0;
    int count;           // +0x4
    int type;            // +0x8
    char padC[0x24];
    char msg[0x80];      // +0x30
    SvmErrCb err;        // +0xB0
    SvmCb leave;         // +0xB8
    SvmCb enter;         // +0xC0
    SvmFunc single[8];   // +0xC8
    SvmFunc tbl[8][6];   // +0x108
};

struct Adxt {
    char x0;
    signed char x1;     // +0x1
    char pad2[2];
    int sfreq;          // +0x4
    int x8;
    int xC;
    int x10;
    int x14;
    int x18;
};

extern Svm lbl_80276120;
extern char lbl_80276150[];
extern SvmErrCb lbl_802761D0;
extern SvmErr3Cb lbl_802763E8;
extern const char lbl_801EAE88[];
extern const char lbl_801EAEBC[];
extern const char lbl_801EAFDC[];
extern const char lbl_801EAFFC[];
extern const char lbl_801EB16C[];
extern const char lbl_801EB184[];
extern const char lbl_801EB19C[];
}

// through a pointer: retail forms &s->enter before reading obj
static inline void svmCall(SvmCb* cb) { cb->func(cb->obj); }

static inline void svmLock(int type) {
    Svm* s = &lbl_80276120;
    if (s->enter.func) {
        svmCall(&s->enter);
        if (s->count == 0)
            s->type = type;
        s->count++;
    }
}

static inline void svmUnlock(int type) {
    Svm* s = &lbl_80276120;
    if (s->leave.func) {
        if (--s->count == 0) {
            if (s->type != type)
                fn_801ABF68(lbl_801EAEBC, s->type, type);
            s->type = 0;
        }
        svmCall(&s->leave);
    }
}

static inline void svmReport(const char* m) {
    Svm* s = &lbl_80276120;
    strncpy(s->msg, m, 0x7F);
    if (s->err.func)
        s->err.func(s->err.obj, s->msg);
}

extern "C" void fn_801AB994(int id, int (*func)(void*), void* obj) {
    svmLock(1);
    lbl_80276120.single[id].func = func;
    lbl_80276120.single[id].obj = obj;
    svmUnlock(1);
}

extern "C" void fn_801ABA98(int a, int b, int (*func)(void*), void* obj) {
    if (b < 0 || b >= 6)
        svmReport(lbl_801EAE88 + 0xD0);
    if (a < 0 || b >= 8)  // sic: retail tests b against 8 here
        svmReport(lbl_801EAE88 + 0xF4);
    svmLock(1);
    SvmFunc* p = &lbl_80276120.tbl[a][b];
    if (p->func)
        svmReport(lbl_801EAE88 + 0x11C);
    p->func = func;
    p->obj = obj;
    svmUnlock(1);
}

extern "C" void fn_801ABC4C(int a, int b) {
    if (b < 0 || b >= 6)
        svmReport(lbl_801EAFDC);
    svmLock(1);
    lbl_80276120.tbl[a][b].func = 0;
    lbl_80276120.tbl[a][b].obj = 0;
    svmUnlock(1);
}

extern "C" int fn_801ABD94(int a, int (*func)(void*), void* obj) {
    int i;
    svmLock(1);
    SvmFunc* p = lbl_80276120.tbl[a];
    for (i = 0; i < 6; i++, p++) {
        if (p->func == 0) {
            p->func = func;
            p->obj = obj;
            break;
        }
    }
    if (i == 6)
        svmReport(lbl_801EAFFC);
    svmUnlock(1);
    return i == 6 ? -1 : i;
}

extern "C" void fn_801ABF10(const char* m) {
    strncpy(lbl_80276150, m, 0x7F);
    if (lbl_802761D0.func)
        lbl_802761D0.func(lbl_802761D0.obj, lbl_80276150);
}

extern "C" void fn_801ABF68(const char* fmt, ...) {
    va_list args;
    memset(lbl_80276150, 0, 0x80);
#ifdef PORT
    va_start(args, fmt);
#else
    __builtin_va_info(&args);  // va_start: stdarg.h's builtin is unknown to GC/2.7
#endif
    vsprintf(lbl_80276150, fmt, args);
    if (lbl_802761D0.func)
        lbl_802761D0.func(lbl_802761D0.obj, lbl_80276150);
}

extern "C" void fn_801AC040(void) {
    svmUnlock(5);
}

extern "C" void fn_801AC0D0(void) {
    svmUnlock(3);
}

extern "C" void fn_801AC160(void) {
    svmLock(5);
}

extern "C" void fn_801AC1C8(void) {
    svmLock(3);
}

extern "C" void fn_801AC230(void) {
    svmUnlock(1);
}

extern "C" void fn_801AC2C0(void) {
    svmLock(1);
}

static inline void adxtError(const char* m) {
    if (lbl_802763E8.func)
        lbl_802763E8.func(lbl_802763E8.obj, m, 0);
}

extern "C" int fn_801AC328(Adxt* a) {
    if (a == 0) {
        adxtError(lbl_801EB16C);
        return 0;
    }
    return a->x14;
}

extern "C" void fn_801AC388(Adxt* a, int sfreq) {
    if (a == 0) {
        adxtError(lbl_801EB184);
        return;
    }
    int total = a->x10 * a->sfreq;
    a->sfreq = sfreq;
    a->xC = (a->sfreq + a->x8 - 1) / a->sfreq;
    a->x10 = total / a->sfreq;
    a->x14 = a->x18 * sfreq;
}

extern "C" int fn_801AC420(Adxt* a) {
    if (a == 0) {
        adxtError(lbl_801EB19C);
        return 0;
    }
    return a->sfreq;
}

extern "C" int fn_801AC480(Adxt* a) {
    if (a == 0) {
        adxtError(lbl_801EB16C);
        return 0;
    }
    return a->x1;
}

extern "C" void fn_801AC4E4(Adxt* a) {
    if (a == 0) {
        adxtError(lbl_801EB16C);
        return;
    }
    fn_801AC2C0();
    a->x1 = 0;
    fn_801AC230();
}
