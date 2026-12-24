// cri unit .text 0x801CCB5C-0x801CCFB4
// CRI player: audio method dispatch (table at self+0x1C84) and per-stream slots (0x74 each).

#include "cri_adxwork.h"

struct Chunk {
    char* data;
    int len;
};

struct Sj;
struct SjVtbl {
    void* unk0[6];
    void (*getChunk)(Sj*, int, int, Chunk*); // 0x18
    void (*ungetChunk)(Sj*, int, Chunk*);    // 0x1C
    void* unk20;
    int (*getNumData)(Sj*, int);             // 0x24
};
struct Sj {
    SjVtbl* vt;
};

struct AudioVtbl {
    void* unk0;
    int (*m04)(void*, int, int); // 0x04
    int (*m08)(void*, int);      // 0x08
    int (*m0C)(void*, int);      // 0x0C
    int (*m10)(void*);           // 0x10
};

#define AUDIOVT(self) (*(AudioVtbl**)((char*)(self) + 0x1C84))
#define SLOT(self, idx) ((char*)(self) + (idx) * 0x74)


extern "C" {
int fn_801CFB04(void* self);
int fn_801CFBFC(void* self, unsigned code);
void fn_801CFAE4(int* lk);
void fn_801CFAC4(int* lk);
int fn_801D862C(void* self, int k);
int fn_801DA100(void* self, int a, int b, int c, int d);
}

extern "C" int fn_801CCB5C(void* self) {
    if (fn_801CFB04(self) != 0) {
        fn_801CFBFC(0, 0xFF0001A4);
        return 0;
    }
    if (fn_801D862C(self, 6) == 0) return 0;
    return AUDIOVT(self)->m10(self);
}

extern "C" int fn_801CCBD8(void* self, int a) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xFF0001A3);
    int r = fn_801D862C(self, 6);
    if (r != 0) r = AUDIOVT(self)->m0C(self, a);
    return r;
}

extern "C" int fn_801CCC58(void* self, int a) {
    if (fn_801CFB04(self) != 0) {
        fn_801CFBFC(0, 0xFF0001A2);
        return 0;
    }
    if (fn_801D862C(self, 6) == 0) return 0;
    return AUDIOVT(self)->m08(self, a);
}

extern "C" int fn_801CCCE4(void* self, int a, int b) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xFF0001A1);
    int r = fn_801D862C(self, 6);
    if (r != 0) r = AUDIOVT(self)->m04(self, a, b);
    return r;
}

// Data left in a stream's joint, counted across the wrap of its ring buffer.
extern "C" int fn_801CCD74(void* self, int idx) {
    char* s = SLOT(self, idx);
    int first = 0;
    int second = 0;
    int used = FI(s, 0x1144);
    Sj* sj = (Sj*)FP(s, 0x1154);
    if (used != 0 && sj != 0) {
        int lk;
        Chunk a, b;
        fn_801CFAE4(&lk);
        first = sj->vt->getNumData(sj, 1);
        sj->vt->getChunk(sj, 1, 0x7FFFFFFF, &a);
        if (a.len < first) {
            sj->vt->getChunk(sj, 1, 0x7FFFFFFF, &b);
            sj->vt->ungetChunk(sj, 1, &b);
        } else {
            b.data = 0;
            b.len = 0;
        }
        sj->vt->ungetChunk(sj, 1, &a);
        first = a.len;
        second = b.len;
        fn_801CFAC4(&lk);
    }
    return first + second;
}

extern "C" int fn_801CCEA4(void* self, int idx) {
    return FI(SLOT(self, idx), 0x114C);
}

extern "C" void fn_801CCEB4(void* self, int idx, int v) {
    FI(SLOT(self, idx), 0x114C) = v;
}

extern "C" int fn_801CCEC4(void* self, int idx) {
    return FI(SLOT(self, idx), 0x1148);
}

extern "C" void fn_801CCED4(void* self, int idx, int v) {
    FI(SLOT(self, idx), 0x1148) = v;
}

extern "C" int fn_801CCEE4(void* self, int idx, int arg) {
    int r = 0;
    char* s = SLOT(self, idx);
    if (FI(s, 0x1144) == 0) r = fn_801DA100(self, FI(s, 0x118C), 0xC, arg, 0);
    FI(self, 0x44) = 1;
    return r;
}

extern "C" int fn_801CCF48(void* self, int idx, int arg) {
    char* s = SLOT(self, idx);
    if (FI(s, 0x1144) == 0) return fn_801DA100(self, FI(s, 0x118C), 0xB, arg, 0);
    return 0;
}

extern "C" void fn_801CCF94(void* self, int idx, int delta) {
    char* s = SLOT(self, idx);
    int v = FI(s, 0x1174);
    if (v < 0) return;
    FI(s, 0x1174) = v + delta;
}
