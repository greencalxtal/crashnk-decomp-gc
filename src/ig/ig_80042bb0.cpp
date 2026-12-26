// Engine unit DOL .text 0x80042BB0..0x80043C14 (11 functions): the reader's
// per-field walks, the release helpers and igIGBFile::readFile (retail symbol
// igIGBFile::readFile at 0x80043790). The reader object
// keeps its field list at +0x10 (count +0x64), its per-type handlers at +0x5C
// and +0x100, the chunk table at +0xC8 and the interned name pool at
// lbl_802333A8. Fields are accessed by offset (FLD) because the class is not
// named yet. Equivalent, not byte-matched: retail call order is kept.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
/* Reference count at +4, freed through fn_800590E4 when its low 23 bits reach 0. */
#define RC_DEC_NC(p) do { FLD(igU32, p, 4) -= 1; if (!(FLD(igU32, p, 4) & 0x7FFFFF)) fn_800590E4((igObject*)(p)); } while (0)
#define ADDREF(p) do { void* _a = (void*)(p); if (_a) FLD(igU32, _a, 4) += 1; } while (0)
#define RELEASE(p) do { void* _r = (void*)(p); if (_r) RC_DEC_NC(_r); } while (0)
/* One step of readFile: a failure result ends the read through fn_80043640. */
#define STEP(fn) do { igResult _s; fn(&_s, self); if (_s.value == lbl_802339DC.value) return fn_80043640(self); } while (0)

extern "C" {
void fn_80040E64(igResult* out, void* obj, const char* name);
void fn_80040F7C(igResult* out, void* obj);
void fn_800411A8(igResult* out, void* obj);
void fn_80041264(igResult* out, void* obj);
void fn_80041C14(igResult* out, void* obj);
void fn_80042048(igResult* out, void* obj);
void fn_80042538(igResult* out, void* obj);
void fn_80042838(igResult* out, void* obj);
void fn_800424D8(igResult* out, void* obj);
void fn_80041D10(igResult* out, void* obj);
void* fn_8002ACB4(void* owner, igS32 value);
void* fn_80064E74(void* self, void* arg1);
void fn_8005B9F8(void* list, void* value);
igU8 fn_8005A5AC(void* obj, void* meta);
void fn_800590E4(igObject* p);
void fn_80058A30(void* self);
void fn_8006BD54(void* block, void* chunk);
void* fn_8004679C(void* memory);
void* fn_800468DC(void* pool, const void* text);
igU32 fn_80046988(igS32 size);
void* fn_80065890();
void fn_8003F5B4(void* obj);
int fn_80064468(const char* fmt, ...);
int sprintf(char*, const char*, ...);

extern void* lbl_80233818;
extern void* lbl_80233304;
extern void* lbl_802333A8;
extern igU8 lbl_802331B4;
extern char lbl_802330B4[];
extern const char lbl_801F6D7C[];
extern const char lbl_801F6D8C[];
}

#pragma dont_inline on

/* Calls vtable slot `vslot` of each list element whose match against
 * lbl_80233818 equals `want`, with the reader as the second argument. */
static void walk_list(void* obj, igU8 want, igS32 vslot) {
    for (igS32 i = 0; i < FLD(igS32, obj, 0x64); i++) {
        void* elem = ((void**)FLD(void*, obj, 0x10))[i];
        if ((fn_8005A5AC(elem, lbl_80233818) != 0) != (want != 0))
            continue;
        void* item = fn_8002ACB4(obj, i);
        ((void (*)(void*, void*))VFN(item, vslot))(item, obj);
    }
}

/* walk_list for the refcounted handler (slot 0x6c): the item is held across the call. */
static void walk_list_ref(void* obj, igU8 want, igS32 vslot) {
    for (igS32 i = 0; i < FLD(igS32, obj, 0x64); i++) {
        void* elem = ((void**)FLD(void*, obj, 0x10))[i];
        if ((fn_8005A5AC(elem, lbl_80233818) != 0) != (want != 0))
            continue;
        void* item = fn_8002ACB4(obj, i);
        ADDREF(item);
        ((void (*)(void*, void*))VFN(item, vslot))(item, obj);
        RELEASE(item);
    }
}

/* Releases a string stored past an 8-byte {block, count} header (count at +4,
 * the block pointer at +0). */
static void hdr_release(void* p) {
    if (!p)
        return;
    igU8* h = (igU8*)p - 8;
    FLD(igU32, h, 4) -= 1;
    if (FLD(igU32, h, 4) == 0)
        fn_8006BD54(FLD(void*, h, 0), h);
}

/* Interned-name pool, created on first use. */
static void* name_pool() {
    if (!lbl_802333A8) {
        igU32 p = fn_80046988(0x10);
        lbl_802333A8 = p ? fn_8004679C((void*)p) : 0;
    }
    return lbl_802333A8;
}

/* retail fn_80042BB0: copies three reader fields, then walks the match list
 * (vslot 0x64, then 0x68 or the refcounted 0x6c by the count at +0x58). */
extern "C" void fn_80042BB0(igResult* out, void* obj) {
    FLD(igU32, obj, 0xE4) = FLD(igU32, obj, 0xA0);
    FLD(igU32, obj, 0x44) = FLD(igU32, obj, 0xEC);
    FLD(igU32, obj, 0x48) = 0;
    FLD(igU32, obj, 0x4C) = FLD(igU32, obj, 0x80);

    igU32 r;
    fn_80041D10((igResult*)&r, obj);
    if (r == lbl_802339DC.value) {
        *out = lbl_802339DC;
        return;
    }

    walk_list(obj, 1, 0x64);
    if (FLD(igS32, obj, 0x58) < 4)
        walk_list(obj, 1, 0x68);
    else
        walk_list_ref(obj, 1, 0x6c);
    *out = lbl_802339D8;
}

/* retail fn_80042DAC: the complementary walk (items that do not match). */
extern "C" void fn_80042DAC(igResult* out, void* obj) {
    walk_list(obj, 0, 0x64);
    if (FLD(igS32, obj, 0x58) < 4)
        walk_list(obj, 0, 0x68);
    else
        walk_list(obj, 0, 0x6c);
    *out = lbl_802339D8;
}

/* retail fn_80042F1C: flushes through fn_8003F5B4 when the count at +0xB0 is positive. */
extern "C" void fn_80042F1C(void* obj) {
    if (FLD(igS32, obj, 0xB0) > 0)
        fn_8003F5B4(obj);
}

/* retail fn_80042F48: releases every owned slot and clears the reader's state. */
extern "C" void fn_80042F48(void* obj) {
    /* retail releases the +0xA8 slot twice (the first release does not clear it) */
    RELEASE(FLD(void*, obj, 0xA8));
    RELEASE(FLD(void*, obj, 0xA8));
    FLD(void*, obj, 0xA8) = 0;
    RELEASE(FLD(void*, obj, 0xAC));
    FLD(void*, obj, 0xAC) = 0;
    RELEASE(FLD(void*, obj, 0x38));
    FLD(void*, obj, 0x38) = 0;
    FLD(void*, obj, 0x98) = 0;
    FLD(void*, obj, 0x9C) = 0;
    FLD(void*, obj, 0xA4) = 0;
    FLD(void*, obj, 0xA0) = 0;
    RELEASE(FLD(void*, obj, 0x50));
    FLD(void*, obj, 0x50) = 0;
    ((void (*)(void*, void*))VFN(FLD(void*, obj, 0x100), 0xE4))(FLD(void*, obj, 0x100), FLD(void*, obj, 0xF0));
    FLD(void*, obj, 0xF0) = 0;
}

/* retail fn_80043088: calls vslot 0x5C of each handler with its paired entry, then frees the table. */
extern "C" void fn_80043088(void* obj) {
    if (FLD(void*, obj, 0x28)) {
        igS32 n = FLD(igS32, FLD(void*, obj, 0x28), 8);
        for (igS32 i = 0; i < n; i++) {
            void* h = ((void**)FLD(void*, obj, 0x10))[i];
            void* e = ((void**)FLD(void*, FLD(void*, obj, 0x28), 0x10))[i];
            ((void (*)(void*, void*))VFN(h, 0x5C))(h, e);
        }
        RELEASE(FLD(void*, obj, 0x28));
        FLD(void*, obj, 0x28) = 0;
    }
    fn_80058A30(obj);
}

/* retail fn_80043170: reads one record through the handler and takes the next chunk slot. */
extern "C" void fn_80043170(igResult* out, void* obj) {
    if (FLD(igU8, obj, 0xBC)) {
        igS32 off = FLD(igS32, lbl_80233304, 8);
        igS32 ret = ((igS32 (*)(void*, void*, igS32, igS32))VFN(FLD(void*, obj, 0x5C), 0x60))(
            FLD(void*, obj, 0x5C), (igU8*)obj + off, 4, 1);
        if (ret != 1) {
            *out = lbl_802339DC;
            return;
        }
        if (FLD(igU8, obj, 0x94))
            ((void (*)(void*, void*, igS32))VFN(FLD(void*, obj, 0xB8), 0xC4))(FLD(void*, obj, 0xB8), (igU8*)obj + off, 1);

        void* item = fn_8002ACB4(obj, FLD(igS32, obj, 0xC4));
        void* n = FLD(void*, item, 0x18);
        ADDREF(n);
        RELEASE(FLD(void*, obj, 0x1C));
        FLD(void*, obj, 0x1C) = n;
    }
    *out = lbl_802339D8;
}

/* retail fn_8004328C: reads a 12-byte header and the name block, then rebuilds
 * the two interned name strings and the per-entry list. */
extern "C" void fn_8004328C(igResult* out, void* obj) {
    if (!FLD(igU8, obj, 0xBD)) {
        *out = lbl_802339D8;
        return;
    }

    igU32 hdr[3];
    igS32 ret = ((igS32 (*)(void*, void*, igS32, igS32))VFN(FLD(void*, obj, 0x5C), 0x60))(FLD(void*, obj, 0x5C), hdr, 0xC, 1);
    if (ret != 1) {
        *out = lbl_802339DC;
        return;
    }
    if (FLD(igU8, obj, 0x94))
        ((void (*)(void*, void*, igS32))VFN(FLD(void*, obj, 0xB8), 0xC4))(FLD(void*, obj, 0xB8), hdr, 3);

    FLD(igU32, obj, 0xCC) = hdr[0] - 12;
    igU32 count = hdr[2];
    FLD(void*, obj, 0xC8) = ((void* (*)(void*, igS32, igS32))VFN(FLD(void*, obj, 0x100), 0xB8))(
        FLD(void*, obj, 0x100), (igS32)FLD(igU32, obj, 0xCC), 0x10);

    ret = ((igS32 (*)(void*, void*, igS32, igS32))VFN(FLD(void*, obj, 0x5C), 0x60))(
        FLD(void*, obj, 0x5C), FLD(void*, obj, 0xC8), (igS32)FLD(igU32, obj, 0xCC), 1);
    if (ret != 1) {
        *out = lbl_802339DC;
        return;
    }

    if (FLD(igU8, obj, 0x94))
        ((void (*)(void*, void*, igS32))VFN(FLD(void*, obj, 0xB8), 0xC4))(FLD(void*, obj, 0xB8), FLD(void*, obj, 0xC8), (igS32)count);

    igU8* sizes = (igU8*)FLD(void*, obj, 0xC8);
    igU8* name = sizes + count * 4;

    if (!FLD(void*, obj, 0x20))
        FLD(void*, obj, 0x20) = fn_80065890();
    if (FLD(void*, obj, 0x20)) {
        void* text = FLD(void*, FLD(void*, obj, 0x20), 0x10);
        void* nv = fn_800468DC(name_pool(), text);
        void* old = FLD(void*, obj, 0xD0);
        hdr_release(old);
        FLD(void*, obj, 0xD0) = nv;

        text = FLD(void*, obj, 0xB4);
        nv = fn_800468DC(name_pool(), text);
        old = FLD(void*, FLD(void*, obj, 0x20), 0x10);
        hdr_release(old);
        FLD(void*, FLD(void*, obj, 0x20), 0x10) = nv;
    }

    for (igS32 i = 0; i < (igS32)count; i++) {
        void* e = fn_80064E74(FLD(void*, obj, 0x20), name);
        fn_8005B9F8(FLD(void*, obj, 0x18), e);
        name += ((igU32*)sizes)[i];
    }

    ((void (*)(void*, void*))VFN(FLD(void*, obj, 0x100), 0xE4))(FLD(void*, obj, 0x100), FLD(void*, obj, 0xC8));
    FLD(void*, obj, 0xC8) = 0;

    void* list = FLD(void*, obj, 0x20);
    if (!list) {
        *out = lbl_802339D8;
        return;
    }
    void* text = FLD(void*, obj, 0xD0);
    void* nv = fn_800468DC(name_pool(), text);
    void* old = FLD(void*, list, 0x10);
    hdr_release(old);
    FLD(void*, list, 0x10) = nv;

    nv = fn_800468DC(name_pool(), 0);
    old = FLD(void*, obj, 0xD0);
    hdr_release(old);
    FLD(void*, obj, 0xD0) = nv;

    *out = lbl_802339D8;
}

/* retail fn_80043640: failure exit of readFile, clears the flags and returns -1. */
extern "C" igS32 fn_80043640(void* obj) {
    fn_80042F48(obj);
    FLD(igU8, obj, 0x2C) = 0;
    FLD(igU8, obj, 0x2D) = 0;
    fn_80042F1C(obj);
    return -1;
}

/* retail fn_80043684: sets the +0x34 flag on first use and notifies each item. */
extern "C" void fn_80043684(igResult* out, void* obj) {
    igS32 flag = FLD(igU8, obj, 0x34) == 0;
    igS32 n = FLD(igS32, obj, 8);
    for (igS32 i = 0; i < n; i++) {
        void* item = fn_8002ACB4(obj, i);
        ((void (*)(void*, igS32))VFN(item, 0x74))(item, flag);
    }
    if (flag)
        FLD(igU8, obj, 0x34) = 1;
    *out = lbl_802339D8;
}

/* retail fn_80043718: notifies every item of the list through vslot 0x78. */
extern "C" void fn_80043718(igResult* out, void* obj) {
    for (igS32 i = 0; i < FLD(igS32, obj, 8); i++) {
        void* item = fn_8002ACB4(obj, i);
        ((void (*)(void*, void*))VFN(item, 0x78))(item, obj);
    }
    *out = lbl_802339D8;
}

/* retail igIGBFile::readFile (0x80043790): formats the path, runs each loader
 * step in order and stops with -1 on the first failure. */
class igIGBFile {
public:
    igS32 readFile(const char* name);
};

igS32 igIGBFile::readFile(const char* name) {
    void* self = this;
    sprintf(lbl_802330B4, lbl_801F6D7C, name);
    FLD(igU8, self, 0x2D) = 0;
    FLD(igU8, self, 0x2C) = 1;
    FLD(igU8, self, 0x34) = 0;

    igResult r;
    fn_80040E64(&r, self, name);
    if (r.value == lbl_802339DC.value)
        return fn_80043640(self);

    STEP(fn_80040F7C);

    if (FLD(igS32, self, 0x58) < 5 && FLD(igU8, self, 0xBD)) {
        if (!lbl_802331B4) {
            igU32 c = FLD(igU32, FLD(void*, self, 0x5C), 0xC);
            if (fn_80064468(lbl_801F6D8C, c, c) == 2)
                lbl_802331B4 = 1;
        }
        return fn_80043640(self);
    }

    if (FLD(igS32, self, 0x58) >= 3) {
        STEP(fn_80042538);
        STEP(fn_80042838);
    }
    STEP(fn_800411A8);
    STEP(fn_80041264);
    STEP(fn_80041C14);
    if (FLD(igS32, self, 0x58) >= 5)
        STEP(fn_8004328C);
    STEP(fn_80042048);
    if (FLD(igS32, self, 0x58) >= 5)
        STEP(fn_80043170);
    STEP(fn_80042BB0);

    {
        igResult s;
        ((void (*)(igResult*, void*))VFN(self, 0x78))(&s, self);
        if (s.value == lbl_802339DC.value)
            return fn_80043640(self);
    }
    if (FLD(igS32, self, 0x58) < 3)
        STEP(fn_80042538);
    if (FLD(igS32, self, 0x58) < 5)
        STEP(fn_80043170);
    if (FLD(igS32, self, 0x58) < 5)
        STEP(fn_8004328C);
    STEP(fn_80042DAC);
    STEP(fn_800424D8);

    {
        igResult s;
        fn_80043684(&s, self);
    }
    if (FLD(igU8, self, 0xFD) == 1) {
        igResult s;
        ((void (*)(igResult*, void*))VFN(self, 0x6C))(&s, self);
        if (s.value == lbl_802339DC.value)
            return fn_80043640(self);
    }

    FLD(igU8, self, 0x2D) = 1;
    FLD(igU8, self, 0x2C) = 0;
    fn_80042F1C(self);
    fn_80042F48(self);
    return FLD(igS32, self, 8);
}

#ifdef PORT
// The retail vtable slot 0x68 names this method with mwcc's mangling; see
// igArenaMemoryPool.cpp.
extern "C" igS32 readFile__9igIGBFileFPCc(igIGBFile* self, const char* name) {
    return self->readFile(name);
}
#endif
