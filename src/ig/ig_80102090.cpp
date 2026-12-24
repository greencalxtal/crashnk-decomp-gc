// Engine unit .text 0x80102090..0x80103290: the traversal class that extends
// igCommonTraversal (lists at +0x1D8..+0x1F8): node-type dispatch table,
// per-type handlers and the helpers that push a node's transform, geometry
// and reference entries (8 functions). The slot manager at +0x34 is the one
// of igMeta_800F61A8.cpp.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_meta_object.h"

struct Meta {
    igU8 _00[8];
    igS32 _08;
};

struct Arr {
    igU8 _00[8];
    igS32 _08;
    igS32 _0C;
    void** _10;
};

struct Entry {
    igU8 _00[8];
    igS32 _08;
    igS32 _0C;
    void** _10;
    void* _14;
    igS32 _18;
};

struct Mgr {
    igU8 _00[0x10];
    Arr* _10;
    igU8 _14[0x44 - 0x14];
    igS32* _44;
};

struct Pool {
    igU8 _00[8];
    igS32 _08;
    igU8 _0C[4];
    void** _10;
    igS32 _14;
};

/* Axis-aligned box object. */
struct Box : igObject {
    igF32 min[3]; // 0x08
    igF32 max[3]; // 0x14
};

/* Reference entry created by fn_8010361C. */
struct Ref : igObject {
    igS32 _08;
    igObject* _0C;
    igS32 _10;
    void* _14;
    void* _18;
    igU8 _1C;
    igU8 _1D;
    igU8 _1E[2];
    igS32 _20;
};

/* Vtable slots are 8 + 4n; igObject ends at +0x4C. */
struct Geom : igObject {
    virtual void v50();
    virtual void v54();
    virtual void v58(igS16 index);
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74(void* matrix);
};

struct Bounded : igObject {
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C(igF32* min, igF32* max);
};

/* Value of a slot entry: the object's +0x5C takes (object, data, manager). */
struct Value5C : igObject {
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C(void* object, void** data, Mgr* mgr);
};

struct Node : igObject {
    char* _08;
    igU8 _0C[0x20 - 0x0C];
    igU8 _20[0x60 - 0x20]; // local matrix
    igS32 _60;
    igObject* _64;
    igObject* _68;
    igU8 _6C[0xAC - 0x6C];
    void* _AC;
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90(unsigned long long value);
};

struct Host : igObject {
    void* _08;
    igU8 _0C[4];
    unsigned long long _10;
    igU8 _18;
    igU8 _19[0x34 - 0x19];
    Mgr* _34;
    igU8 _38[4];
    igObject* _3C;
    igU8 _40[4];
    void* _44;
    igU8 _48[8];
    Pool* _50;
    igU8 _54[0x64 - 0x54];
    igU8 _64[0xF8 - 0x64];
    Arr* _F8;
    igU8 _FC[0x1D8 - 0xFC];
    Arr* _1D8;
    Arr* _1DC;
    Arr* _1E0;
    igU8 _1E4[0x1E8 - 0x1E4];
    Box* _1E8;
    Arr* _1EC;
    igU8 _1F0[0x1FC - 0x1F0];
    igS32 _1FC;
    igS32 _200;
    igS32 _204;
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual unsigned long long v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74(unsigned long long value);
    virtual void v78();
};

/* Second argument of the box handler. */
struct Group {
    igU8 _00[0x14];
    igU32 _14;
    igU8 _18[0x20 - 0x18];
    Arr* _20;
    igU8 _24;
};

struct Value0C {
    igU8 _00[0x0C];
    igU8 _0C;
};

extern "C" {
extern igMetaObject* lbl_80241380;
extern igMetaObject* lbl_8023FE70;
extern igMetaObject* lbl_80240328;
extern igMetaObject* lbl_80240A58;
extern igMetaObject* lbl_8023F718;
extern igMetaObject* lbl_8023F1F0;
extern igMetaObject* lbl_80240E60;
extern igMetaObject* lbl_80241BE0;
extern igMetaObject* lbl_802408A8;
extern igMetaObject* lbl_80240938;
extern igMetaObject* lbl_802422C8;
extern igMetaObject* lbl_8023F840;
extern igMetaObject* lbl_80240970;
extern igMetaObject* lbl_8023ECA8;
extern igMetaObject* lbl_8023E1C8;
extern igMetaObject* lbl_802413D0;
extern Meta* lbl_80239358;
extern Meta* lbl_80239590;
extern Meta* lbl_802397B0;
extern Meta* lbl_802397B4; /* field: transform inside a geometry object */
extern Meta* lbl_802397C0;
extern Meta* lbl_802397E0;
extern Meta* lbl_8024093C; /* field offset inside a node */
extern igU8 lbl_802399F0[];
extern igF32 lbl_801E7B80; /* +1e20 */
extern igF32 lbl_801E7B84; /* -1e20 */

void fn_800282F4(void* array, igS32 count, igS32 elementSize);
bool fn_8005695C(void* self, igMetaObject* meta);
igU8 fn_8005A5AC(void* obj, igMetaObject* meta);
void* fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, void* value);
void fn_8006A5D0(void* handle, const char* name);
Geom* fn_800936D8();
Geom* fn_80093924(void* pool);
void fn_8009BEF8();
Box* fn_800A22E0(void* pool);
void fn_800A66FC(void* matrix);
void fn_800A67F4(void* out, void* a, void* b);
void fn_800F77D4(Mgr* mgr, void* elem);
void fn_800F787C(Mgr* mgr, void* elem);
void fn_800F791C(Mgr* mgr, Meta* meta);
void fn_800F79B4(Mgr* mgr, Meta* meta, igS32 offset);
void fn_800FCB18(void* self, void* meta);
void fn_800FD04C(void* self, void* matrix);
void fn_800FD4C4(void* self);
void fn_8012973C(void* a, void* b);
void fn_8012AF7C(void* a, void* b, void* c);
void fn_8012E2EC(void* pool, void* callback);
void fn_8013614C(void* self, void* arg);
void fn_80136150(void* self, void* arg);
void* fn_801361E0(void* list, void* object, void* handler);
igS32 fn_801362B8(void* host, void* node);
Ref* fn_8010361C(void* pool);

void fn_80103290();
void fn_801032A0();
void fn_801032B0();
void fn_801032C0();
void fn_801032D0();
void fn_801032E0();
void fn_801032F0();
void fn_80103300();
void fn_80103358();
void fn_8010344C();
void fn_80103584();
void fn_801035FC();
void fn_80103604();

void* fn_80102684(Node* node, Host* host);
igS32 fn_80102B2C(void* matrix, Node* node, Host* host);
igS32 fn_80102BB8(Host* host, Node* node);
igS32 fn_80102CAC(Host* host, Group* group);
igS32 fn_80102638(Host* host, Node* node);
}

#pragma auto_inline off

/* Holds the reference a create function returns and drops it at scope end. */
template <class T>
struct Holder {
    T* p;
    Holder(T* object) : p(object) {}
    ~Holder() {
        if (p)
            p->release();
    }
};

#define mgrEntry(mgr, meta) ((Entry*)(mgr)->_10->_10[(mgr)->_44[(meta)->_08]])

static inline bool isEmpty(Entry* entry) {
    return entry->_08 == 0;
}

static inline void* valueAt(Entry* entry, igS32 index) {
    return entry->_10[index];
}

static inline void* lastValue(Entry* entry) {
    if (isEmpty(entry))
        return 0;
    return valueAt(entry, entry->_08 - 1);
}

static inline void append(Arr* list, void* value) {
    igS32 count = list->_08;
    if (count < list->_0C)
        list->_08 = count + 1;
    else
        fn_800282F4(list, count + 1, 4);
    list->_10[count] = value;
}

static inline igS32 indexOf(Arr* list, void* const& value) {
    for (igS32 i = 0; i < list->_08; i++) {
        if (list->_10[i] == value)
            return i;
    }
    return -1;
}

static inline void assign(igObject** slot, igObject* object) {
    if (object)
        object->addRef();
    if (*slot)
        (*slot)->release();
    *slot = object;
}

/* Registers the handler of the node type `meta` in the dispatch table. */
extern "C" void fn_80102090(void* self, igMetaObject* meta) {
    fn_800FCB18(self, meta);
    if (fn_8005695C(meta, lbl_80241380))
        fn_801361E0(self, meta, (void*)fn_80103290);
    else if (fn_8005695C(meta, lbl_8023FE70))
        fn_801361E0(self, meta, (void*)fn_801032A0);
    else if (fn_8005695C(meta, lbl_80240328))
        fn_801361E0(self, meta, (void*)fn_80103300);
    else if (fn_8005695C(meta, lbl_80240A58))
        fn_801361E0(self, meta, (void*)fn_801032B0);
    else if (fn_8005695C(meta, lbl_8023F718))
        fn_801361E0(self, meta, (void*)fn_801032C0);
    else if (fn_8005695C(meta, lbl_8023F1F0))
        fn_801361E0(self, meta, (void*)fn_801032D0);
    else if (fn_8005695C(meta, lbl_80240E60))
        fn_801361E0(self, meta, (void*)fn_801032E0);
    else if (fn_8005695C(meta, lbl_80241BE0))
        fn_801361E0(self, meta, (void*)fn_801032F0);
    else if (fn_8005695C(meta, lbl_802408A8))
        fn_801361E0(self, meta, (void*)fn_80102CAC);
    else if (fn_8005695C(meta, lbl_80240938))
        fn_801361E0(self, meta, (void*)fn_80102BB8);
    else if (fn_8005695C(meta, lbl_802422C8))
        fn_801361E0(self, meta, (void*)fn_80102638);
    else if (fn_8005695C(meta, lbl_8023F840))
        fn_801361E0(self, meta, (void*)fn_80103584);
    else if (fn_8005695C(meta, lbl_80240970))
        fn_801361E0(self, meta, (void*)fn_80103358);
    else if (fn_8005695C(meta, lbl_8023ECA8))
        fn_801361E0(self, meta, (void*)fn_8010344C);
    else if (fn_8005695C(meta, lbl_8023E1C8))
        fn_801361E0(self, meta, (void*)fn_801035FC);
    else if (fn_8005695C(meta, lbl_802413D0))
        fn_801361E0(self, meta, (void*)fn_80103604);
}

extern "C" void fn_80102404(Host* self, void* arg) {
    if (self->_3C) {
        Mgr* mgr = self->_34;
        Value5C* value = (Value5C*)mgrEntry(mgr, lbl_80239358)->_14;
        value->v5C(self->_3C, mgr->_10->_10, mgr);
    }
    {
        Holder<Geom> geom(fn_80093924(fn_8005A8B4(self)));
        Holder<Ref> ref(fn_8010361C(fn_8005A8B4(self)));
        assign(&ref.p->_0C, 0);
        ref.p->_08 = -1;
        ref.p->_20 = 0;
        self->_204 = 1;

        igMatrix44f m;
        fn_800A66FC(&m);
        fn_800FD04C(self, &m);
        geom.p->v74(self->_64);
        fn_8005B9F8(self->_1D8, geom.p);
        fn_8005B9F8(self->_1DC, ref.p);
        fn_800F77D4(self->_34, geom.p);
    }
    if (self->_18) {
        self->v74(self->_10);
    }
    fn_8013614C(self, arg);
}

extern "C" void fn_801025C8(Host* self, void* arg) {
    fn_800FD4C4(self);
    fn_8012973C(self->_44, self->_34);
    if (self->_18)
        self->v78();
    fn_80136150(self, arg);
}

extern "C" igS32 fn_80102638(Host* host, Node* node) {
    void* matrix = fn_80102684(node, host);
    return fn_80102B2C(matrix, node, host);
}

/* Pushes the node's geometry object and returns its transform. */
extern "C" void* fn_80102684(Node* node, Host* host) {
    node->v90(host->v5C());
    igS32 k = node->_60;
    igU8* transform = 0;
    Mgr* mgr = host->_34;
    if (k == 0) {
        void* source = lastValue(mgrEntry(mgr, lbl_80239590));
        Geom* geom = fn_80093924(0);
        Ref* ref = fn_8010361C(0);
        append(host->_1EC, node);
        if (node->_08)
            fn_8006A5D0(ref->_18, node->_08);
        assign(&ref->_0C, node->_68);
        if (!ref->_0C)
            geom->v74(node->_20);
        ref->_08 = indexOf(host->_1D8, source);
        ref->_20 = host->_204;
        host->_204++;
        if (fn_8005A5AC(node, lbl_80240938)) {
            if (host->_1FC == 1)
                ref->_1D = 1;
            ref->_14 = (igU8*)node + lbl_8024093C->_08;
            ref->_10 = host->_1E0->_08;
            append(host->_1E0, node->_AC);
        }
        fn_8005B9F8(host->_1D8, geom);
        fn_8005B9F8(host->_1DC, ref);
        geom->release();
        ref->release();
        fn_800F77D4(mgr, geom);
        assign(&node->_64, geom);
        return (igU8*)geom + 0x0C;
    }

    Entry* entry = (Entry*)mgr->_10->_10[k - 1 + mgr->_44[lbl_802397B0->_08]];
    igU8* source = (igU8*)lastValue(entry);
    if (source)
        transform = source + lbl_802397B4->_08;
    Pool* pool = host->_50;
    if (pool->_14 >= pool->_08)
        fn_8012E2EC(pool, (void*)fn_8009BEF8);
    Geom* geom = (Geom*)pool->_10[pool->_14++];
    geom->v58(k - 1);
    if (transform)
        fn_800A67F4((igU8*)geom + lbl_802397B4->_08, node->_20, transform);
    else
        geom->v74(node->_20);
    fn_800F77D4(mgr, geom);
    assign(&node->_64, geom);
    return (igU8*)geom + lbl_802397B4->_08;
}

/* Visits the node's children and pops what fn_80102684 pushed. */
extern "C" igS32 fn_80102B2C(void* matrix, Node* node, Host* host) {
    igS32 k = node->_60;
    Mgr* mgr = host->_34;
    igS32 result = fn_801362B8(host, node);
    if (k == 0)
        fn_800F791C(mgr, lbl_80239590);
    else
        fn_800F79B4(mgr, lbl_802397B0, k - 1);
    if (result == 2)
        return 2;
    return 0;
}

extern "C" igS32 fn_80102BB8(Host* host, Node* node) {
    host->_1FC++;
    if (host->_1FC == 1) {
        void* source = lastValue(mgrEntry(host->_34, lbl_80239590));
        host->_200 = indexOf(host->_1D8, source);
    }
    igS32 result = fn_80102638(host, node);
    host->_1FC--;
    return result;
}

static inline void* entryValue(Entry* entry) {
    if (entry->_18 >= 0)
        return entry->_10[entry->_18];
    if (entry->_08 != 0)
        return entry->_10[entry->_08 - 1];
    return entry->_14;
}

/* Merges the bounds of the group's members into the box at +0x1E8, then
 * pushes a geometry object and reference for the group. */
extern "C" igS32 fn_80102CAC(Host* host, Group* group) {
    if (group->_24 == 0)
        return 0;

    igF32 lo[3];
    igF32 hi[3];
    igF32 minZ = lbl_801E7B80;
    igF32 maxZ = lbl_801E7B84;
    igF32 minY = minZ;
    igF32 minX = minZ;
    igF32 maxY = maxZ;
    igF32 maxX = maxZ;
    bool found = false;
    igS32 count = group->_20->_08;
    for (igS32 i = 0; i < count; i++) {
        Bounded* member = (Bounded*)group->_20->_10[i];
        member->v7C(lo, hi);
        if (lo[0] < minX)
            minX = lo[0];
        if (hi[0] > maxX)
            maxX = hi[0];
        if (lo[1] < minY)
            minY = lo[1];
        if (hi[1] > maxY)
            maxY = hi[1];
        if (lo[2] < minZ)
            minZ = lo[2];
        if (hi[2] > maxZ)
            maxZ = hi[2];
        found = true;
    }
    if (found) {
        Box* box = host->_1E8;
        if (!box) {
            Box* created = fn_800A22E0(0);
            if (created)
                created->addRef();
            if (host->_1E8)
                host->_1E8->release();
            host->_1E8 = created;
            box = host->_1E8;
            box->min[0] = minX;
            box->min[1] = minY;
            box->min[2] = minZ;
            box = host->_1E8;
            box->max[0] = maxX;
            box->max[1] = maxY;
            box->max[2] = maxZ;
            created->release();
        } else {
            igF32 x0 = box->min[0];
            igF32 y0 = box->min[1];
            igF32 z0 = box->min[2];
            igF32 x1 = box->max[0];
            igF32 y1 = box->max[1];
            igF32 z1 = box->max[2];
            if (minX < x0)
                x0 = minX;
            if (maxX > x1)
                x1 = maxX;
            if (minY < y0)
                y0 = minY;
            if (maxY > y1)
                y1 = maxY;
            if (minZ < z0)
                z0 = minZ;
            if (maxZ > z1)
                z1 = maxZ;
            box->min[0] = x0;
            box->min[1] = y0;
            box->min[2] = z0;
            box = host->_1E8;
            box->max[0] = x1;
            box->max[1] = y1;
            box->max[2] = z1;
        }
    }
    if (group->_14 & 0x20)
        return 0;

    Meta* meta = lbl_802397C0;
    void* source = 0;
    igU8 pushed = 0;
    Mgr* mgr = host->_34;
    Entry* entry = mgrEntry(mgr, meta);
    igU8 has = entry->_08 != 0;
    if (has) {
        Holder<Ref> ref(fn_8010361C(0));
        assign(&ref.p->_0C, 0);
        ref.p->_08 = -2;
        ref.p->_20 = -1;
        ref.p->_1C = 0;
        Geom* geom = fn_800936D8();
        fn_8005B9F8(host->_1D8, geom);
        fn_8005B9F8(host->_1DC, ref.p);
        fn_800F77D4(host->_34, geom);
        source = lastValue(mgrEntry(host->_34, meta));
        fn_800F77D4(host->_34, source);
    } else {
        Value0C* value = (Value0C*)entryValue(mgrEntry(mgr, lbl_802397E0));
        if (value->_0C != 0) {
            Arr* list = host->_F8;
            void* item = list->_08 > 0 ? list->_10[list->_08 - 1] : 0;
            if (item) {
                Holder<Geom> geom(fn_80093924(0));
                Holder<Ref> ref(fn_8010361C(0));
                assign(&ref.p->_0C, 0);
                ref.p->_08 = 0;
                ref.p->_20 = -1;
                ref.p->_1C = 0;
                geom.p->v74(lbl_802399F0);
                fn_8005B9F8(host->_1D8, geom.p);
                fn_8005B9F8(host->_1DC, ref.p);
                fn_800F77D4(host->_34, geom.p);
                pushed = 1;
            }
        }
    }
    fn_8012AF7C(host->_44, group, host->_34);
    if (has) {
        fn_800F787C(host->_34, source);
        fn_800F791C(host->_34, lbl_80239590);
    } else if (pushed) {
        fn_800F791C(host->_34, lbl_80239590);
    }
    return 0;
}
