// ig unit .text 0x800FAD98-0x800FB0A4
// fn_800FAD98: when the handles at +0xA4 and +0xBC are empty, fetch them from
// fn_8005A8B4/fn_80098284 and set their state (vt slots 0x58, 0x78). Then reset the
// entries selected by the lbl_802396C8 table, and push or pull the lbl_8023ECB8 table
// entries through fn_800F7A50 / fn_800F7B0C (and fn_800F77D4 / fn_800F787C when the
// selected entry is empty).

#include "ig/ig_twins.h"

extern "C" {
extern void* lbl_802396C8;
extern igU8 lbl_8023ECB8[];
void* fn_8005A8B4(void* self);
void* fn_80098284(void* value);
void fn_80098398(void);
void fn_800FB504(void* self);
void fn_8012B7F0(void* a, igS32 b, igS32 c);
void fn_8012B8F8(void* a);
igS32 fn_801362B8(void* a, void* b);
void fn_800F77D4(void* a, void* b);
void fn_800F787C(void* a, void* b);
void fn_800F7A50(void* a, void* b);
void fn_800F7B0C(void* a, void* b);
}

// Replaces the handle at `slot` of `self` with a fresh one from fn_80098284 and sets its state.
static void refreshHandle(igU8* self, igS32 slot, igS32 state) {
    void* a = fn_8005A8B4(self);
    void* old = *(void**)(self + slot);
    if (old != 0) {
        igU32 count = *(igU32*)((igU8*)old + 4) - 1;
        *(igU32*)((igU8*)old + 4) = count;
        if ((count & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)old);
    }
    void* h = fn_80098284(a);
    *(void**)(self + slot) = h;
    void** vt = *(void***)h;
    ((void (*)(void*, igS32))vt[0x58 / 4])(h, state);
    void* scene = *(void**)(self + 0x20);
    void* sub = *(void**)((igU8*)scene + 0xC);
    vt = *(void***)h;
    ((void (*)(void*, void*))vt[0x78 / 4])(h, sub);
}

extern "C" void fn_800FAD98(void* self, void* arg1) {
    igU8* s = (igU8*)self;
    igU8* a1 = (igU8*)arg1;
    if (*(void**)(s + 0xA4) == 0)
        refreshHandle(s, 0xA4, 1);
    if (*(void**)(s + 0xBC) == 0)
        refreshHandle(s, 0xBC, 2);

    void* table = *(void**)(a1 + 0x34);
    fn_8012B7F0(*(void**)(a1 + 0x44), 0, 0);
    fn_800FB504(self);
    if (lbl_802396C8 == 0 || (*(igU32*)((igU8*)lbl_802396C8 + 0x24) & 4) == 0)
        fn_80098398();

    // The entry selected by lbl_802396C8 decides whether the empty-handle path runs.
    igU8* t = (igU8*)table;
    igU8* ent = (igU8*)((void**)*(void**)(*(igU8**)(t + 0x10) + 0x10))[
        ((igU32*)*(void**)(t + 0x44))[*(igU32*)((igU8*)lbl_802396C8 + 8)]];
    igU32 nonEmpty = 0;
    if (ent != 0)
        nonEmpty = *(igU32*)(ent + 8) != 0;

    if (!nonEmpty) {
        fn_800F77D4(table, *(void**)(lbl_8023ECB8 + 0x4E0));
        fn_800F77D4(table, *(void**)(s + 0xAC));
    }
    fn_800F7A50(table, *(void**)(lbl_8023ECB8 + 0x4E4));
    fn_800F7A50(table, *(void**)(s + 0xA4));
    fn_800F7A50(table, *(void**)(s + 0xB0));
    fn_800F7A50(table, *(void**)(lbl_8023ECB8 + 0x524));
    fn_800F7A50(table, *(void**)(lbl_8023ECB8 + 0x4E8));
    fn_800F7A50(table, *(void**)(s + 0xBC));
    fn_800F7A50(table, *(void**)(lbl_8023ECB8 + 0x518));
    fn_800F7A50(table, *(void**)(lbl_8023ECB8 + 0x528));
    fn_800F7A50(table, *(void**)(lbl_8023ECB8 + 0x4EC));
    fn_800F7A50(table, *(void**)(lbl_8023ECB8 + 0x52C));
    fn_801362B8(arg1, self);
    fn_800F7B0C(table, *(void**)(lbl_8023ECB8 + 0x52C));
    fn_800F7B0C(table, *(void**)(lbl_8023ECB8 + 0x4EC));
    fn_800F7B0C(table, *(void**)(lbl_8023ECB8 + 0x528));
    fn_800F7B0C(table, *(void**)(lbl_8023ECB8 + 0x518));
    fn_800F7B0C(table, *(void**)(s + 0xBC));
    fn_800F7B0C(table, *(void**)(lbl_8023ECB8 + 0x4E8));
    fn_800F7B0C(table, *(void**)(lbl_8023ECB8 + 0x524));
    fn_800F7B0C(table, *(void**)(s + 0xB0));
    fn_800F7B0C(table, *(void**)(s + 0xA4));
    fn_800F7B0C(table, *(void**)(lbl_8023ECB8 + 0x4E4));
    if (!nonEmpty) {
        fn_800F787C(table, *(void**)(s + 0xAC));
        fn_800F787C(table, *(void**)(lbl_8023ECB8 + 0x4E0));
    }
    fn_8012B8F8(*(void**)(a1 + 0x44));
}
