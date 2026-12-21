// Engine unit .text 0x800F79B4..0x800F7CAC: four more helpers of the slot
// manager behind the "simpleLightManagementState" setting whose main body is
// igMeta_800F61A8.cpp. fn_800F79B4 releases the last value of the slot at an
// index plus a caller offset, fn_800F7A50 appends a reference to a slot,
// fn_800F7B0C releases a reference from a slot, and fn_800F7BCC queues an
// entry's index once in each pending list (+0x18/+0x1C), setting the entry's
// +0x20/+0x28 flags and the manager's +0x08 dirty byte.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_meta_object.h"

extern "C" {
void fn_800282F4(void* array, igS32 count, igS32 elementSize);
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

/* Slot reference: the id word at +8 is read whole here and as two s16
 * halves (+8/+0xA) by the other helpers, like igMeta_800F61A8.cpp. */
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
    void* _40;
    igS32* _44;
    igS32 _48;
};

extern "C" void fn_800F7BCC(Manager* manager, Entry* entry, igS32 index);

extern "C" void fn_800F79B4(Manager* manager, Ref* ref, igS32 offset) {
    igS32 index = offset + manager->_44[ref->id.word8];
    Entry* entry = (Entry*)manager->_10->_10[index];
    igS32 lastIndex = entry->_08 - 1;
    void* last = entry->_10[lastIndex];
    if (entry->_1C)
        entry->_1C(last, manager->_30);
    entry->_08--;
    fn_800F7BCC(manager, entry, index);
}

extern "C" void fn_800F7A50(Manager* manager, Ref* ref) {
    igS32 index = ref->id.short8[1] + manager->_44[ref->id.short8[0]];
    Entry* entry = (Entry*)manager->_10->_10[index];
    if (entry->_18 < 0)
        entry->_18 = entry->_08;
    igS32 count = entry->_08;
    if (count < entry->_0C)
        entry->_08 = count + 1;
    else
        fn_800282F4(entry, count + 1, 4);
    entry->_10[count] = ref;
    fn_800F7BCC(manager, entry, index);
}

extern "C" void fn_800F7B0C(Manager* manager, Ref* ref) {
    igS32 index = ref->id.short8[1] + manager->_44[ref->id.short8[0]];
    Entry* entry = (Entry*)manager->_10->_10[index];
    igS32 lastIndex = entry->_08 - 1;
    void* last = entry->_10[lastIndex];
    if (entry->_1C && last == ref)
        entry->_1C(last, manager->_30);
    entry->_08--;
    if (entry->_08 == entry->_18)
        entry->_18 = -1;
    fn_800F7BCC(manager, entry, index);
}

extern "C" void fn_800F7BCC(Manager* manager, Entry* entry, igS32 index) {
    if (!entry->_20) {
        Array* array = manager->_18;
        igS32 count = array->_08;
        if (count < array->_0C)
            array->_08 = count + 1;
        else
            fn_800282F4(array, count + 1, 4);
        array->_10[count] = (void*)index;
        entry->_20 = 1;
    }
    if (!entry->_28) {
        Array* array = manager->_1C;
        igS32 count = array->_08;
        if (count < array->_0C)
            array->_08 = count + 1;
        else
            fn_800282F4(array, count + 1, 4);
        array->_10[count] = (void*)index;
        entry->_28 = 1;
    }
    manager->_08 = 1;
}
