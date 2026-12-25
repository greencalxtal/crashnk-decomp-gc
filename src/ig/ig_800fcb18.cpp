// ig unit .text 0x800FCB18-0x800FCEE4
// fn_800FCB18: registers the handler of the node class `meta` in the dispatch
// table (the base registration under fn_80102090).
// fn_800FCDF0: stores the shared dispatch table in the object.
// fn_800FCE9C: creates the shared dispatch table and registers the classes.

#include "ig/ig_object.h"
#include "ig/ig_meta_object.h"

extern "C" {
extern igMetaObject* lbl_8023E1C8;
extern igMetaObject* lbl_80241380;
extern igMetaObject* lbl_80241B20;
extern igMetaObject* lbl_8023FE70;
extern igMetaObject* lbl_802413D0;
extern igMetaObject* lbl_80240328;
extern igMetaObject* lbl_80240918;
extern igMetaObject* lbl_80240928;
extern igMetaObject* lbl_80240920;
extern igMetaObject* lbl_80240A58;
extern igMetaObject* lbl_80240A50;
extern igMetaObject* lbl_8023F718;
extern igMetaObject* lbl_8023F1F0;
extern igMetaObject* lbl_80240938;
extern igMetaObject* lbl_802409C0;
extern igMetaObject* lbl_802409B8;
extern igMetaObject* lbl_80240950;
extern igMetaObject* lbl_80240948;
extern igMetaObject* lbl_80240940;
extern igMetaObject* lbl_802408A8;
extern igMetaObject* lbl_80240E60;
extern igMetaObject* lbl_80241BE0;
extern igMetaObject* lbl_80241B88;
extern igMetaObject* lbl_8023ECA8;
extern igMetaObject* lbl_80240A90;
extern igMetaObject* lbl_8023EBE8;
extern igMetaObject* lbl_802422C8;
extern igMetaObject* lbl_8023EC88;
extern igMetaObject* lbl_802420A0;
extern igMetaObject* lbl_80242140;
extern igMetaObject* lbl_80242130;
extern igMetaObject* lbl_8023F840;
extern igMetaObject* lbl_80240970;
extern igMetaObject* lbl_80242108;
extern igMetaObject* lbl_80240A60;
extern igObject* lbl_8023F720;   /* shared dispatch table */

void fn_80135EA0(void* list, void* object);
void fn_8011D270();
igU8 fn_8005695C(void* meta, void* parent);
void* fn_801361E0(void* list, void* object, void* handler);
void fn_80135F80(void* self, igU8 flag);
void* fn_8004E1C0();
igObject* fn_80123B38(void* pool);
void fn_80088048();
void fn_80098398();
void fn_800939EC();
void fn_8009BFC0();
void fn_8009A4C4();
void fn_8009CD14();
void fn_8009C934();

void fn_800FE7FC();
void fn_800FFEF4();
void fn_800FFF24();
void fn_800FFF54();
void fn_801006D0();
void fn_8010037C();
void fn_800FE920();
void fn_800FEA88();
void fn_800FE98C();
void fn_800FFCD0();
void fn_800FDEA8();
void fn_800FFCA0();
void fn_800FFC70();
void fn_800FE834();
void fn_800FDD9C();
void fn_800FDE10();
void fn_800FFB58();
void fn_800FFAA4();
void fn_800FF880();
void fn_800FF100();
void fn_800FFEC4();
void fn_800FF514();
void fn_80100264();
void fn_80100574();
void fn_800FED3C();
void fn_800FEF38();
void fn_800FF834();
void fn_800FEBA0();
void fn_800FDCE0();
void fn_800FFF84();
void fn_8010013C();
void fn_800FF9F4();
void fn_8010044C();
void fn_80100758();
}

struct Handler {
    igMetaObject* meta;
    void* fn;
};

extern "C" void fn_800FCB18(void* self, void* meta) {
    fn_80135EA0(self, meta);
    if (lbl_80240A60 == 0 || !(lbl_80240A60->_flags & 4))
        fn_8011D270();
    if (!fn_8005695C(meta, lbl_80240A60))
        return;

    Handler table[34] = {
        {lbl_8023E1C8, (void*)fn_800FE7FC},
        {lbl_80241380, (void*)fn_800FFEF4},
        {lbl_80241B20, (void*)fn_800FFF24},
        {lbl_8023FE70, (void*)fn_800FFF54},
        {lbl_802413D0, (void*)fn_801006D0},
        {lbl_80240328, (void*)fn_8010037C},
        {lbl_80240918, (void*)fn_800FE920},
        {lbl_80240928, (void*)fn_800FEA88},
        {lbl_80240920, (void*)fn_800FE98C},
        {lbl_80240A58, (void*)fn_800FFCD0},
        {lbl_80240A50, (void*)fn_800FDEA8},
        {lbl_8023F718, (void*)fn_800FFCA0},
        {lbl_8023F1F0, (void*)fn_800FFC70},
        {lbl_80240938, (void*)fn_800FE834},
        {lbl_802409C0, (void*)fn_800FDD9C},
        {lbl_802409B8, (void*)fn_800FDE10},
        {lbl_80240950, (void*)fn_800FFB58},
        {lbl_80240948, (void*)fn_800FFAA4},
        {lbl_80240940, (void*)fn_800FF880},
        {lbl_802408A8, (void*)fn_800FF100},
        {lbl_80240E60, (void*)fn_800FFEC4},
        {lbl_80241BE0, (void*)fn_800FF514},
        {lbl_80241B88, (void*)fn_80100264},
        {lbl_8023ECA8, (void*)fn_80100574},
        {lbl_80240A90, (void*)fn_800FED3C},
        {lbl_8023EBE8, (void*)fn_800FEF38},
        {lbl_802422C8, (void*)fn_800FF834},
        {lbl_8023EC88, (void*)fn_800FEBA0},
        {lbl_802420A0, (void*)fn_800FDCE0},
        {lbl_80242140, (void*)fn_800FFF84},
        {lbl_80242130, (void*)fn_8010013C},
        {lbl_8023F840, (void*)fn_800FF9F4},
        {lbl_80240970, (void*)fn_8010044C},
        {lbl_80242108, (void*)fn_80100758},
    };
    for (igS32 i = 0; i < 34; i++) {
        if (table[i].meta && fn_8005695C(meta, table[i].meta)) {
            fn_801361E0(self, meta, table[i].fn);
            break;
        }
    }
}

extern "C" void fn_800FCDF0(void* self, igU8 flag) {
    fn_80135F80(self, flag);
    if (flag)
        return;

    igU8* s = (igU8*)self;
    igObject* p = lbl_8023F720;
    if (p)
        p->addRef();
    igObject** slot = (igObject**)(s + 0x1C);
    if (*slot)
        (*slot)->release();
    *slot = p;

    void* obj = *(void**)(s + 0xE8);
    ((void (*)(void*, igS32))(*(void***)obj)[0x74 / 4])(obj, 0);
    *(igU8*)(*(igU8**)(s + 0xEC) + 0xC) = 1;
}

extern "C" void fn_800FCE9C() {
    lbl_8023F720 = fn_80123B38(fn_8004E1C0());
    fn_80088048();
    fn_80098398();
    fn_800939EC();
    fn_8009BFC0();
    fn_8009A4C4();
    fn_8009CD14();
    fn_8009C934();
}
