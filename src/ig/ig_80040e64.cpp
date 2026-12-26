// Engine unit DOL .text 0x80040E64..0x80041C04 (4 functions): the stream
// open/close helpers and the chunk builder. The object keeps its stream at
// +0x5C, its header record at +0xF0, the sub-tables at +0xAC/+0x38/+0xB8 and
// the flag bytes at +0x94/+0xBC..+0xBE. Fields are accessed by offset (FLD)
// because the class is not named yet. Equivalent, not byte-matched.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VF(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
void fn_8003F3B0(igResult* out, void* obj, void* ptr, igS32 n);
void fn_8003F628(void* obj);
void fn_80039354(void* p, igS32 n);
void fn_80045CE0();
void fn_80043F1C(igResult* out, void* obj, igS32 a);
void fn_800281F0(void* self, igS32 used, igS32 size);
void fn_800282F4(void* array, igS32 count, igS32 elementSize);
void* fn_80025A9C(void* pool);
void* fn_80027EF0(void* pool);
void* fn_80027B7C(void* pool);
void* fn_80056AE8(void* cursor);
igS32 fn_80056B18(void* meta);
igS32 fn_80056FB8(void* meta);
void* fn_800575B0(void* arg);
void fn_800564E0(void* meta, void* name);
void fn_80056390(void* meta, void* parent);
void fn_800565AC(void* meta, void* field);
void fn_8005B9F8(void* list, void* value);
void fn_80054B30(void* self, const char* name, void* zero, igS32 minusOne, void* owner);
void* fn_80021598(void* pool);
void* fn_800561D8(void* meta, void* pool);
void fn_80066B8C();
void fn_8001E83C(void* context, void* object);
void fn_8001E968(void* context, void* meta);
extern const char lbl_801F6D54[];
extern const char lbl_801F6D60[];
extern igU8 lbl_802330B0;
extern void* lbl_802334E4;
extern void* lbl_80233394;
extern void* lbl_802339EC;
}

/* Reference count at +4, freed through fn_800590E4 when its low 23 bits reach 0. */
static void addref(void* p) {
    if (p)
        FLD(igU32, p, 4) += 1;
}

static void release(void* p) {
    if (p) {
        FLD(igU32, p, 4) -= 1;
        if (!(FLD(igU32, p, 4) & 0x7FFFFF))
            fn_800590E4((igObject*)p);
    }
}

/* Raises the count at +0x5C of the table r22 to len + 1 (never lowers it). */
static void growCount(void* r22, igS32 len) {
    igU16 cur = FLD(igU16, r22, 0x5C);
    if (len + 1 > (igS32)cur)
        cur = (igU16)(len + 1);
    FLD(igU16, r22, 0x5C) = cur;
}

/* Appends one short to the list at +0x10 of the table (grows it when full). */
static void pushShort(void* list, igS32 value) {
    igS32 n = FLD(igS32, list, 0x8);
    if (n >= FLD(igS32, list, 0xC))
        fn_800282F4(list, n + 1, 2);
    else
        FLD(igS32, list, 0x8) = n + 1;
    FLD(igS16, FLD(void*, list, 0x10), n * 2) = (igS16)value;
}

/* retail fn_80040E64: opens the stream at +0x5C from the argument (ptr); with
 * no stream the result is failure, and a non-null argument that the table
 * lookup rejects also sets the flag at +0xB0. */
extern "C" void fn_80040E64(igResult* out, void* obj, void* ptr) {
    void* f5C = FLD(void*, obj, 0x5C);
    if (f5C == 0 && ptr == 0) {
        *out = lbl_802339DC;
        return;
    }
    if (f5C == 0) {
        igResult tmp;
        fn_8003F3B0(&tmp, obj, ptr, 4);
        if (tmp.value == lbl_802339DC.value) {
            release(FLD(void*, obj, 0x5C));
            FLD(void*, obj, 0x5C) = 0;
            *out = lbl_802339DC;
            return;
        }
        FLD(igS32, obj, 0xB0) = 1;
    }
    if (FLD(void*, obj, 0x5C) == 0) {
        *out = lbl_802339DC;
        return;
    }
    fn_8003F628(obj);
    fn_80039354(FLD(void*, obj, 0x5C), 4);
    *out = lbl_802339D8;
}

/* retail fn_80040F7C: copies the header record at +0xF0 into the object and
 * re-binds the sub-tables. */
extern "C" void fn_80040F7C(igResult* out, void* obj) {
    igResult tmp;
    fn_80043F1C(&tmp, obj, 0xC0);
    if (tmp.value == lbl_802339DC.value) {
        *out = lbl_802339DC;
        return;
    }
    void* hdr = FLD(void*, obj, 0xF0);
    ((void (*)(void*, void*, igS32, igS32))VF(FLD(void*, obj, 0x5C), 0x60))(
        FLD(void*, obj, 0x5C), hdr, 4, 0xC);
    if (lbl_80233394 == 0)
        fn_80045CE0();
    void* r28 = lbl_80233394;
    addref(r28);
    release(FLD(void*, obj, 0xB8));
    FLD(void*, obj, 0xB8) = r28;
    if (FLD(igS32, hdr, 0x28) != FLD(igS32, obj, 0x54)) {
        ((void (*)(void*, void*, igS32))VF(FLD(void*, obj, 0xB8), 0xC4))(
            FLD(void*, obj, 0xB8), hdr, 0xC);
        if (FLD(igS32, hdr, 0x28) == FLD(igS32, obj, 0x54))
            FLD(igU8, obj, 0x94) = 1;
    } else {
        FLD(igU8, obj, 0x94) = 0;
    }
    if (FLD(igS32, hdr, 0x28) != FLD(igS32, obj, 0x54)) {
        *out = lbl_802339DC;
        return;
    }
    igU32 w = FLD(igU32, hdr, 0x2C);
    FLD(igS32, obj, 0x58) = (igS32)(w & 0xFFFF);
    if (FLD(igS32, obj, 0x58) > 5) {
        *out = lbl_802339DC;
        return;
    }
    FLD(igU8, obj, 0xBC) = (igU8)(w >> 31);
    FLD(igU8, obj, 0xBD) = (igU8)((w & 0x40000000) != 0);
    FLD(igU8, obj, 0xBE) = (igU8)(w == 1);
    FLD(igS32, obj, 0xC0) = (FLD(igU8, obj, 0xBE) != 0) ? 1 : 0;
    FLD(igU32, obj, 0x68) = FLD(igU32, hdr, 0x0);
    FLD(igU32, obj, 0x64) = FLD(igU32, hdr, 0x4);
    FLD(igU32, obj, 0x70) = FLD(igU32, hdr, 0x8);
    FLD(igU32, obj, 0x6C) = FLD(igU32, hdr, 0xC);
    FLD(igU32, obj, 0x80) = FLD(igU32, hdr, 0x10);
    FLD(igU32, obj, 0x7C) = FLD(igU32, hdr, 0x14);
    FLD(igU32, obj, 0x88) = FLD(igU32, hdr, 0x18);
    FLD(igU32, obj, 0x84) = FLD(igU32, hdr, 0x1C);
    FLD(igU32, obj, 0x78) = FLD(igU32, hdr, 0x20);
    FLD(igU32, obj, 0x74) = FLD(igU32, hdr, 0x24);
    *out = lbl_802339D8;
}

/* retail fn_800411A8: reads the +0x70 bytes of the meta block through the
 * stream's vtable (slot 0x60: buffer, size, count). */
extern "C" void fn_800411A8(igResult* out, void* obj) {
    igResult tmp;
    fn_80043F1C(&tmp, obj, FLD(igS32, obj, 0x70));
    if (tmp.value == lbl_802339DC.value) {
        *out = lbl_802339DC;
        return;
    }
    igS32 ok = 1;
    FLD(void*, obj, 0x98) = FLD(void*, obj, 0xF0);
    if (FLD(igS32, obj, 0x70) != 0) {
        void* s = FLD(void*, obj, 0x5C);
        ok = ((igS32(*)(void*, void*, igS32, igS32))VF(s, 0x60))(s, FLD(void*, obj, 0x98), FLD(igS32, obj, 0x70), 1) == 1;
    }
    *out = ok ? lbl_802339D8 : lbl_802339DC;
}

/* retail fn_80041264: rebuilds the per-chunk tables from the record list at
 * +0x98. Each record is 4*count bytes wide; a record whose key matches the
 * table entry reuses it, the others get new entries from the stream at +0x5C.
 * Writes the result to *out and releases the local table on every exit. */
extern "C" void fn_80041264(igResult* out, void* a1) {
    void* sp18 = 0;
    void* sp14 = 0;
    void* sp10 = 0;
    igU8* sp20 = 0;
    igS32 sp1C = 0;
    igS32 r27, r26, r25;
    igU8* r24;
    igU8* r23;
    igU8* base;
    igU8* r21;
    igS32 r28, r30, sp24, r20;
    igS32 cnt19, lim, v, n, cap, len;
    void* r19;
    void* r22;
    void* r14;
    void* r17o;
    void* obj;
    void* meta;

    /* Table from the pool at +0x100 goes to +0xAC, with the usual refcount dance. */
    void* r14a = fn_80025A9C(FLD(void*, a1, 0x100));
    void* spC = r14a;
    addref(r14a);
    release(FLD(void*, a1, 0xAC));
    FLD(void*, a1, 0xAC) = r14a;
    release(spC);
    if (FLD(igS32, a1, 0x6C) >= FLD(igS32, FLD(void*, a1, 0xAC), 0x8))
        fn_800281F0(FLD(void*, a1, 0xAC), FLD(igS32, a1, 0x6C), 4);

    if (FLD(igS32, a1, 0x58) < 4) {
        r27 = 3;
        r26 = 0;
        r25 = 0;
    } else {
        r27 = 6;
        r26 = 3;
        r25 = 1;
        void* s8 = fn_80027EF0(FLD(void*, a1, 0x100));
        addref(s8);
        release(FLD(void*, a1, 0x38));
        FLD(void*, a1, 0x38) = s8;
        release(s8);
        if (FLD(igS32, a1, 0x6C) >= FLD(igS32, FLD(void*, a1, 0x38), 0x8))
            fn_800281F0(FLD(void*, a1, 0x38), FLD(igS32, a1, 0x6C), 4);
        release(sp18);
        sp18 = fn_80027B7C(FLD(void*, a1, 0x100));
        if (FLD(igS32, a1, 0x6C) >= FLD(igS32, sp18, 0x8))
            fn_800281F0(sp18, FLD(igS32, a1, 0x6C), 2);
    }
    if (FLD(igU8, a1, 0x94) != 0) {
        void* b8 = FLD(void*, a1, 0xB8);
        ((void (*)(void*, void*, igS32))VF(b8, 0xC4))(b8, FLD(void*, a1, 0x98),
                                                    r27 * FLD(igS32, a1, 0x6C));
    }

    base = (igU8*)FLD(void*, a1, 0x98);
    r30 = r26 * 2;
    sp24 = r27 * 4;
    r24 = base;
    r28 = 0;
    r23 = base + r27 * FLD(igS32, a1, 0x6C) * 4;

    for (; r28 < FLD(igS32, a1, 0x6C); ++r28, r24 += sp24) {
        r19 = fn_80056AE8(r23);
        if (r19 != 0) {
            if (FLD(igS32, r24, 0x4) != FLD(igS32, r19, 0x10) ||
                FLD(igS32, r24, 0x8) != FLD(igS32, r19, 0x14)) {
                *out = lbl_802339DC;
                goto done;
            }
            fn_8005B9F8(FLD(void*, a1, 0xAC), r19);
            if (r25 != 0) {
                sp14 = fn_80027B7C(FLD(void*, a1, 0x100));
                if (FLD(igS32, r24, 0xC) >= FLD(igS32, sp14, 0x8))
                    fn_800281F0(sp14, FLD(igS32, r24, 0xC), 2);
                fn_8005B9F8(FLD(void*, a1, 0x38), sp14);
                r21 = r23 + FLD(igS32, r24, 0);
                if (FLD(igU8, a1, 0x94) != 0) {
                    if (lbl_802339EC == 0)
                        fn_80066B8C();
                    ((void (*)(void*, void*, igS32))VF(lbl_802339EC, 0xC4))(
                        lbl_802339EC, r21, r26 * FLD(igS32, r24, 0xC));
                }
                for (r20 = 0; r20 < FLD(igS32, r24, 0xC); ++r20) {
                    igU8* e = (igU8*)r24;
                    igS32 r0 = FLD(igS32, r24, 0x14);
                    igS32 r6 = r28;
                    v = FLD(igS16, r21, 2);
                    while (v < r0) {
                        r6 = FLD(igS32, e, 0x10);
                        e = base + r6 * r27 * 4;
                        r0 = FLD(igS32, e, 0x14);
                    }
                    pushShort(sp14, v + FLD(igS16, FLD(void*, sp18, 0x10), r6 * 2));
                    r21 += r30;
                }
                n = fn_80056B18(r19) - FLD(igS32, r24, 0x14);
                pushShort(sp18, (igS16)n);
                release(sp14);
            }
        } else if (r25 != 0 && lbl_802330B0 != 0) {
            igS32 r17 = FLD(igS32, r24, 0x10);
            void* r14e = ((void**)FLD(void*, FLD(void*, a1, 0xAC), 0x10))[r17];
            sp20 = base + r17 * r27 * 4;
            if (FLD(igU8, r14e, 0x1A) != 0) {
                *out = lbl_802339DC;
                goto done;
            }
            igS32 r18 = fn_80056FB8(r14e);
            sp1C = fn_80056B18(r14e) - r18;
            r22 = fn_800575B0(lbl_802334E4);
            fn_800564E0(r22, r23);
            fn_80056390(r22, r14e);
            fn_8005B9F8(FLD(void*, a1, 0xAC), r22);
            r21 = r23 + FLD(igS32, r24, 0);
            if (FLD(igU8, a1, 0x94) != 0) {
                if (lbl_802339EC == 0)
                    fn_80066B8C();
                ((void (*)(void*, void*, igS32))VF(lbl_802339EC, 0xC4))(
                    lbl_802339EC, r21, r26 * FLD(igS32, r24, 0xC));
            }
            cnt19 = r18;
            for (r20 = 0; r20 < FLD(igS32, r24, 0xC); ++r20) {
                if (FLD(igS16, r21, 2) >= FLD(igS32, sp20, 0x14)) {
                    /* Records past the entry's range: new "fakeField" nodes. */
                    lim = FLD(igS16, r21, 2) + FLD(igS16, FLD(void*, sp18, 0x10), r17 * 2) - sp1C;
                    while (cnt19 < lim) {
                        r17o = fn_80021598(FLD(void*, a1, 0x100));
                        FLD(igU8, r17o, 0x26) = 0;
                        fn_80054B30(r17o, lbl_801F6D54, 0, -1, r22);
                        FLD(igS16, r17o, 0x12) = (igS16)cnt19;
                        FLD(igS16, r17o, 0x14) = 1;
                        len = ((igS32(*)(void*))VF(r17o, 0x60))(r17o) - 1;
                        growCount(r22, len);
                        FLD(igS32, r17o, 0x8) = (len + FLD(igS32, r22, 0x48)) & ~len;
                        fn_800565AC(r22, r17o);
                        cnt19 += 1;
                        FLD(igS32, r22, 0x48) = FLD(igS32, r17o, 0x8) + FLD(igU16, r17o, 0x14);
                    }
                    obj = ((void**)FLD(void*, FLD(void*, a1, 0xA8), 0x10))[FLD(igS16, r21, 0)];
                    meta = ((void* (*)(void*))VF(obj, 0x4C))(obj);
                    r14 = fn_800561D8(meta, lbl_802334E4);
                    fn_80054B30(r14, lbl_801F6D60, 0, -1, r22);
                    FLD(igS16, r14, 0x12) = (igS16)lim;
                    FLD(igS16, r14, 0x14) = FLD(igS16, r21, 4);
                    len = ((igS32(*)(void*))VF(r14, 0x60))(r14) - 1;
                    growCount(r22, len);
                    FLD(igS32, r14, 0x8) = (len + FLD(igS32, r22, 0x48)) & ~len;
                    fn_800565AC(r22, r14);
                    r21 += r30;
                    cnt19 += 1;
                    FLD(igS32, r22, 0x48) = FLD(igS32, r14, 0x8) + FLD(igU16, r14, 0x14);
                } else {
                    r21 += r30;
                }
            }
            len = FLD(igU16, r22, 0x5C) - 1;
            FLD(igS32, r22, 0x48) = (FLD(igS32, r22, 0x48) + len) & ~len;
            FLD(igU32, r22, 0x24) |= 4;
            fn_8001E83C(lbl_802329D0, r22);
            fn_8001E968(lbl_802329D0, r22);
            igU8* r19f = r23 + FLD(igS32, r24, 0);
            sp10 = fn_80027B7C(FLD(void*, a1, 0x100));
            fn_8005B9F8(FLD(void*, a1, 0x38), sp10);
            for (r20 = 0; r20 < FLD(igS32, r24, 0xC); ++r20, r19f += r30) {
                igU8* e = (igU8*)r24;
                igS32 r0 = FLD(igS32, r24, 0x14);
                igS32 r6 = r28;
                v = FLD(igS16, r19f, 2);
                while (v < r0) {
                    r6 = FLD(igS32, e, 0x10);
                    e = base + r6 * r27 * 4;
                    r0 = FLD(igS32, e, 0x14);
                }
                pushShort(sp10, v + FLD(igS16, FLD(void*, sp18, 0x10), r6 * 2));
            }
            n = fn_80056B18(r22) - FLD(igS32, r24, 0x14);
            pushShort(sp18, (igS16)n);
            release(sp10);
        } else {
            *out = lbl_802339DC;
            goto done;
        }
        r23 += FLD(igS32, r24, 0);
        if (r25 != 0)
            r23 += r26 * (FLD(igS32, r24, 0xC) * 2);
    }
    FLD(void*, a1, 0x98) = 0;
    *out = lbl_802339D8;

done:
    release(sp18);
}
