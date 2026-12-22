// Engine unit .text 0x800F4FD4..0x800F53D4 (three functions):
//   fn_800F4FD4  field initialiser of the class registered by
//                igMeta_800F4E6C.cpp (its fieldInit hook, no arguments).
//   fn_800F5094  owner tear-down step: walks four pointer arrays of the owner
//                and forwards each element to a helper (arg0 = owner,
//                arg1 = context), returning the value of the first helper.
//   fn_800F51F4  create-and-destroy of a temporary 0x20-byte instance, the
//                default-value creator of the class in igMeta_800F53FC.cpp.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag);
void __ct__8igObjectFv(void* object);
void __dl__8igObjectFPv(void* object);
extern igMetaObject* lbl_8023EBC0;
extern void* lbl_8023E6E8;
extern char lbl_80215330[];
extern char lbl_80215448[];
extern char __vt__13igNamedObject[];
extern void* lbl_801FC674;
void* fn_800575B0(void* arg);
void fn_800FD8AC(void* self, void* key, void* value);
void* fn_800FD9FC(void* self, void* key);
void* fn_80128EF8(void* a, void* b);
igS32 fn_80136080(void* self, void* value);
}

/* ---------------------------------------------------------------- fn_800F4FD4

   Writes the default-value pointer of the field at index `idx` of the class
   meta object (lbl_8023EBC0): the lazily created value lbl_8023E6E8 goes to
   +0x38 of the field, then fn_80056738 installs the three field-name tables
   of lbl_80215330 (+0x30, +0x34, +0x38) at the same index. */
extern "C" void fn_800F4FD4() {
    igMetaObject* meta = lbl_8023EBC0;
    char* base = lbl_80215330;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 1);

    igMetaField* field = fn_80056674(meta, idx);
    if (lbl_8023E6E8 == 0)
        lbl_8023E6E8 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)field + 0x38) = lbl_8023E6E8;

    fn_80056738(meta, base + 0x30, base + 0x34, base + 0x38, idx);
}

/* ---------------------------------------------------------------- fn_800F5094 */

/* Array of pointers: count at +8, element pointers at +0x10. */
struct PtrArray {
    igU8   _00[8];
    igS32  _08;
    igU8   _0C[4];
    void** _10;
};

/* Element of the first array: the key is read at +8. */
struct KeyedEntry {
    igU8  _00[8];
    void* _08;
};

/* The owner handed in as arg0. */
struct Owner094 {
    igU8        _00[0x0C];
    void*       _0C;
    PtrArray*   _10;
    PtrArray*   _14;
    PtrArray*   _18;
    PtrArray*   _1C;
};

extern "C" void* fn_800F5094(void* arg0, void* arg1) {
    Owner094* self = (Owner094*)arg0;
    igS32 count = self->_18->_08;
    void* result = 0;
    igS32 i;

    /* first loop: _18 gives the key (default when null), _1C gives the value */
    for (i = 0; i < count; i++) {
        void** keys = self->_18->_10;
        void** values = self->_1C->_10;
        KeyedEntry* entry = (KeyedEntry*)keys[i];
        void* value = values[i];
        void* key = entry->_08;
        if (key == 0)
            key = lbl_801FC674;
        fn_800FD8AC(arg1, key, value);
    }

    if (self->_0C != 0)
        result = fn_80128EF8(self->_0C, arg1);

    /* second loop: _10 elements go through fn_80128EF8 */
    for (i = 0; i < self->_10->_08; i++)
        fn_80128EF8(self->_10->_10[i], arg1);

    /* third loop: _14 elements go through fn_80136080 */
    for (i = 0; i < self->_14->_08; i++)
        fn_80136080(arg1, self->_14->_10[i]);

    /* fourth loop: the _18 keys again, through fn_800FD9FC */
    for (i = 0; i < count; i++) {
        void* key = ((KeyedEntry*)self->_18->_10[i])->_08;
        if (key == 0)
            key = lbl_801FC674;
        fn_800FD9FC(arg1, key);
    }

    return result;
}

/* ---------------------------------------------------------------- fn_800F51F4

   Temporary instance of the 0x20-byte class (vtable lbl_80215448, base
   vtable __vt__13igNamedObject): built with the igObject constructor, the
   value at +0x390 of the engine context is read through it, then the
   instance is torn down (members in reverse order, the string reference
   at +8 last) and freed. The layout follows igA_8009E934.cpp. */

struct TempMembers {
    igU8               _00[8];  /* vtable and reference count of igObject */
    igStringRef        _08;     /* base class member */
    igRef<igObject>    _0C;
    igRef<igObject>    _10;
    igRef<igObject>    _14;
    igRef<igObject>    _18;
    igRef<igObject>    _1C;
};

extern "C" void* fn_800F51F4() {
    TempMembers* obj = (TempMembers*)__nw__8igObjectFUlP12igMemoryPool(0x20, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = (void*)__vt__13igNamedObject;
        obj->_08._p = 0;
        *(void**)obj = (void*)lbl_80215448;
        obj->_0C._p = 0;
        obj->_10._p = 0;
        obj->_14._p = 0;
        obj->_18._p = 0;
        obj->_1C._p = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = (void*)lbl_80215448;
        obj->_1C.~igRef<igObject>();
        obj->_18.~igRef<igObject>();
        obj->_14.~igRef<igObject>();
        obj->_10.~igRef<igObject>();
        obj->_0C.~igRef<igObject>();
        if (obj) {
            *(void**)obj = (void*)__vt__13igNamedObject;
            char* p = obj->_08._p;
            if (p) {
                igStringHeader* h = (igStringHeader*)(p - 8);
                if (--h->count == 0)
                    fn_8006BD54(h->block, h);
            }
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
