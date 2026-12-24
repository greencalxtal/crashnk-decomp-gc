// ig unit .text 0x80130964-0x80130D4C: four engine helpers of one class (the matrix
// block of a transform record). fn_80130964 stores the translation of a matrix (m[12..14])
// and the three row lengths (scale) of the record, then the rotation quaternion (fn_800AAAA8);
// fn_80130B14 is its inverse (quaternion to matrix, pivot correction, scale);
// fn_80130C3C compares the pivot with the constant triple lbl_80239B10;
// fn_80130C80 rebuilds the pivot from the matrix of each of the virtual count items.
#include "ig/ig_twins.h"
#include "fake_tgmath.h"

extern "C" {
extern const igF32 lbl_801E7EA0; // 0.0f
extern const igF32 lbl_801E7EB8; // 1.0f
extern char lbl_80239B10[];
void fn_800A66FC(void* m);
void fn_800A67F4(void* out, const void* a, const void* b);
void fn_800A6E3C(void* dst, const void* src);
igF32 fn_800A8708(const void* m);
void fn_800A70F4(void* m, const void* s);
void fn_800AAAA8(void* q, const void* m);
void fn_800AAF98(const void* q, void* m);
void fn_800AD880(igF32* out, const igF32* normal, const void* m, igF32 d);
}

extern "C" void fn_80130964(igU8* self, igS32 index, igF32* m) {
    igU8* a = *(igU8**)(self + 0x08);
    igF32* dst = (igF32*)(*(igU8**)(a + 0x10) + index * 12);
    dst[0] = m[12];
    dst[1] = m[13];
    dst[2] = m[14];

    igU8* z = *(igU8**)(self + 0x10);
    igF32* len = (igF32*)(*(igU8**)(z + 0x10) + index * 12);
    for (igS32 i = 0; i < 3; i++) {
        igF32* row = m + 4 * i;
        igF32 sq = row[0] * row[0] + row[1] * row[1] + row[2] * row[2];
        if (sq > lbl_801E7EA0)
            sq = sqrtf(sq);
        len[i] = sq;
    }

    igF32 tmp[16];
    fn_800A6E3C(tmp, m);
    if (fn_800A8708(m) < lbl_801E7EA0) {
        len[0] = -len[0];
        len[1] = -len[1];
        len[2] = -len[2];
    }
    igF32 inv[3];
    inv[0] = lbl_801E7EB8 / len[0];
    inv[1] = lbl_801E7EB8 / len[1];
    inv[2] = lbl_801E7EB8 / len[2];
    fn_800A70F4(tmp, inv);

    igU8* w = *(igU8**)(self + 0x0C);
    fn_800AAAA8(*(igU8**)(w + 0x10) + index * 16, tmp);
}

extern "C" void fn_80130B14(igU8* self, igS32 index, igF32* m) {
    igU8* w = *(igU8**)(self + 0x0C);
    fn_800AAF98(*(igU8**)(w + 0x10) + index * 16, m);

    igU8* a = *(igU8**)(self + 0x08);
    igF32* pos = (igF32*)(*(igU8**)(a + 0x10) + index * 12);
    igF32* piv = (igF32*)(self + 0x2C);
    igF32 p0 = pos[0];
    igF32 p1 = pos[1];
    igF32 p2 = pos[2];
    if (piv[0] != lbl_801E7EA0 || piv[1] != lbl_801E7EA0 || piv[2] != lbl_801E7EA0) {
        igF32 t[3];
        fn_800AD880(t, piv, m, lbl_801E7EA0);
        p0 = p0 - t[0] + piv[0];
        p1 = p1 - t[1] + piv[1];
        p2 = p2 - t[2] + piv[2];
    }
    m[12] = p0;
    m[13] = p1;
    m[14] = p2;

    igU8* z = *(igU8**)(self + 0x10);
    fn_800A70F4(m, *(igU8**)(z + 0x10) + index * 12);
}

extern "C" igS32 fn_80130C3C(igU8* self) {
    igF32* ref = (igF32*)lbl_80239B10;
    igF32* piv = (igF32*)(self + 0x2C);
    if (piv[0] == ref[0] && piv[1] == ref[1] && piv[2] == ref[2])
        return 1;
    return 0;
}

extern "C" void fn_80130C80(igU8* self, igF32* m) {
    void** vt = *(void***)self;
    igS32 count = ((igS32 (*)(void*))vt[0x90 / 4])(self);
    igF32* ref = (igF32*)lbl_80239B10;
    for (igS32 i = 0; i < count; i++) {
        igF32 tmp[16];
        fn_800A66FC(tmp);
        vt = *(void***)self;
        ((void (*)(void*, igS32, void*))vt[0x80 / 4])(self, i, tmp);
        fn_800A67F4(tmp, tmp, m);
        vt = *(void***)self;
        ((void (*)(void*, igS32, void*))vt[0x7C / 4])(self, i, tmp);
        *(igF32*)(self + 0x2C) = ref[0];
        *(igF32*)(self + 0x30) = ref[1];
        *(igF32*)(self + 0x34) = ref[2];
    }
}
