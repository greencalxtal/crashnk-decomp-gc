#ifndef IG_LIST_H
#define IG_LIST_H

/* ============================================================================
 * include/ig/ig_list.h - igDataList and the object-list classes layered on it.
 * [GC] sizes and vtable chains come from the inline constructors of the
 * `new` blocks in src/ig/. Classes without a meta of their own (template
 * instances) are named after their vtable address: igTList_<addr>.
 * ========================================================================== */

#include "ig/ig_object.h"

/* [GC] 0x14 bytes: count (+8), capacity (+0xC), data pointer (+0x10) after the igObject header. */
class igDataList : public igObject {
public:
    igDataList() {}
    virtual igMetaObject* getMeta();
    igS32  _count;
    igS32  _capacity;
    void** _data;
};

class igTList_801F1880 : public igDataList {
public:
    igTList_801F1880() {}
    virtual igMetaObject* getMeta();
};

class igObjectList : public igTList_801F1880 {
public:
    igObjectList() {}
    virtual igMetaObject* getMeta();
};

class igNonRefCountedObjectList : public igTList_801F1880 {
public:
    igNonRefCountedObjectList() {}
    virtual igMetaObject* getMeta();
};

class igTList_801FA6F4 : public igObjectList {
public:
    igTList_801FA6F4() {}
    virtual igMetaObject* getMeta();
};

class igNamedObjectList : public igTList_801FA6F4 {
public:
    igNamedObjectList() {}
    virtual igMetaObject* getMeta();
    static igMetaObject* _Meta;
};

#endif /* IG_LIST_H */
