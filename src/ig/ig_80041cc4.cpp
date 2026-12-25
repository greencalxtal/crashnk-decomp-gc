// Engine unit DOL .text 0x80041CC4..0x80042BB0 (10 functions): the chunked
// reader. The reader object keeps its data buffer at +0xF0, the cursor at
// +0x44, the chunk size at +0xEC and its handler objects at +0x5C/+0x100.
// Fields are accessed by offset (FLD) because the class is not named yet.
// Equivalent, not byte-matched: the retail order of releases is kept.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
/* Reference count at +4, freed through fn_800590E4 when its low 23 bits reach 0. */
#define RC_DEC_NC(p) do { FLD(igU32, p, 4) -= 1; if (!(FLD(igU32, p, 4) & 0x7FFFFF)) fn_800590E4((igObject*)(p)); } while (0)
#define ADDREF(p) do { void* _a = (void*)(p); if (_a) FLD(igU32, _a, 4) += 1; } while (0)
#define RELEASE(p) do { void* _r = (void*)(p); if (_r) RC_DEC_NC(_r); } while (0)

extern "C" {
void fn_800627B4(void* self, igS32 category, const char* name, void* value, igS32 a, igS32 b);
void fn_80045CE0();
void* fn_800562CC(void* meta, void* pool);
igU8 fn_8005A5AC(void* obj, void* meta);
void fn_80058BDC(void* self, void* a);
igS32 fn_80059848(igS32 self, igS32 a, void* b, igU32 c, igU8 d);
igS32 fn_80059B54(void* self, igS32 a, void* b, void* c, igU8 d);
igS32 fn_8003F344(void* obj, const igS32* record);
void* fn_800254E0(void* pool);
void fn_800282F4(void* array, igS32 count, igS32 elementSize);
void fn_8005BAB8(void* list, igS32 newCount);
void* fn_8005C2D4(void* owner);
void fn_8005B9F8(void* list, void* value);
void* fn_8002642C(void* pool);
void* fn_80025F64(void* pool);
void fn_80043F1C(igResult* out, void* obj, igS32 a);
void* memcpy(void*, const void*, unsigned long);
int strcmp(const char* a, const char* b);
void fn_80041D10(igResult* out, void* obj);
void fn_80041DE4(igObject** out, void* obj);

extern const char lbl_801F6D6C[];
extern igU8 lbl_802330B0;
extern void* lbl_802329D4;
extern igObject* lbl_802334E4;
extern void* lbl_802335F0;
extern igObject* lbl_80233394;
extern void* lbl_80232B88;
extern const char* lbl_801FC674;
}

#pragma dont_inline on

/* retail fn_80041CC4: config query, category 2, result slot lbl_802330B0 */
extern "C" void fn_80041CC4() {
    fn_800627B4(lbl_802329D0->_38, 2, lbl_801F6D6C, &lbl_802330B0, 0, 0);
}

/* Moves the partial chunk to the front of the buffer, then asks the handler
 * at +0x5C for the next run of records. */
extern "C" void fn_80041D10(igResult* out, void* obj) {
    igS32 chunk = FLD(igS32, obj, 0xEC);
    igS32 cur = FLD(igS32, obj, 0x44);
    igS32 rem = (chunk - cur) % chunk;
    if (rem > 0)
        memcpy(FLD(void*, obj, 0xF0), (igU8*)FLD(void*, obj, 0xF0) + cur, rem);

    igS32 count = chunk - rem;
    if (FLD(igS32, obj, 0x48) + FLD(igS32, obj, 0xEC) > FLD(igS32, obj, 0x4C))
        count = (FLD(igS32, obj, 0x4C) - FLD(igS32, obj, 0x48)) - rem;

    void* h = FLD(void*, obj, 0x5C);
    igS32 ret = ((igS32 (*)(void*, void*, igS32, igS32))VFN(h, 0x60))(h, (igU8*)FLD(void*, obj, 0xF0) + rem, count, 1);
    if (ret != 1) {
        *out = lbl_802339DC;
    } else {
        FLD(igS32, obj, 0x44) = 0;
        *out = lbl_802339D8;
    }
}

/* Returns the next record in *out (0 when the buffer has no record left). */
extern "C" void fn_80041DE4(igObject** out, void* obj) {
    igS32 cur = FLD(igS32, obj, 0x44);
    const igS32* record = (const igS32*)(FLD(igU8*, obj, 0xF0) + cur);
    if (cur > FLD(igS32, obj, 0xEC) - 9 ||
        FLD(igS32, obj, 0x44) + (fn_8003F344(obj, record) + (FLD(igS32, obj, 0xC0) << 2)) > FLD(igS32, obj, 0xEC)) {
        igS32 r;
        fn_80041D10((igResult*)&r, obj);
        if (r == (igS32)lbl_802339DC.value) {
            *out = 0;
            ADDREF(*out);
            return;
        }
    }

    igU8* p = (igU8*)FLD(void*, obj, 0xF0) + FLD(igS32, obj, 0x44);
    igU32 item = *(igU32*)p;
    if (FLD(igU8, obj, 0x94)) {
        if (!lbl_80233394)
            fn_80045CE0();
        ((void (*)(void*, void*, igS32))VFN(lbl_80233394, 0xC4))(lbl_80233394, &item, 1);
    }

    void** table = (void**)FLD(void*, FLD(void*, obj, 0xAC), 0x10);
    igObject* c = (igObject*)fn_800562CC(table[item], FLD(void*, obj, 0x100));
    if (c && !fn_8005A5AC(c, lbl_80232B88))
        c = 0;

    /* Retail takes and drops a reference on c here and does not test c for
     * null before the release: a null record crashes there too. */
    ADDREF(c);
    RC_DEC_NC(c);
    fn_80058BDC(c, 0);

    igS32 n;
    if (FLD(igS32, obj, 0x58) < 4)
        n = fn_80059848((igS32)c, (igS32)p, obj, (igU32)FLD(void*, obj, 0xAC), FLD(igU8, obj, 0x94));
    else
        n = fn_80059B54(c, (igS32)p, obj, FLD(void*, obj, 0xAC), FLD(igU8, obj, 0x94));

    FLD(igS32, obj, 0x44) += n;
    FLD(igS32, obj, 0x48) += n;
    FLD(igS32, obj, 0x44) += FLD(igS32, obj, 0xC0) << 2;
    FLD(igS32, obj, 0x48) += FLD(igS32, obj, 0xC0) << 2;

    *out = c;
    ADDREF(*out);
    RELEASE(c);
}

/* Refills the per-frame lists from the reader's buffer. */
extern "C" void fn_80042048(igResult* out, void* obj) {
    FLD(igS32, obj, 0x44) = FLD(igS32, obj, 0xEC);
    FLD(igS32, obj, 0x48) = 0;
    FLD(igS32, obj, 0x4C) = FLD(igS32, obj, 0x68);

    if (FLD(igU8, obj, 0x24)) {
        igObject* pool = FLD(igObject*, obj, 0x100);
        RELEASE(FLD(igObject*, obj, 0x28));
        FLD(void*, obj, 0x28) = fn_800254E0(pool);
        igS32 n = FLD(igS32, obj, 0x64);
        void* cont = FLD(void*, obj, 0x28);
        if (n >= 0) {
            if (n > FLD(igS32, cont, 0xC))
                fn_800282F4(cont, n, 4);
            else
                FLD(igS32, cont, 0x8) = n;
        }
        pool = FLD(igObject*, obj, 0x100);
        RELEASE(FLD(igObject*, obj, 0x50));
        FLD(void*, obj, 0x50) = fn_8005C2D4(pool);
    }

    igU32 r;
    fn_80041D10((igResult*)&r, obj);
    if (r == lbl_802339DC.value) {
        *out = lbl_802339DC;
        return;
    }

    fn_8005BAB8(obj, FLD(igS32, obj, 0x64));

    igS32 k = 0;      /* byte offset into the slot arrays */
    for (igS32 i = 0; i < FLD(igS32, obj, 0x64); i++, k += 4) {
        igObject* item = 0;
        fn_80041DE4(&item, obj);
        igObject* held = item;
        ADDREF(item);
        RELEASE(item);
        if (!held) {
            *out = lbl_802339DC;
            return;
        }
        ((void (*)(void*, void*))VFN(held, 0x60))(held, obj);

        if (FLD(igU8, obj, 0x24)) {
            void* cont = FLD(void*, obj, 0x28);
            igU32 w = FLD(igU32, held, 0x18);
            if (FLD(igS32, cont, 0x8) != 0 && i >= 0 && i < FLD(igS32, cont, 0x8))
                *(igU32*)((igU8*)FLD(void*, cont, 0x10) + k) = w;

            ((void (*)(void*, void*))VFN(held, 0x58))(held, (void*)FLD(igU32, held, 0x18));
            ((void (*)(void*, void*))VFN(held, 0x50))(held, 0);
            FLD(igS32, held, 0xC) = i;
            igObject* r27 = (igObject*)((igObject* (*)(void*, void*))VFN(held, 0x54))(held, obj);
            ADDREF(r27);

            RELEASE(*(igObject**)((igU8*)FLD(void*, obj, 0x10) + k));
            if (FLD(igS32, obj, 0x8) != 0 && i >= 0 && i < FLD(igS32, obj, 0x8))
                *(igObject**)((igU8*)FLD(void*, obj, 0x10) + k) = r27;
        } else {
            igObject* r27 = held;
            ADDREF(r27);
            RELEASE(*(igObject**)((igU8*)FLD(void*, obj, 0x10) + k));
            if (FLD(igS32, obj, 0x8) != 0 && i >= 0 && i < FLD(igS32, obj, 0x8))
                *(igObject**)((igU8*)FLD(void*, obj, 0x10) + k) = r27;
        }
        RELEASE(held);
    }

    *out = FLD(igU8, obj, 0xFC) ? lbl_802339DC : lbl_802339D8;
}

/* Address of the current record when the chunk type is 4, else the value at +0xE4. */
extern "C" void* fn_800423E8(void* obj) {
    if (FLD(igS32, FLD(void*, obj, 0x5C), 0x14) == 4)
        return (igU8*)FLD(void*, obj, 0xF0) + FLD(igS32, obj, 0x44);
    return FLD(void*, obj, 0xE4);
}

/* Moves the cursor to `value` inside the buffer; refills when it has run past the chunk. */
extern "C" void fn_80042410(void* obj, void* value) {
    if (FLD(igS32, FLD(void*, obj, 0x5C), 0x14) != 4) {
        FLD(void*, obj, 0xE4) = value;
        return;
    }
    igU8* base = FLD(igU8*, obj, 0xF0);
    igS32 old = FLD(igS32, obj, 0x44);
    FLD(igS32, obj, 0x44) = (igS32)((igU8*)value - base);
    FLD(igS32, obj, 0x48) += (igS32)((igU8*)value - (base + old));
    if (FLD(igS32, obj, 0x48) == FLD(igS32, obj, 0x4C))
        return;

    igU32 r;
    if (FLD(igS32, obj, 0x44) > FLD(igS32, obj, 0xEC) - 9) {
        fn_80041D10((igResult*)&r, obj);
        return;
    }
    if (fn_8003F344(obj, (const igS32*)value) + (FLD(igS32, obj, 0xC0) << 2) + FLD(igS32, obj, 0x44) > FLD(igS32, obj, 0xEC))
        fn_80041D10((igResult*)&r, obj);
}

/* Drops the buffer's current record and reports success in *out. */
extern "C" void fn_800424D8(igResult* out, void* obj) {
    ((void (*)(void*, void*))VFN(FLD(void*, obj, 0x100), 0xE4))(FLD(void*, obj, 0x100), FLD(void*, obj, 0xB4));
    FLD(void*, obj, 0xB4) = 0;
    *out = lbl_802339D8;
}

/* Reads the record header of the next block and rebuilds the name table. */
extern "C" void fn_80042538(igResult* out, void* obj) {
    igU32 r;
    fn_80043F1C((igResult*)&r, obj, FLD(igS32, obj, 0x78));
    if (r == lbl_802339DC.value) {
        *out = lbl_802339DC;
        return;
    }

    FLD(void*, obj, 0xA4) = FLD(void*, obj, 0xF0);
    void* h = FLD(void*, obj, 0x5C);
    ((void (*)(void*, void*, igS32, igS32))VFN(h, 0x60))(h, FLD(void*, obj, 0xA4), FLD(igS32, obj, 0x78), 1);

    igS32 count3 = FLD(igS32, obj, 0x74) * 3;
    igU8* a4 = (igU8*)FLD(void*, obj, 0xA4);
    void* g = lbl_802335F0;
    igS32 classCount = FLD(igS32, g, 0xC);
    igU8* name = a4 + (count3 << 2);
    if (FLD(igU8, obj, 0x94))
        ((void (*)(void*, void*))VFN(FLD(void*, obj, 0xB8), 0xC4))(FLD(void*, obj, 0xB8), a4);

    igObject* r24 = (igObject*)fn_80025F64(FLD(void*, obj, 0x100));
    ADDREF(r24);
    RELEASE(FLD(igObject*, obj, 0xA8));
    FLD(void*, obj, 0xA8) = r24;
    if (FLD(igS32, obj, 0x74) >= FLD(igS32, FLD(void*, obj, 0xA8), 0x8))
        fn_800281F0(FLD(void*, obj, 0xA8), FLD(igS32, obj, 0x74), 4);

    igS32 idx = 0;   /* byte offset into the size table at a4 */
    for (igS32 rec = 0; rec < FLD(igS32, obj, 0x74); rec++) {
        igS32 found = 0;
        void* match = 0;
        igS32 slot = 0;
        igS32 slotBytes = 0;
        while (slot < classCount) {
            match = *(void**)((igU8*)FLD(void*, g, 0x8) + slotBytes);
            const char* nm = (const char*)FLD(void*, ((void* (*)(void*))VFN(match, 0x4C))(match), 0x1C);
            if (strcmp(nm, (const char*)name) == 0) {
                found = 1;
                break;
            }
            slot++;
            slotBytes += 4;
        }
        if (found)
            ((void (*)(void*))VFN(match, 0x4C))(match);
        else
            match = 0;
        fn_8005B9F8(FLD(void*, obj, 0xA8), match);
        igU32 len = *(igU32*)(a4 + idx);
        idx += 0xC;
        name += len;
    }

    FLD(void*, obj, 0xA4) = 0;
    *out = lbl_802339D8;
}

/* Links the three global singletons into the reader's slots at +0x100/+0x104/+0x108. */
extern "C" void fn_80042730(void* obj) {
    igObject* g = lbl_802334E4;
    ADDREF(g);
    RELEASE(FLD(igObject*, obj, 0x100));
    FLD(igObject*, obj, 0x100) = g;

    g = lbl_802334E4;
    ADDREF(g);
    RELEASE(FLD(igObject*, obj, 0x104));
    FLD(igObject*, obj, 0x104) = g;

    g = lbl_802334E4;
    ADDREF(g);
    RELEASE(FLD(igObject*, obj, 0x108));
    FLD(igObject*, obj, 0x108) = g;
}

/* Reads a 12-byte record header, then binds each named slot to its handler. */
extern "C" void fn_80042838(igResult* out, void* obj) {
    igU32 hdr[3];
    igS32 ret = ((igS32 (*)(void*, void*, igS32, igS32))VFN(FLD(void*, obj, 0x5C), 0x60))(FLD(void*, obj, 0x5C), hdr, 12, 1);
    if (ret != 1) {
        *out = lbl_802339DC;
        return;
    }
    if (FLD(igU8, obj, 0x94))
        ((void (*)(void*, void*, igS32))VFN(FLD(void*, obj, 0xB8), 0xC4))(FLD(void*, obj, 0xB8), hdr, 3);

    FLD(igS32, obj, 0xD8) = (igS32)hdr[0] - 12;
    FLD(igS32, obj, 0xE0) = (igS32)hdr[2];
    if (FLD(igS32, obj, 0xE0) <= 0) {
        *out = lbl_802339D8;
        return;
    }

    FLD(void*, obj, 0xD4) = FLD(void*, obj, 0xF0);
    void* h = FLD(void*, obj, 0x5C);
    ret = ((igS32 (*)(void*, void*, igS32, igS32))VFN(h, 0x60))(h, FLD(void*, obj, 0xD4), FLD(igS32, obj, 0xD8), 1);
    if (ret != 1) {
        *out = lbl_802339DC;
        return;
    }

    igU8* d4 = (igU8*)FLD(void*, obj, 0xD4);
    if (FLD(igU8, obj, 0x94))
        ((void (*)(void*, void*, igS32))VFN(FLD(void*, obj, 0xB8), 0xC4))(FLD(void*, obj, 0xB8), d4, FLD(igS32, obj, 0xE0));
    igU8* name = d4 + (FLD(igS32, obj, 0xE0) << 2);

    igObject* localA = FLD(igObject*, lbl_802329D4, 0x28);
    ADDREF(localA);
    igObject* localC = FLD(igObject*, lbl_802329D4, 0x2C);
    ADDREF(localC);
    igS32 classCount = localA ? FLD(igS32, localA, 0x8) : 0;

    igObject* r20 = (igObject*)fn_8002642C(FLD(void*, obj, 0x100));
    ADDREF(r20);
    RELEASE(FLD(igObject*, obj, 0xDC));
    FLD(void*, obj, 0xDC) = r20;
    RELEASE(r20);
    void* dc = FLD(void*, obj, 0xDC);
    if (FLD(igS32, obj, 0xE0) >= FLD(igS32, dc, 0x8))
        fn_800281F0(dc, FLD(igS32, obj, 0xE0), 4);

    igS32 off = 0;   /* byte offset into the size table at d4 */
    for (igS32 k = 0; k < FLD(igS32, obj, 0xE0); k++) {
        igS32 found = 0;
        igObject* entry = (igObject*)0x10;   /* retail stores this literal when nothing matches */
        igS32 slot = 0;
        igS32 slotBytes = 0;
        while (slot < classCount) {
            void* e = *(void**)((igU8*)FLD(void*, localA, 0x10) + slotBytes);
            const char* nm = (const char*)FLD(void*, e, 0x8);
            if (!nm)
                nm = lbl_801FC674;
            if (strcmp(nm, (const char*)name) == 0) {
                found = 1;
                break;
            }
            slot++;
            slotBytes += 4;
        }
        if (found)
            entry = *(igObject**)((igU8*)FLD(void*, localC, 0x10) + slot * 4);

        igObject* table = FLD(igObject*, obj, 0xDC);
        igS32 cnt = FLD(igS32, table, 0x8);
        if (cnt >= FLD(igS32, table, 0xC))
            fn_800282F4(table, cnt + 1, 4);
        else
            FLD(igS32, table, 0x8) = cnt + 1;
        *(igObject**)((igU8*)FLD(void*, table, 0x10) + cnt * 4) = entry;

        igU32 len = *(igU32*)(d4 + off);
        off += 4;
        name += len;
    }

    FLD(void*, obj, 0xD4) = 0;
    *out = lbl_802339D8;
    RELEASE(localC);
    RELEASE(localA);
}

#pragma dont_inline reset
