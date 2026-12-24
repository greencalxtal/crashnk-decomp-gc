// Engine unit .text 0x80111284..0x80111D90: meta registration of a list-owning
// attribute class and its methods (visibility flags, traversal, counting).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct Ref : igRef<igObject> {};

struct Field {
    igU8 _00[8];
    igS32 offset;   // 0x08
    igU8 _0C[0x26 - 0xC];
    igU8 _26;
    igU8 _27[0x34 - 0x27];
    igU8 _34;
    igU8 _35[3];
    void* _38;
};

struct Attr {
    igU8 _00[0xC];
    void* _0C;
    igU8 _10[4];
    igU32 flags;    // 0x14
};

struct Item {
    void* vt;       // 0x00
    igU8 _04[8];
    Attr* attr;     // 0x0C (also read as an object with a count at +0xC)
    igU8 _10[4];
    igS32 type;     // 0x14
    igS32 count;    // 0x18
};

struct List {
    igU8 _00[8];
    igS32 count;    // 0x08
    igU8 _0C[4];
    Item** data;    // 0x10
};

struct Self {
    igU8 _00[0x14];
    igU32 flags;    // 0x14
    igU8 _18[8];
    List* list;     // 0x20
};

struct Target {
    igU8 _00[0x18];
    igS32 _18;
};

extern "C" {
extern char lbl_802184C8[];
extern char lbl_80218620[];
extern void* lbl_802333A8;
extern igMetaObject* lbl_80239300;
extern void* lbl_80239488;
extern void* lbl_80239490;
extern igMetaObject* lbl_802394C0;
extern igMetaObject* lbl_802395A8;
extern void* lbl_80239640;
extern void* lbl_80239688;
extern void* lbl_802396C8;
extern void* lbl_80239708;
extern igMetaObject* lbl_80240880;
extern Field* lbl_802408A0;
extern void* lbl_802408A8;
void* fn_8004679C(void* memory);
void* fn_800468DC(void* pool, const char* text);
void* fn_80046988(igS32 size);
void* fn_8004E1C0();
void fn_80054CEC(void* obj, void** name);
Field* fn_80056674(igMetaObject* meta, igS32 index);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 n);
void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 idx);
igS32 fn_80056B18(igMetaObject* meta);
void fn_80056D64(void* self, void* object);
void* fn_800575B0(void* p);
igU8 fn_8005A5AC(void* obj, void* meta);
Field* fn_8005DC80(void* p);
void fn_800710F8(void* field, igS32 value);
void fn_80090CD8();
void* fn_800D9D18(void* attrs, igS32 type, igS32 index);
igStringHeader* fn_800FA804(void* ref);
Ref fn_800FAA94(void* geometry);
void fn_80112D54(void* self);
igMetaObject* fn_8010C534();
}

/* Calls the virtual at byte offset `off` of a retail vtable. */
#define VFN(obj, off, type) ((type)((*(void***)(obj))[(off) / 4]))

#define REF_FIELD(n, slot)                                   \
    field = fn_80056674(meta, n);                            \
    if (!slot)                                               \
        slot = fn_800575B0(lbl_802329D0->_34);               \
    field->_38 = slot;                                       \
    field->_26 = 0

extern "C" void fn_80111284() {
    char* base = lbl_802184C8;
    igMetaObject* meta = lbl_80240880;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x34, 6);
    Field* field = fn_80056674(meta, n);
    if (!lbl_80239300)
        lbl_80239300 = (igMetaObject*)fn_800575B0(lbl_802329D0->_34);
    field->_38 = lbl_80239300;
    field->_26 = 0;
    field = fn_80056674(meta, n + 1);
    fn_800710F8(field, 0xFF);
    field->_26 = 0;
    REF_FIELD(n + 2, lbl_80239688);
    REF_FIELD(n + 3, lbl_802396C8);
    REF_FIELD(n + 4, lbl_80239708);
    field = fn_80056674(meta, n + 5);
    field->_26 = 0;
    fn_80056738(meta, base + 0xC0, base + 0xD8, base + 0xF0, n);
    *(void**)((char*)lbl_80240880 + 0x40) = (void*)fn_8010C534;
}

extern "C" void fn_80111498() {
    if (lbl_802408A0)
        return;
    Field* field = fn_8005DC80(fn_8004E1C0());
    lbl_802408A0 = field;
    void* name = 0;
    if (lbl_80218620) {
        if (!lbl_802333A8) {
            void* pool = fn_80046988(0x10);
            if (pool)
                pool = fn_8004679C(pool);
            lbl_802333A8 = pool;
        }
        name = fn_800468DC(lbl_802333A8, lbl_80218620);
    }
    fn_80054CEC(field, &name);
    if (name) {
        igStringHeader* h = (igStringHeader*)((char*)name - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
    field->_34 = 1;
    field->_26 = 0;
    if (!lbl_802394C0 || !(*(igU32*)((char*)lbl_802394C0 + 0x24) & 4))
        fn_80090CD8();
    field->_38 = lbl_802394C0;
    fn_80056D64(lbl_802408A8, field);
    if (field)
        ((igObject*)field)->release();
}

/* True when the attribute of `item` has a non-zero nibble 4..7. */
static inline bool attrNibble(Item* item) {
    Attr* a = item->attr;
    igU32* v = VFN(a, 0x58, igU32* (*)(void*))(a);
    return ((*v >> 4) & 0xF) != 0;
}

/* Sets the target's mode: 0 if any entry blends, else from the flags. */
static inline void update(Self* self, igU32 flags) {
    Target* target = *(Target**)((char*)self + lbl_802408A0->offset);
    igS32 count = self->list->count;
    bool found = false;
    for (igS32 i = 0; i < count; i++) {
        Item* item = self->list->data[i];
        if (fn_8005A5AC(item, lbl_80239490)) {
            if (attrNibble(item)) {
                found = true;
                break;
            }
        } else if (lbl_80239488 == VFN(item, 0x4C, void* (*)(void*))(item)) {
            void* attr;
            {
                Ref attrs = fn_800FAA94(item);
                attr = fn_800D9D18(attrs._p, 5, 0);
            }
            if (attr) {
                found = true;
                break;
            }
        } else if (!fn_8005A5AC(item, lbl_802395A8)) {
            fn_8005A5AC(item, lbl_80239640);
        }
    }
    if (found)
        target->_18 = 0;
    else if (flags & 8)
        target->_18 = 2;
    else if (flags & 4)
        target->_18 = 1;
    else
        target->_18 = 0;
}

extern "C" void fn_801115F0(Self* self) {
    fn_80112D54(self);
    update(self, self->flags);
}

extern "C" void fn_801117A4(Self* self, igU32 flags) {
    self->flags = flags;
    update(self, flags);
}

extern "C" void fn_80111958(Self* self, igU32 mask, igU8 set) {
    if (set)
        self->flags |= mask;
    else
        self->flags &= ~mask;
    update(self, self->flags);
}

extern "C" void fn_80111B2C(Self* self, void* arg) {
    List* list = self->list;
    igU32 count = list->count;
    for (igU32 i = 0; i < count; i++) {
        Item* item = list->data[i];
        if (item && fn_8005A5AC(item, lbl_80239490) && !attrNibble(item))
            VFN(item, 0x78, void (*)(void*, void*))(item, arg);
    }
}

extern "C" igS32 fn_80111BE4(Self* self) {
    List* list = self->list;
    igS32 total = 0;
    for (igU32 i = 0; i < (igU32)list->count; i++) {
        Item* item = list->data[i];
        if (item->type == 3)
            total += item->count;
        else if (item->type == 4)
            total += *(igS32*)((char*)item->attr + 0xC) - (item->count << 1);
    }
    return total;
}

extern "C" void fn_80111C4C(Self* self) {
    igU32 count = self->list->count;
    for (igU32 i = 0; i < count; i++) {
        Item* item = self->list->data[i];
        VFN(item, 0x64, void (*)(void*))(item);
    }
    void* target = *(void**)((char*)self + lbl_802408A0->offset);
    if (target)
        VFN(target, 0x64, void (*)(void*))(target);
}

extern "C" void fn_80111CE8(Self* self, igU32 mask, igU8 set) {
    igU32 count = self->list->count;
    for (igU32 i = 0; i < count; i++) {
        Item* item = self->list->data[i];
        if (item) {
            Attr* a = item->attr;
            if (a) {
                igU32 flags = a->flags;
                igU32 value = set ? (flags | mask) : (flags & ~(flags & ~mask));
                VFN(a, 0x5C, void (*)(void*, igU32))(a, value);
            }
        }
    }
}
