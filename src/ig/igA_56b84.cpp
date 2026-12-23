// Engine unit .text 0x80056B84..0x80056D64: field-list rebuild and class
// registration of a meta object. fn_80056B84 drops the entries a parent no
// longer has and resets the list; fn_80056CA8 registers the class and walks
// the child tree handing the registration to every node.
#include "ig/ig_meta_class.h"

extern "C" {
void fn_80046258(igMetaList* list, igS32 count);
void fn_80045F98(igMetaList* list, igS32 count);
igS32 fn_8004B34C(void* p);
void fn_80054E54(igMetaObject* meta);
igS32 fn_80046340(igMetaList* list, igMetaObject* meta);
void fn_80046154(igMetaList* list, igS32 index, igMetaObject* meta);
igS32 fn_80056A68(void* self);
void* fn_800569BC(void* self, igS32 target);
}

// The meta object members this unit touches beyond igMetaObject.
struct MetaEx {
    igU8 _00[0x28];
    igMetaList* _28;    // field list
    igU8 _2C[8];
    void* _34;          // child list (refcounted)
    igMetaObject* _38;  // parent class meta
};

extern "C" void fn_80056B84(MetaEx* self) {
    igMetaObject* parent = self->_38;
    if (parent) {
        fn_80046258(self->_28, fn_80056B18(parent));
        igS32 i = fn_80056B18(parent) - 1;
        igS32 off = i * 4;
        while (i >= 0) {
            igObject* own = (igObject*)*(void**)((char*)self->_28->_data + off);
            igObject* other = (igObject*)*(void**)((char*)parent->_fields->_data + off);
            if (own != other)
                own->release();
            i--;
            off -= 4;
        }
    } else {
        fn_80046258(self->_28, 0);
    }

    igMetaList* list = self->_28;
    igS32 count = list->_data ? (igS32)(fn_8004B34C(list->_data) >> 2) : 0;
    if (count <= 0)
        fn_80045F98(list, 0);
    list->_count = 0;

    igObject* child = (igObject*)self->_34;
    if (child)
        child->release();
}

extern "C" void fn_80056CA8(MetaEx* self, igMetaObject* meta) {
    *(igU32*)((char*)self + 0x24) &= ~4u;   // the class, not the new field
    *(igU8*)((char*)meta + 0x25) = 1;
    *(void**)((char*)meta + 0x18) = self;
    fn_80054E54(meta);

    igS32 registered = fn_80046340(self->_28, meta);
    igS32 count = fn_80056A68(self);
    for (igS32 i = 1; i < count; i++) {
        MetaEx* node = (MetaEx*)fn_800569BC(self, i);
        *(igU32*)((char*)node + 0x24) &= ~4u;
        fn_80046154(node->_28, registered, meta);
    }
    meta->addRef();
}
