// ig unit .text 0x800FBB54-0x800FC3F8
// fn_800FBB54: copies the two colour/range vectors of the record at +0x88 into the
// object (+0x38..+0x44); the record kind (+0xC == 1) picks which fields are used.
// fn_800FBBBC: for every entry of the list at +0x2C and its sub-list, asks the
// element for four parameter views (each: three values, a count, a base and a
// stride), computes per-vertex direction terms against the matrices built by
// fn_800A67F4 / fn_800A82D4, and writes two output arrays before handing the views
// back through vtable slots 0x64.

#include "ig/ig_twins.h"
#include "fake_tgmath.h"

extern "C" {
extern igS32 lbl_80239490;
extern float lbl_801E7A28;   /* 1.0f */
extern float lbl_801E7A2C;   /* 0.0f */
void fn_800D84A4(void* p);
igU8 fn_8005A5AC(void* obj, igS32 flag);
igU8 fn_800F7650(igS32 a, igS32 b);
void fn_800A66FC(void* m);
void fn_800A67F4(void* a, void* b, void* c);
void fn_800A82D4(void* a, void* b, void* c);
void fn_800A6750(void* a);
void fn_800AD8E4(void* dst, void* src, void* m);
void fn_800AD880(void* a, void* b, void* c);
}

extern "C" void fn_800FBB54(void* self) {
    igU8* s = (igU8*)self;
    igU8* t = *(igU8**)(s + 0x88);
    if (t == 0)
        return;
    if (*(igS32*)(t + 0xC) == 1) {
        *(float*)(s + 0x38) = *(float*)(t + 0x74);
        *(float*)(s + 0x3C) = *(float*)(t + 0x78);
        *(float*)(s + 0x40) = *(float*)(t + 0x7C);
        *(float*)(s + 0x44) = lbl_801E7A28;
        return;
    }
    *(float*)(s + 0x38) = *(float*)(t + 0x80);
    *(float*)(s + 0x3C) = *(float*)(t + 0x84);
    *(float*)(s + 0x40) = *(float*)(t + 0x88);
    *(float*)(s + 0x44) = lbl_801E7A2C;
}

// Four parameter views handed to the element's vtable (slots 0x60 and 0x64).
struct Param {
    igS32 v[3];
    igS32 count;
    igU8* base;
    igS32 stride;
    igS32 pad; // fn_800D84A4 clears 7 words
};

static void callView(igU8* obj, igS32 slot, Param* p, igS32 flag) {
    void** vt = *(void***)obj;
    ((void (*)(void*, void*, igS32))vt[slot / 4])(obj, p, flag);
}

// 1/sqrt(len2) as the compiler expands sqrt (left unchanged when len2 <= 0).
static float invLength(float len2) {
    if (len2 > 0.0f)
        len2 = sqrtf(len2);
    return 1.0f / len2;
}

static void normalize3(float* v) {
    float inv = invLength((v[2] * v[2]) + ((v[0] * v[0]) + (v[1] * v[1])));
    v[0] *= inv;
    v[1] *= inv;
    v[2] *= inv;
}

static float dot3(const float* a, const float* b) {
    return ((a[1] * b[1]) + (a[0] * b[0])) + (a[2] * b[2]);
}

static void copy3(float* dst, const float* src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static igU8* listItem(igU8* list, igS32 i) {
    return (igU8*)((void**)*(void**)(list + 0x10))[i];
}

extern "C" void fn_800FBBBC(void* self, void* arg1) {
    igU8* a0 = (igU8*)self;
    igU8* a1 = (igU8*)arg1;

    Param pOut0, pOut1, pA, pB;
    fn_800D84A4(&pOut0);
    fn_800D84A4(&pOut1);
    fn_800D84A4(&pA);
    fn_800D84A4(&pB);
    pOut0.v[0] = *(igS32*)(a0 + 0x34);
    pOut0.v[1] = 3;
    pOut0.v[2] = 0;
    pOut1.v[0] = *(igS32*)(a0 + 0x30);
    pOut1.v[1] = 3;
    pOut1.v[2] = 0;
    pA.v[0] = 0;
    pA.v[1] = 0;
    pA.v[2] = 0;
    pB.v[0] = 0;
    pB.v[1] = 1;
    pB.v[2] = 0;

    float posX = *(float*)(a1 + 0xD4);
    float posY = *(float*)(a1 + 0xD8);
    float posZ = *(float*)(a1 + 0xDC);

    igU8* list2 = *(igU8**)(a0 + 0x2C);
    igS32 n2 = *(igS32*)(list2 + 8);
    for (igS32 i = 0; i < n2; i++) {
        igU8* r21 = listItem(list2, i);
        igU8* sub = *(igU8**)(r21 + 0x20);
        igS32 nSub = *(igS32*)(sub + 8);

        igU8 mD[0x40], m11[0x40];
        igS32 status;
        fn_800A66FC(m11);
        fn_800A66FC(mD);
        fn_800A67F4(m11, listItem(*(igU8**)(a0 + 0x28), i) + 0xC, a1 + 0xA4);
        fn_800A82D4(&status, mD, m11);
        fn_800A6750(mD);

        for (igS32 k = 0; k < nSub; k++) {
            igU8* r15 = listItem(sub, k);
            if (fn_8005A5AC(r15, lbl_80239490) == 0)
                continue;

            igU8* r19 = *(igU8**)(r15 + 0xC);
            igS32 count = *(igS32*)(r19 + 0xC);
            pOut0.count = count;
            pOut1.count = count;
            pA.count = count;
            pB.count = count;
            callView(r19, 0x60, &pOut0, 1);
            callView(r19, 0x60, &pOut1, 1);
            callView(r19, 0x60, &pA, 0);
            callView(r19, 0x60, &pB, 0);

            if (fn_800F7650(*(igS32*)(a1 + 0x34), *(igS32*)(a0 + 0x88)) != 0)
                fn_800FBB54(a0);

            if (*(float*)(a0 + 0x44) != lbl_801E7A2C) {
                // Points of the element against the two views; the normal is the
                // record direction at +0x38..+0x40.
                float aoX = *(float*)(a0 + 0x38);
                float aoY = *(float*)(a0 + 0x3C);
                float aoZ = *(float*)(a0 + 0x40);
                for (igS32 j = 0; j < count; j++) {
                    float* A = (float*)(pA.base + j * pA.stride);
                    float* B = (float*)(pB.base + j * pB.stride);
                    float* out0 = (float*)(pOut0.base + j * pOut0.stride);
                    float* out1 = (float*)(pOut1.base + j * pOut1.stride);
                    float a[3], b[3], p[3], n[3];
                    copy3(a, A);
                    copy3(b, B);
                    fn_800AD8E4(p, a, m11);
                    fn_800AD880(n, b, mD);
                    normalize3(n);

                    float diff1[3] = {aoX - p[0], aoY - p[1], aoZ - p[2]};
                    normalize3(diff1);
                    float diff2[3] = {posX - p[0], posY - p[1], posZ - p[2]};
                    normalize3(diff2);

                    out0[0] = dot3(diff1, n);
                    out0[1] = 0.0f;
                    out1[0] = dot3(diff2, n);
                    out1[1] = 0.0f;
                }
            } else {
                float nrm[3] = {-*(float*)(a0 + 0x38), -*(float*)(a0 + 0x3C), -*(float*)(a0 + 0x40)};
                normalize3(nrm);
                for (igS32 j = 0; j < count; j++) {
                    float* A = (float*)(pA.base + j * pA.stride);
                    float* B = (float*)(pB.base + j * pB.stride);
                    float* out0 = (float*)(pOut0.base + j * pOut0.stride);
                    float* out1 = (float*)(pOut1.base + j * pOut1.stride);
                    float p[3], d[3];
                    fn_800AD8E4(p, A, m11);
                    fn_800AD880(d, B, mD);
                    normalize3(d);
                    float diff3[3] = {posX - p[0], posY - p[1], posZ - p[2]};
                    normalize3(diff3);

                    out0[0] = dot3(nrm, d);
                    out0[1] = 0.0f;
                    out1[0] = dot3(diff3, d);
                    out1[1] = 0.0f;
                }
            }

            callView(r19, 0x64, &pOut0, 0);
            callView(r19, 0x64, &pOut1, 0);
            callView(r19, 0x64, &pA, 1);
            callView(r19, 0x64, &pB, 1);
        }
    }
}
