// ig unit .text 0x80130E40-0x80131760: a flag store, a cached 64-bit division (fn_80130E4C),
// a flag-and-count test (fn_80130F78), a keyed list push (fn_801310C4), a tiny field
// store (fn_80131200), the matrix to key record update (fn_8013120C) and the key insertion
// into the transform lists (fn_80131488).
#include "ig/ig_twins.h"
#include "fake_tgmath.h"

extern "C" {
extern char lbl_80242150[];
extern igMetaObject* lbl_80242298;
extern const igF32 lbl_801E7EC0;  // float threshold of fn_80130F78
extern const double lbl_801E7EC8; // scale of fn_801310C4
extern const double lbl_801E7ED0; // threshold of fn_801310C4
extern const igF32 lbl_801E7ED8;  // threshold of fn_8013120C
extern const igF32 lbl_801E7EF0;  // 1.0f
extern const igF32 lbl_801E7EF4;  // degrees to radians
void fn_800A66FC(void* m);
void fn_800A67F4(void* out, const void* a, const void* b);
void fn_800A6E3C(void* dst, const void* src);
igF32 fn_800A8708(const void* m);
void fn_800A70F4(void* m, const void* s);
void fn_800AAAA8(void* q, const void* m);
void fn_800AAF98(const void* q, void* m);
void fn_800AB150(const void* q, igF32* a, igF32* b, igF32* c);
void fn_800AD880(igF32* out, const igF32* normal, const void* m, igF32 d);
void fn_800282F4(void* list, igS32 n, igS32 elem);
void fn_8002836C(void* list, igS32 pos, igS32 n, const void* key, igS32 size);
igU64 __div2u(igU64 n, igU64 d);
igU64 __cvt_dbl_usll(double v);
}

// fn_8002836C with n = 1: inserts a copy of `size` bytes (a word multiple) at pos.
static void insertCopy(void* list, igS32 pos, const igU32* src, igS32 size) {
    igU32 buf[4];
    for (igS32 i = 0; i < size / 4; i++)
        buf[i] = src[i];
    fn_8002836C(list, pos, 1, buf, size);
}

// Pair of tangents per key (in at 24*i, out at 24*i+12): both copies are taken before the
// inserts, the out tangent ends at the odd slot of the pair.
static void insertTangents(igU8* list, igS32 idx) {
    igU8* d = *(igU8**)(list + 0x10);
    igU32 out[3];
    igU32 in[3];
    for (igS32 i = 0; i < 3; i++) {
        out[i] = ((igU32*)(d + (idx * 2 + 1) * 12))[i];
        in[i] = ((igU32*)(d + idx * 24))[i];
    }
    fn_8002836C(list, idx * 2, 1, out, 12);
    fn_8002836C(list, idx * 2, 1, in, 12);
}

// Stores 1 at +0x28.
extern "C" void fn_80130E40(igU8* self) {
    *(igS32*)(self + 0x28) = 1;
}

// Cached division: x = (xHi:xLo) divided by d = (dHi:dLo). The last result (quotient low
// word and remainder) is kept in lbl_80242150 with its key, and written to *out as 64 bits.
extern "C" igU32 fn_80130E4C(igU32 xHi, igU32 xLo, igU32 dHi, igU32 dLo, igU64* out) {
    igU8* st = (igU8*)lbl_80242150;
    if (st[0xF8] == 0) {
        *(igU64*)(st + 0xF0) = 0;
        st[0xF8] = 1;
    }
    if (st[0x108] == 0) {
        *(igU64*)(st + 0x100) = 0;
        st[0x108] = 1;
    }
    igU64 x = ((igU64)xHi << 32) | xLo;
    igU64 d = ((igU64)dHi << 32) | dLo;
    if (*(igU64*)(st + 0xF0) == x && *(igU64*)(st + 0x100) == d) {
        *out = *(igU64*)(st + 0x110);
        return *(igU32*)(st + 0x10C);
    }
    *(igU64*)(st + 0xF0) = x;
    *(igU64*)(st + 0x100) = d;
    igU64 q = __div2u(x, d);
    igU64 rem = x - q * d;
    *(igU32*)(st + 0x10C) = (igU32)q;
    *(igU64*)(st + 0x110) = rem;
    *out = rem;
    return (igU32)q;
}

// Returns the value of the object's word at +0x48 bit 2 test: 0 or the item at index.
extern "C" void* fn_8013109C(igU8* self, igS32 index) {
    if (self[0x48] & 2)
        return *(igU8**)(*(igU8**)(self + 0x0C) + 0x10) + index * 0x10;
    return 0;
}

// Quaternion sign continuity: flips the quaternion i+1 when it points away from i.
extern "C" void fn_80130F78(igU8* self) {
    void** vt = *(void***)self;
    igU32 flags = ((igU32 (*)(void*))vt[0xE4 / 4])(self);
    if (!(flags & 2))
        return;
    vt = *(void***)self;
    igS32 count = ((igS32 (*)(void*))vt[0x90 / 4])(self);
    for (igS32 i = 0; i < count - 1; i++) {
        vt = *(void***)self;
        igF32* a = ((igF32* (*)(void*, igS32))vt[0xA8 / 4])(self, i);
        vt = *(void***)self;
        igF32* b = ((igF32* (*)(void*, igS32))vt[0xA8 / 4])(self, i + 1);
        igF32 dot = a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
        if (!(dot >= lbl_801E7EC0)) {
            b[0] = -b[0];
            b[1] = -b[1];
            b[2] = -b[2];
            b[3] = -b[3];
        }
    }
}

// Queues the doubles of the list at +0x14 (scaled by lbl_801E7EC8) as u64 in the list at +0x38,
// empties the list at +0x14, then notifies the object (vtable slot 0xEC) when +0x18 is large.
extern "C" void fn_801310C4(igU8* self, void* arg) {
    if (lbl_80242298 == arg) {
        if (*(igU8**)(self + 0x14)) {
            for (igS32 i = 0; i < *(igS32*)(*(igU8**)(self + 0x14) + 0x08); i++) {
                double* data = *(double**)(*(igU8**)(self + 0x14) + 0x10);
                igU64 v = __cvt_dbl_usll(lbl_801E7EC8 * data[i]);
                igU8* q = *(igU8**)(self + 0x38);
                igS32 count = *(igS32*)(q + 0x08);
                if (count >= *(igS32*)(q + 0x0C))
                    fn_800282F4(q, count + 1, 8);
                else
                    *(igS32*)(q + 0x08) = count + 1;
                *(igU64*)(*(igU8**)(q + 0x10) + count * 8) = v;
            }
            *(igS32*)(*(igU8**)(self + 0x14) + 0x08) = 0;
        }
        if (*(double*)(self + 0x18) >= lbl_801E7ED0) {
            igU64 v = __cvt_dbl_usll(lbl_801E7EC8 * *(double*)(self + 0x18));
            void** vt = *(void***)self;
            ((void (*)(void*, igU32, igU32))vt[0xEC / 4])(self, (igU32)(v >> 32), (igU32)v);
        }
    }
    self[0x49] = 1;
    self[0x4A] = 3;
    self[0x4B] = 1;
}

// Stores the value into the 64-bit field at +0x50.
extern "C" void fn_80131200(igU8* self, igU64 value) {
    *(igU64*)(self + 0x50) = value;
}

// Matrix to the record: translation into the list at +0x08 (flag 1), the tangents at
// +0x3C (flag 1), the row lengths at +0x10 (flag 8, scale tangents at +0x44), then the
// quaternion at +0x0C (flags 2 or 4, with euler angles for 4, tangents at +0x40).
extern "C" void fn_8013120C(igU8* self, igS32 index, igF32* m) {
    igU8 flags = self[0x48];
    if (flags & 1) {
        igF32* dst = (igF32*)(*(igU8**)(*(igU8**)(self + 0x08) + 0x10) + index * 12);
        dst[0] = m[12];
        dst[1] = m[13];
        dst[2] = m[14];
    }
    igF32 tmp[16];
    fn_800A66FC(tmp);
    if (flags & 8) {
        igF32* len = (igF32*)(*(igU8**)(*(igU8**)(self + 0x10) + 0x10) + index * 12);
        for (igS32 i = 0; i < 3; i++) {
            igF32* row = m + 4 * i;
            igF32 sq = row[0] * row[0] + row[1] * row[1] + row[2] * row[2];
            if (sq > lbl_801E7ED8)
                sq = sqrtf(sq);
            len[i] = sq;
        }
        fn_800A6E3C(tmp, m);
        if (fn_800A8708(m) < lbl_801E7ED8) {
            len[0] = -len[0];
            len[1] = -len[1];
            len[2] = -len[2];
        }
        igF32 inv[3];
        inv[0] = lbl_801E7EF0 / len[0];
        inv[1] = lbl_801E7EF0 / len[1];
        inv[2] = lbl_801E7EF0 / len[2];
        fn_800A70F4(tmp, inv);
    } else {
        fn_800A6E3C(tmp, m);
    }
    if (flags & 2) {
        igU8* w = *(igU8**)(self + 0x0C);
        fn_800AAAA8(*(igU8**)(w + 0x10) + index * 16, tmp);
    } else if (flags & 4) {
        igU8* w = *(igU8**)(self + 0x0C);
        igU8* q = *(igU8**)(w + 0x10) + index * 16;
        fn_800AAAA8(q, tmp);
        igF32 a, b, c;
        fn_800AB150(q, &a, &b, &c);
        igF32 k = lbl_801E7EF4;
        igF32* out = (igF32*)q;
        out[0] = k * a;
        out[1] = k * b;
        out[2] = k * c;
        out[3] = lbl_801E7ED8;
    }
}

// Inserts the key at index into the times list (+0x38) and, by flags, into the translation,
// scale, quaternion and tangent lists of the record.
extern "C" void fn_80131488(igU8* self, igS32 index) {
    igU8* times = *(igU8**)(self + 0x38);
    igU32* e = (igU32*)(*(igU8**)(times + 0x10) + index * 8);
    insertCopy(times, index, e, 8);

    if (self[0x48] & 1) {
        igU8* a = *(igU8**)(self + 0x08);
        insertCopy(a, index, (igU32*)(*(igU8**)(a + 0x10) + index * 12), 12);
        if (*(igU8**)(self + 0x3C))
            insertTangents(*(igU8**)(self + 0x3C), index);
    }
    if (self[0x48] & 8) {
        igU8* z = *(igU8**)(self + 0x10);
        insertCopy(z, index, (igU32*)(*(igU8**)(z + 0x10) + index * 12), 12);
        if (*(igU8**)(self + 0x44))
            insertTangents(*(igU8**)(self + 0x44), index);
    }
    if (self[0x48] & 6) {
        igU8* w = *(igU8**)(self + 0x0C);
        insertCopy(w, index, (igU32*)(*(igU8**)(w + 0x10) + index * 16), 16);
        if (*(igU8**)(self + 0x40))
            insertTangents(*(igU8**)(self + 0x40), index);
    }
}
