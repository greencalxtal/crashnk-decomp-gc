// Engine unit .text 0x80053F08..0x8005412C: initialises the meta object of a
// field class (igMetaField): registers the field tables, adds the creator of
// the object it references and the extra field entries, then the list pair.
#include "ig/ig_object.h"

extern "C" {
extern igU8 lbl_80233518[];  // class block: meta object at +0x98, names after
extern void* lbl_802335F8;    // igMetaField class meta
extern igU8 lbl_801F9C38[];   // registration tables

void fn_8001F2FC(void* field, igS32 value);
void fn_8002153C(void* creator, igS32 value);
void fn_80031D30(void* object, void* name);
void* fn_80031EB0(void*);
void fn_80045A94(void* field, igS32 value);
void* fn_8004E1C0();
void fn_80054B30(void* aux, void* table, void* name, igS32 size, void* meta);
void fn_800565F4(void* meta, igS32 index, void* object);
void* fn_80056674(void* meta, igS32 index, ...);
igU32 fn_80056688(void* meta, void* table);
void fn_800566BC(void* meta, void* table, igS32 count);
void fn_80056738(void* meta, void* names, void* slots, void* offsets,
                 igS32 first, void* value);
igS32 fn_80056B18(void* meta, void* table);
void* fn_8005A4DC(void* value, igS32 flag);
void fn_80055E9C();
}

// Container at meta+0x28: element array at +8, element count at +0xC.
struct List {
    igU8 _00[8];
    void** data;
    igS32 count;
};

struct Meta {
    igU8 _00[0x28];
    List* list;
};

// The meta field entries this initialiser writes.
struct Field {
    igU8 _00[0x28];
    igU8 _28;   // ready flag
    igU8 _29[0x38 - 0x29];
    void* _38;
    igU8 _3C;
};

// The object a creator is attached to.
struct Creator {
    igU8 _00[0x1C];
    void* _1C;  // name
};

// The field-sized object fn_80031EB0 returns.
struct Aux {
    igU8 _00[0x1C];
    void* _1C;  // name
    igU8 _20[0x34 - 0x20];
    void* _34;  // callback
};

static igS32 findIndex(Meta* meta, igU32 value) {
    List* list = meta->list;
    igS32 n = list->count;
    for (igS32 i = 0; i < n; i++)
        if ((igU32)list->data[i] == value)
            return i;
    return -1;
}

extern "C" void fn_80053F08() {
    Meta* meta = (Meta*)*(void**)(lbl_80233518 + 0x98);
    igS32 first = fn_80056B18(meta, lbl_801F9C38);
    fn_800566BC(meta, lbl_801F9C38 + 0x20, 7);

    igU32 value = fn_80056688(meta, lbl_801F9C38 + 0xF4);
    igS32 index = findIndex(meta, value);
    Creator* creator = (Creator*)fn_8005A4DC((void*)value, 1);
    fn_8002153C(creator, 2);
    creator->_1C = (void*)(lbl_80233518 + 0xA0);
    fn_800565F4(meta, index, creator);

    Field* field = (Field*)fn_80056674(meta, first + 1);
    field->_38 = lbl_802335F8;
    field->_3C = 0;
    field->_28 = 1;
    fn_8001F2FC(fn_80056674(meta, first + 2, 0, lbl_802335F8), 1);
    fn_8001F2FC(fn_80056674(meta, first + 3), 1);

    value = fn_80056688(meta, lbl_801F9C38 + 0x108);
    index = findIndex(meta, value);
    Aux* aux = (Aux*)fn_80031EB0(fn_8004E1C0());
    fn_80054B30(aux, lbl_801F9C38 + 0x108, lbl_80233518 + 0xB4, 0x24, meta);
    fn_80031D30(aux, lbl_801F9C38 + 0xF0);
    aux->_34 = (void*)fn_80055E9C;
    aux->_1C = (void*)(lbl_80233518 + 0xB4);
    fn_800565F4(meta, index, aux);

    fn_8001F2FC(fn_80056674(meta, first + 4), 1);
    fn_80045A94(fn_80056674(meta, first + 5), -1);
    field = (Field*)fn_80056674(meta, first + 6);
    field->_38 = lbl_802335F8;
    field->_28 = 1;
    fn_80056738(meta, lbl_801F9C38 + 0x9C, lbl_801F9C38 + 0xB8,
                lbl_801F9C38 + 0xD4, first, lbl_802335F8);
}
