// Engine unit .text 0x800DDCF8-0x800DDF08 (fn_800DDCF8, fn_800DDE50, fn_800DDEAC).
// fn_800DDCF8 registers six slot entries of the meta object lbl_8023AD68 and
// stores the callbacks fn_800DDE50, fn_800C84E8 and fn_800DDEAC into them.
// fn_800DDE50 and fn_800DDEAC lazily create their shared table objects
// (same shape as fn_8014A310 and fn_800D6A78).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_8023AD68;
extern void* lbl_8023AD60;
extern void* lbl_8023AD88;
extern void* lbl_8023AD90;
extern char lbl_802119B0[];
extern char lbl_80211AD0[];
extern char lbl_80211B70[];
void fn_800C84E8(void);
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* table, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void* fn_800575B0(void* arg);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
void fn_80031D30(void* field, const char* name);
void* fn_80054328(void* a, void* b, void* c, igS32 n);
}

extern "C" void* fn_800DDE50() {
    char* tbl = lbl_80211AD0;
    if (lbl_8023AD88 == 0)
        lbl_8023AD88 = fn_80054328(tbl + 0x88, tbl + 0x68, tbl + 0x78, 4);
    return lbl_8023AD88;
}

extern "C" void* fn_800DDEAC() {
    char* tbl = lbl_80211B70;
    if (lbl_8023AD90 == 0)
        lbl_8023AD90 = fn_80054328(tbl + 0x5C, tbl + 0x4C, tbl + 0x54, 2);
    return lbl_8023AD90;
}

extern "C" void fn_800DDCF8() {
    void* g = lbl_8023AD68;
    igS32 n = fn_80056B18(g);
    fn_800566BC(g, lbl_802119B0 + 0x18, 6);
    void* o = fn_80056674(g, n);
    *(igU8*)((char*)o + 0x26) = 0;
    o = fn_80056674(g, n + 1);
    *(igU8*)((char*)o + 0x26) = 0;
    o = fn_80056674(g, n + 2);
    if (lbl_8023AD60 == 0)
        lbl_8023AD60 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)o + 0x38) = lbl_8023AD60;
    o = fn_80056674(g, n + 3);
    fn_80031D30(o, lbl_802119B0 + 0xC4);
    *(void**)((char*)o + 0x34) = (void*)fn_800DDE50;
    o = fn_80056674(g, n + 4);
    fn_80031D30(o, lbl_802119B0 + 0xC8);
    *(void**)((char*)o + 0x34) = (void*)fn_800C84E8;
    o = fn_80056674(g, n + 5);
    fn_80031D30(o, lbl_802119B0 + 0xCC);
    *(void**)((char*)o + 0x34) = (void*)fn_800DDEAC;
    fn_80056738(g, lbl_802119B0 + 0x7C, lbl_802119B0 + 0x94, lbl_802119B0 + 0xAC, (void*)n);
}
