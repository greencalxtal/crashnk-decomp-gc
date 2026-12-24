// ig unit .text 0x800D4AFC-0x800D4C94 (fn_800D4AFC, 1 function): registers eight
// fields of the meta class in lbl_8023ABE0 from the descriptor data at lbl_802104B8.
// Each field's function slot at +0x34 points at a neighbouring function of this
// unit (fn_800D4CA4) or at an engine function.
#include "ig/ig_twins.h"

extern "C" igMetaObject* lbl_8023ABE0;
extern "C" char lbl_802104B8[];
extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void fn_80031D30(void* field, const char* name);
extern "C" void fn_80056738(igMetaObject* meta, void* a, void* b, void* c, igS32 index);
extern "C" void fn_800D4CA4();
extern "C" void fn_800C84E8();
extern "C" void fn_800D6AD4();
extern "C" void fn_800D6A78();

extern "C" void fn_800D4AFC() {
    igMetaObject* meta = lbl_8023ABE0;
    char* d = lbl_802104B8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, d + 0x14, 8);

    void* f = fn_80056674(meta, n);
    fn_80031D30(f, d + 0xF0);
    *(void**)((char*)f + 0x34) = (void*)fn_800D4CA4;

    f = fn_80056674(meta, n + 1);
    fn_80031D30(f, d + 0xF4);
    *(void**)((char*)f + 0x34) = (void*)fn_800D4CA4;

    f = fn_80056674(meta, n + 2);
    fn_80031D30(f, d + 0xF8);
    *(void**)((char*)f + 0x34) = (void*)fn_800D4CA4;

    f = fn_80056674(meta, n + 3);
    fn_80031D30(f, d + 0xFC);
    *(void**)((char*)f + 0x34) = (void*)fn_800D4CA4;

    f = fn_80056674(meta, n + 4);
    fn_80031D30(f, d + 0x100);
    *(void**)((char*)f + 0x34) = (void*)fn_800D4CA4;

    f = fn_80056674(meta, n + 5);
    fn_80031D30(f, d + 0x104);
    *(void**)((char*)f + 0x34) = (void*)fn_800C84E8;

    f = fn_80056674(meta, n + 6);
    fn_80031D30(f, d + 0x108);
    *(void**)((char*)f + 0x34) = (void*)fn_800D6AD4;

    f = fn_80056674(meta, n + 7);
    fn_80031D30(f, d + 0x10C);
    *(void**)((char*)f + 0x34) = (void*)fn_800D6A78;

    fn_80056738(meta, d + 0x90, d + 0xB0, d + 0xD0, n);
}
