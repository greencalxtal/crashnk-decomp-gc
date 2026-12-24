// Engine unit .text 0x800F61A8..0x800F79B4: the slot manager behind the
// "simpleLightManagementState" setting (18 functions). A manager owns two
// parallel lists of per-slot entries (+0x10/+0x14), pending-index lists
// (+0x18, and the swapping pair +0x1C/+0x20), a sorted key list with a
// parallel offset list (+0x24/+0x28), a deferred list (+0x2C), a wrapper
// pool (+0x40) and an offsets table (+0x44, grown to +0x48 entries) indexed
// by a slot reference's id fields. EQUIVALENT, not matching: the reference
// counting of the igRef temporaries in fn_800F65B4 and the binary searches
// are written with explicit helpers instead of the retail inlines.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_meta_object.h"
#include "ig/ig_vtable.h"

extern "C" {
void* fn_8004E1C0();
void fn_80058A38();
void fn_80058A3C(void* object);
void fn_80088048();
void fn_80091F80();
void fn_80091E38();
void fn_800282F4(void* array, igS32 count, igS32 elementSize);
void fn_800288A4(void* array, igS32 index);
void fn_800286D8(void* container, igS32 index, igS32 count, void** ref);
igS32 fn_80087A38(void* container, void** key);
igS32 fn_8005695C(void* self, void* target);
void* fn_8005A8B4(void* self);
void* fn_8005A728(void* self, void* old, igU32 bytes);
void fn_8005BAB8(void* list, igS32 newCount);
void fn_8005B9F8(void* list, void* value);
igU8 fn_800627B4(void* config, void* mode, const char* name, igS8* out, igS8 def, igU8 flag);
igS32 fn_80123A58(void* unused);
igS32 fn_80123AE8(void* object);
void fn_8012E2EC(void* pool, void* callback);

extern igContext* lbl_802329D0;
extern igMetaObject* lbl_802392B8;
extern igMetaObject* lbl_80239530;
extern igU8 lbl_802157C0;
extern char lbl_802157C4[];
}

/* Engine array object: count +8, capacity +0xC, elements +0x10. */
struct Array {
    void* _00;
    igU32 _04;
    igS32 _08;
    igS32 _0C;
    void** _10;
};

/* A per-slot entry: an Array over its values plus the edit state. The
 * +0x1C callback receives (last value, manager +0x30). */
struct Entry {
    void* _00;
    igU32 _04;
    igS32 _08;
    igS32 _0C;
    void** _10;
    void* _14;
    igS32 _18;
    void (*_1C)(void* value, void* context);
    igU8 _20;
    igU8 _21[3];
    void* _24;
    igU8 _28;
    igU8 _29[7];
    igU32 _30;
};

/* Wrapper stored in the +0x14 list and created by fn_800F7CBC. */
struct Wrapper {
    void* _00;
    igU32 _04;
    igU8 _08[8];
    igObject* _10;
    igObject* _14;
    igU8 _18[4];
    igS32 _1C;
    igU8 _20[4];
    igObject* _24;
};

/* Wrapper pool at manager +0x40: cursor +0x14 over the +0x10 slots. */
struct Pool {
    igU8 _00[8];
    igS32 _08;
    igU8 _0C[4];
    Wrapper** _10;
    igS32 _14;
};

/* Slot reference handed to most of these functions. Retail reads the id
 * word at +8 whole in fn_800F65B4/fn_800F791C and as two s16 halves
 * (+8/+0xA) in fn_800F6FB0/fn_800F72C8/fn_800F77D4/fn_800F787C. */
struct Ref {
    igU8 _00[8];
    union {
        igS32 word8;
        igS16 short8[2];
    } id;
    igU8 _0C[4];
    igObject* _10;
    igU8 _14;
    igU8 _15[0x1A - 0x15];
    igU8 _1A;
    igU8 _1B[0x3C - 0x1B];
    igU8 _3C;
};

struct Manager {
    igU8 _00[8];
    igU8 _08;
    igU8 _09[3];
    igS32 _0C;
    Array* _10;
    Array* _14;
    Array* _18;
    Array* _1C;
    Array* _20;
    Array* _24;
    Array* _28;
    Array* _2C;
    void* _30;
    igObject* _34;
    igObject* _38;
    igU8 _3C;
    igU8 _3D[3];
    Pool* _40;
    igS32* _44;
    igS32 _48;
};

extern "C" Array* lbl_8023EC00;
extern "C" Array* lbl_8023EC04;
extern "C" void fn_800F65B4(Manager* manager, Ref* ref);
extern "C" void fn_800F6B40(Manager* manager, Array* out);
extern "C" void fn_800F758C(Manager* manager);
extern "C" void fn_800F7BCC(Manager* manager, Entry* entry, igS32 index);
extern "C" Wrapper* fn_800F7CBC(void* pool);
extern "C" Array* fn_80025A9C(void* pool);
extern "C" Array* fn_800F8D2C(void* pool);

static void addRefObject(igObject* object) {
    if (object)
        object->_refCount++;
}

static void releaseObject(igObject* object) {
    if (object) {
        object->_refCount--;
        if ((object->_refCount & 0x7FFFFF) == 0)
            fn_800590E4(object);
    }
}

static void assignObject(igObject** slot, igObject* object) {
    addRefObject(object);
    releaseObject(*slot);
    slot[0] = object;
}

/* Retail resize-if-needed: set the count in place, or grow through
 * fn_800282F4 with 4-byte elements. */
static void setCount(Array* array, igS32 count) {
    if (count >= 0) {
        if (count <= array->_0C)
            array->_08 = count;
        else
            fn_800282F4(array, count, 4);
    }
}

static void appendPtr(Array* array, void* value) {
    igS32 count = array->_08;
    if (count < array->_0C)
        array->_08 = count + 1;
    else
        fn_800282F4(array, count + 1, 4);
    array->_10[count] = value;
}

static igS32 findLinear(Array* array, void* value) {
    igS32 count = array->_08;
    for (igS32 i = 0; i < count; i++) {
        if (array->_10[i] == value)
            return i;
    }
    return -1;
}

/* Binary search of a pointer in a sorted pointer array (the shape of
 * fn_80087A38's search, but returning -1 when absent). */
static igS32 findSorted(Array* array, void* value) {
    igS32 count = array->_08;
    igS32 lo = 0;
    igS32 hi = count - 1;
    while (lo < hi) {
        igS32 mid = (lo + hi) >> 1;
        void* item = array->_10[mid];
        if (item < value)
            lo = mid + 1;
        else if (item > value)
            hi = mid - 1;
        else
            return mid;
    }
    if (count == 0)
        return -1;
    return array->_10[lo] == value ? lo : -1;
}

/* The entry's current value: the indexed slot when +0x18 is set, else the
 * last value, else the +0x14 default. */
static void* entryValue(Entry* entry) {
    if (entry->_18 >= 0)
        return entry->_10[entry->_18];
    if (entry->_08 != 0)
        return entry->_10[entry->_08 - 1];
    return entry->_14;
}

#define VT(obj) (*(void***)(obj))

extern "C" void fn_800F61A8(Entry* entry) {
    entry->_08 = 0;
    entry->_18 = -1;
    entry->_24 = entry->_14;
    entry->_20 = 0;
    entry->_28 = 0;
    entry->_30 = 0;
}

extern "C" void fn_800F61D0(Manager* manager) {
    if (manager->_0C > 0) {
        for (igS32 i = 0; i < manager->_0C; i++)
            fn_800F61A8((Entry*)manager->_10->_10[i]);
        manager->_18->_08 = 0;
        manager->_1C->_08 = 0;
        fn_800F758C(manager);
        manager->_2C->_08 = 0;
        manager->_40->_14 = 0;
    }
}

extern "C" void fn_800F626C(Ref* ref, igU8 mode) {
    fn_80058A38();
    if (mode == 0) {
        if (lbl_8023EC04 == 0)
            lbl_8023EC04 = fn_800F8D2C(fn_8004E1C0());
        appendPtr(lbl_8023EC04, ref);
        igS8 value = (igS8)ref->_3C;
        fn_800627B4(lbl_802329D0->_38, (void*)7, lbl_802157C4, &value, 0, 0);
        ref->_3C = (igU8)value;
    }
}

extern "C" void fn_800F6344(void* object) {
    igS32 index = findLinear(lbl_8023EC04, object);
    if (index >= 0)
        fn_800288A4(lbl_8023EC04, index);
    if (lbl_8023EC04->_08 == 0) {
        releaseObject((igObject*)lbl_8023EC04);
        lbl_8023EC04 = 0;
    }
    fn_80058A3C(object);
}

extern "C" void fn_800F640C() {
    if (lbl_8023EC00)
        releaseObject((igObject*)lbl_8023EC00);
    lbl_8023EC00 = 0;
}

extern "C" void fn_800F6464(Ref* ref) {
    if (!lbl_802157C0)
        return;
    if (lbl_802392B8 == 0 || !(lbl_802392B8->_flags & 4))
        fn_80088048();
    if (!fn_8005695C(ref, lbl_802392B8) || ref->_1A != 0)
        return;
    if (lbl_8023EC00 == 0)
        lbl_8023EC00 = fn_80025A9C(fn_8004E1C0());
    if (findLinear(lbl_8023EC00, ref) < 0) {
        fn_8005B9F8(lbl_8023EC00, ref);
        if (lbl_8023EC04) {
            for (igS32 i = 0; i < lbl_8023EC04->_08; i++)
                fn_800F65B4((Manager*)lbl_8023EC04->_10[i], ref);
        }
    }
}

extern "C" void fn_800F65B4(Manager* manager, Ref* ref) {
    if (manager->_38 == 0 || manager->_34 == 0)
        return;
    igS32 id = ref->id.word8;
    if (id >= manager->_48) {
        manager->_48 = id + 4;
        manager->_44 = (igS32*)fn_8005A728(manager, manager->_44, manager->_48 * 4);
    }
    /* vtable +0x50 of the +0x38 object returns a counted reference
     * through a hidden result pointer (mwcc igRef return). */
    typedef void (*GetFunc)(igObject** out, igObject* self, Ref* ref, igS32 index);
    igS32 count = fn_80123AE8(ref);
    if (count <= 0) {
        igObject* raw = 0;
        ((GetFunc)VT(manager->_38)[0x50 / 4])(&raw, manager->_38, ref, 0);
        igObject* object = raw;
        addRefObject(object);
        releaseObject(raw);
        count = (igS32)(igU32)((igObjectVt*)object)->v0x070(manager->_34);
        if (count <= 0)
            count = 1;
        releaseObject(object);
    }
    igS32 start = manager->_0C;
    igS32 total = start + count;
    fn_8005BAB8(manager->_14, total);
    fn_8005BAB8(manager->_10, total);
    manager->_44[id] = start;
    manager->_0C = total;
    for (igS32 i = 0; i < count; i++) {
        igObject* raw = 0;
        ((GetFunc)VT(manager->_38)[0x50 / 4])(&raw, manager->_38, ref, i);
        igObject* object = raw;
        addRefObject(object);
        releaseObject(raw);

        Wrapper* wrapper = fn_800F7CBC(fn_8005A8B4(manager));
        addRefObject(object);
        releaseObject(wrapper->_14);
        wrapper->_14 = object;
        wrapper->_1C = 0;
        wrapper->_24 = object;

        igS32 slot = start + i;
        /* Assign into the parallel lists at the slot, releasing the
         * previous occupant like retail, storing only in range. */
        {
            Array* list = manager->_10;
            addRefObject((igObject*)wrapper);
            releaseObject((igObject*)list->_10[slot]);
            if (list->_08 != 0 && slot >= 0 && slot < list->_08)
                list->_10[slot] = wrapper;
        }
        {
            Array* list = manager->_14;
            addRefObject(object);
            releaseObject((igObject*)list->_10[slot]);
            if (list->_08 != 0 && slot >= 0 && slot < list->_08)
                list->_10[slot] = object;
        }
        releaseObject((igObject*)wrapper);
        releaseObject(object);
    }
}

/* The middle argument is unused by retail (r4 is never read). */
extern "C" void fn_800F6938(Manager* manager, void* unused, igObject* source38, igObject* source34) {
    (void)unused;
    assignObject(&manager->_38, source38);
    assignObject(&manager->_34, source34);
    ((igObjectVt0*)manager)->v0x050();
    Array* lists[2];
    lists[0] = manager->_14;
    lists[1] = manager->_10;
    for (int l = 0; l < 2; l++) {
        Array* list = lists[l];
        for (igS32 i = 0; i < list->_08; i++)
            releaseObject((igObject*)list->_10[i]);
        for (igS32 i = 0; i < list->_08; i++)
            list->_10[i] = 0;
        list->_08 = 0;
    }
    manager->_0C = 0;
    if (lbl_8023EC00) {
        for (igS32 i = 0; i < lbl_8023EC00->_08; i++)
            fn_800F65B4(manager, (Ref*)lbl_8023EC00->_10[i]);
    }
}

extern "C" void fn_800F6B40(Manager* manager, Array* out) {
    igS32 base = out->_08;
    igS32 pending = manager->_18->_08;
    igS32 added = 0;
    if (manager->_3C == 0) {
        setCount(out, pending + base);
    } else {
        igS32 deferred = manager->_2C->_08;
        setCount(out, pending + base + deferred);
        for (igS32 i = 0; i < deferred; i++) {
            out->_10[base + added] = manager->_2C->_10[i];
            added++;
        }
        manager->_2C->_08 = 0;
    }
    for (igS32 i = 0; i < pending; i++) {
        Entry* entry = (Entry*)manager->_10->_10[(igS32)manager->_18->_10[i]];
        void* value = entryValue(entry);
        entry->_20 = 0;
        if (value != entry->_24) {
            out->_10[base + added] = value;
            added++;
            entry->_24 = value;
        }
    }
    setCount(out, base + added);
    manager->_18->_08 = 0;
}

#pragma dont_inline on
extern "C" void fn_800F6D10(Manager* manager, Array* out) {
    out->_08 = 0;
    fn_800F6B40(manager, out);
}
#pragma dont_inline reset

extern "C" void fn_800F6D38(Manager* manager, Array* out) {
    out->_08 = 0;
    Array* pending = manager->_1C;
    igS32 count = pending->_08;
    setCount(manager->_20, count);
    setCount(out, count);
    igS32 added = 0;
    for (igS32 i = 0; i < count; i++) {
        igS32 index = (igS32)pending->_10[i];
        Entry* entry = (Entry*)manager->_10->_10[index];
        void* value = entryValue(entry);
        if (value != entry->_14) {
            manager->_20->_10[added] = (void*)index;
            out->_10[added] = value;
            added++;
        } else {
            entry->_28 = 0;
        }
    }
    setCount(out, added);
    setCount(manager->_20, added);
    /* Swap the pending lists through two counted temporaries, as retail:
     * copy-addref both, assign each into the other's slot, release both. */
    igObject* first = (igObject*)manager->_20;
    addRefObject(first);
    igObject* second = (igObject*)manager->_1C;
    addRefObject(second);
    assignObject((igObject**)&manager->_20, second);
    assignObject((igObject**)&manager->_1C, first);
    releaseObject(second);
    releaseObject(first);
    manager->_08 = 0;
}

extern "C" void fn_800F6FB0(Manager* manager, Ref* ref, igU8 flag) {
    igObject* key = ref->_10;
    if (key == 0)
        return;
    if (manager->_3C == 1) {
        appendPtr(manager->_2C, ref);
        return;
    }
    igS32 found = findSorted(manager->_24, key);
    igS32 index;
    if (found != -1) {
        index = (igS32)manager->_28->_10[found] + manager->_44[ref->id.short8[0]];
    } else {
        if (!(manager->_24->_08 < fn_80123A58(manager->_24)))
            return;
        void* slotKey = key;
        igS32 at = fn_80087A38(manager->_24, &slotKey);
        fn_800286D8(manager->_24, at, 1, &slotKey);
        igS32 oldCount = manager->_24->_08 - 1;
        /* The stack slot handed to the second insert: retail stored the
         * count before the first insert, i.e. the previous count. */
        igS32 stored = oldCount;
        fn_800286D8(manager->_28, at, 1, (void**)&stored);
        index = stored + manager->_44[ref->id.short8[0]];
        Wrapper* wrapper = (Wrapper*)manager->_14->_10[index];
        assignObject(&wrapper->_10, key);
        ((igObjectVt*)wrapper)->v0x074(0);
    }
    Entry* entry = (Entry*)manager->_10->_10[index];
    if (flag != 0 && entry->_18 < 0)
        entry->_18 = entry->_08;
    appendPtr((Array*)entry, ref);
    fn_800F7BCC(manager, entry, index);
}

extern "C" void fn_800F72C8(Manager* manager, Ref* ref, igU8 flag) {
    igObject* key = ref->_10;
    if (key == 0)
        return;
    if (manager->_3C == 1) {
        Pool* pool = manager->_40;
        if (pool->_14 >= pool->_08)
            fn_8012E2EC(pool, (void*)fn_80091E38);
        Wrapper* wrapper = pool->_10[pool->_14++];
        assignObject(&wrapper->_10, key);
        ((igObjectVt*)wrapper)->v0x074((void*)(igU32)(ref->_14 == 0));
        appendPtr(manager->_2C, wrapper);
        return;
    }
    igS32 found = findSorted(manager->_24, key);
    if (found == -1)
        return;
    igS32 index = (igS32)manager->_28->_10[found] + manager->_44[ref->id.short8[0]];
    Entry* entry = (Entry*)manager->_10->_10[index];
    void* last = entry->_10[entry->_08 - 1];
    if (flag != 0) {
        if (entry->_1C && last == ref)
            entry->_1C(last, manager->_30);
        entry->_08--;
        if (entry->_08 == entry->_18)
            entry->_18 = -1;
    } else {
        if (entry->_1C)
            entry->_1C(last, manager->_30);
        entry->_08--;
    }
    fn_800F7BCC(manager, entry, index);
}

extern "C" void fn_800F758C(Manager* manager) {
    igS32 metaIndex = *(igS32*)((char*)lbl_80239530 + 8);
    for (igS32 i = 0; i < manager->_24->_08; i++) {
        Entry* entry = (Entry*)manager->_10->_10[i + manager->_44[metaIndex]];
        Wrapper* wrapper = (Wrapper*)entry->_14;
        releaseObject(wrapper->_10);
        wrapper->_10 = 0;
    }
    manager->_24->_08 = 0;
    manager->_28->_08 = 0;
}

extern "C" igU8 fn_800F7650(Manager* manager, void* key) {
    if (key == 0)
        return 0;
    igS32 found = findSorted(manager->_24, key);
    if (found == -1)
        return 0;
    if (lbl_80239530 == 0 || !(lbl_80239530->_flags & 4))
        fn_80091F80();
    igS32 metaIndex = *(igS32*)((char*)lbl_80239530 + 8);
    igS32 index = (igS32)manager->_28->_10[found] + manager->_44[metaIndex];
    Entry* entry = (Entry*)manager->_10->_10[index];
    Ref* value = (Ref*)entryValue(entry);
    return value->_14;
}

extern "C" void fn_800F77D4(Manager* manager, Ref* ref) {
    igS32 index = ref->id.short8[1] + manager->_44[ref->id.short8[0]];
    Entry* entry = (Entry*)manager->_10->_10[index];
    appendPtr((Array*)entry, ref);
    fn_800F7BCC(manager, entry, index);
}

extern "C" void fn_800F787C(Manager* manager, Ref* ref) {
    igS32 index = ref->id.short8[1] + manager->_44[ref->id.short8[0]];
    Entry* entry = (Entry*)manager->_10->_10[index];
    if (entry->_1C)
        entry->_1C(entry->_10[entry->_08 - 1], manager->_30);
    entry->_08--;
    fn_800F7BCC(manager, entry, index);
}

extern "C" void fn_800F791C(Manager* manager, Ref* ref) {
    igS32 index = manager->_44[ref->id.word8];
    Entry* entry = (Entry*)manager->_10->_10[index];
    if (entry->_1C)
        entry->_1C(entry->_10[entry->_08 - 1], manager->_30);
    entry->_08--;
    fn_800F7BCC(manager, entry, index);
}
