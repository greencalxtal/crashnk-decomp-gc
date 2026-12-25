// Engine unit .text 0x800DE70C-0x800DF1C4 (fn_800DE70C, fn_800DEFD0, fn_800DF0DC).
// fn_800DE70C refreshes the eight reference slots of an object (+0x18..+0x34)
// from the engine globals lbl_8023ADC0 (or from a vtable query on
// lbl_802334F8 when the global is empty), then the two slots +0x128 / +0x12C.
// fn_800DEFD0 appends the object to the table lbl_8023AFA0 and copies two
// flag bytes through fn_8013FF58. fn_800DF0DC removes it again.
// Equivalent, not matching: the compiler's register and branch layout of the
// slot blocks is not reproduced (the C has one helper per shape).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_8023ADC0[];
extern void* lbl_802334F8;
extern void* lbl_8023AFA0;
extern char lbl_80211D38[];
extern char lbl_80211D48[];
void fn_80058A2C(void* self, igU8 arg);
void fn_80058A38(void);
void fn_80058A5C(void* self);
void* fn_8005A8B4(void* self);
void* fn_80070994(void* arg);
void* fn_800DF1D0(void* self);
igS32 fn_800DF1D8(void* self);
void* fn_800C5640(igS32 v);
void* fn_800C5C4C(igS32 v);
void* fn_8004E1C0(void);
void* fn_800E10EC(void* arg);
void fn_800282F4(void* vec, igS32 n, igS32 elem);
void fn_800288A4(void* list, igS32 index);
void fn_8013FF58(void* meta, igS32 idx, char* name, void* addr, igU8 value, igS32 flag);
}

typedef void* (*VtQueryFn)(void* self, igS32 idx);
typedef void (*VtVoidFn)(void* self);

static void* vtQuery(void* obj, igS32 idx) {
    void* vt = *(void**)obj;
    return ((VtQueryFn)(*(void**)((char*)vt + 8)))(obj, idx);
}

static void refInc(void* p) {
    if (p)
        *(igU32*)((char*)p + 4) += 1;
}

static void refRelease(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

// Store r into a counted slot: take the new reference first, then drop the old.
static void setSlot(void* slotAddr, void* r) {
    refInc(r);
    refRelease(*(void**)slotAddr);
    *(void**)slotAddr = r;
}

// Fallback of a slot: the object returned by vtable query `ib` on lbl_802334F8
// when it differs from query `ia`, otherwise the object from fn_8005A8B4.
static void* slotFallback(void* self, igS32 ia, igS32 ib, igS32 ifb) {
    void* obj = lbl_802334F8;
    void* a = vtQuery(obj, ia);
    void* b = vtQuery(obj, ib);
    if (b == a)
        return fn_8005A8B4(self);
    return vtQuery(obj, ifb);
}

extern "C" void fn_800DE70C(void* self, igU8 arg) {
    igU8* s = (igU8*)self;
    char* g = lbl_8023ADC0;
    fn_80058A2C(self, arg);

    setSlot(s + 0x18, *(void**)(g + 0x1E8) ? *(void**)(g + 0x1E8) : slotFallback(self, 0, 8, 8));
    setSlot(s + 0x1C, *(void**)(g + 0x1EC) ? *(void**)(g + 0x1EC) : slotFallback(self, 0, 7, 8));
    setSlot(s + 0x20, *(void**)(g + 0x1F0) ? *(void**)(g + 0x1F0) : fn_8005A8B4(self));
    setSlot(s + 0x24, *(void**)(g + 0x1F4) ? *(void**)(g + 0x1F4) : slotFallback(self, 0, 6, 6));
    setSlot(s + 0x28, *(void**)(g + 0x1F8) ? vtQuery(lbl_802334F8, 9) : slotFallback(self, 0, 9, 9));
    setSlot(s + 0x2C, *(void**)(g + 0x1FC) ? *(void**)(g + 0x1FC) : fn_8005A8B4(self));
    setSlot(s + 0x30, *(void**)(g + 0x200) ? *(void**)(g + 0x200) : slotFallback(self, 0, 5, 5));
    setSlot(s + 0x34, fn_80070994(fn_800DF1D0(self)));

    void* o = *(void**)(s + 0x34);
    VtVoidFn f70 = *(VtVoidFn*)((char*)*(void**)o + 0x70);
    f70(o);

    igS32 k = fn_800DF1D8(self);
    void* old = *(void**)(s + 0x128);
    refRelease(old);
    *(void**)(s + 0x128) = fn_800C5640(k);

    k = fn_800DF1D8(self);
    old = *(void**)(s + 0x12C);
    refRelease(old);
    *(void**)(s + 0x12C) = fn_800C5C4C(k);
}

extern "C" void fn_800DEFD0(void* self) {
    igU8* s = (igU8*)self;
    fn_80058A38();
    if (lbl_8023AFA0 == 0)
        lbl_8023AFA0 = fn_800E10EC(fn_8004E1C0());

    igU8* t = (igU8*)lbl_8023AFA0;
    *(igU32*)(s + 0x14) = *(igU32*)(t + 0x8);
    igS32 count = *(igS32*)(t + 0x8);
    if (count < *(igS32*)(t + 0xC))
        *(igS32*)(t + 0x8) = count + 1;
    else
        fn_800282F4(t, count + 1, 4);
    ((void**)*(void**)(t + 0x10))[count] = self;

    void* meta = lbl_802329D0->_38;
    igU8 a = s[0x38];
    igU8 b = s[0x39];
    fn_8013FF58(meta, 4, lbl_80211D38, &a, a, 1);
    fn_8013FF58(meta, 4, lbl_80211D48, &b, b, 1);
    s[0x38] = a;
    s[0x39] = b;
}

extern "C" void fn_800DF0DC(void* self) {
    igU8* s = (igU8*)self;
    // No NULL test in retail on this slot.
    igU32* rc = (igU32*)(*(char**)(s + 0x34) + 4);
    *rc -= 1;
    if ((*rc & 0x7FFFFF) == 0)
        fn_800590E4(*(igObject**)(s + 0x34));

    igU8* t = (igU8*)lbl_8023AFA0;
    igS32 idx = -1;
    igS32 n = *(igS32*)(t + 0x8);
    for (igS32 i = 0; i < n; i++) {
        if (((void**)*(void**)(t + 0x10))[i] == self) {
            idx = i;
            break;
        }
    }
    if (idx >= 0)
        fn_800288A4(t, idx);

    t = (igU8*)lbl_8023AFA0;
    if (*(igS32*)(t + 0x8) == 0) {
        refRelease(t);
        lbl_8023AFA0 = 0;
    }
    fn_80058A5C(self);
}
