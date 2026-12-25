// ig unit .text 0x800DA520-0x800DB0A0: builds the channel list of a vertex
// array (+0xC): one entry (+0x10 type, +0xC data list, +0x14 index, +0x18
// elements per vertex) for each channel enabled in the flags word.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" {
void* fn_8005A8B4(void* self);
void* fn_800DDF08(void* pool);
void* fn_800DD378(void* pool);
void* fn_800A4C58(void* pool);
void* fn_800A5F4C(void* pool);
void* fn_800A2EC8(void* pool);
void* fn_80024BF0(void* pool);
void* fn_8002487C(void* pool);
void fn_800282F4(void* array, igS32 count, igS32 elementSize);
void fn_8005B9F8(void* list, void* value);
}

/* Data list: count at +0x8, capacity at +0xC. */
static inline void setCount(igObject* list, igS32 count, igS32 elementSize) {
    if (count >= 0) {
        if (count <= FLD(igS32, list, 0xC))
            FLD(igS32, list, 8) = count;
        else
            fn_800282F4(list, count, elementSize);
    }
}

static inline void setData(igObject* entry, igObject* list) {
    if (list)
        list->addRef();
    if (FLD(igObject*, entry, 0xC))
        FLD(igObject*, entry, 0xC)->release();
    FLD(igObject*, entry, 0xC) = list;
}

/* Replaces the held entry with a new one. */
static inline void newEntry(void* self, igObject*& entry) {
    void* pool = fn_8005A8B4(self);
    if (entry)
        entry->release();
    entry = (igObject*)fn_800DD378(pool);
}

static void addChannel(void* self, igObject* array, igObject*& entry, void* (*create)(void*), igS32 count,
                       igS32 elementSize, igS32 type, igS32 index) {
    igObject* list = (igObject*)create(fn_8005A8B4(self));
    setCount(list, count, elementSize);
    newEntry(self, entry);
    setData(entry, list);
    FLD(igS32, entry, 0x10) = type;
    if (index >= 0)
        FLD(igS32, entry, 0x14) = index;
    fn_8005B9F8(FLD(void*, array, 0x10), entry);
    if (list)
        list->release();
}

extern "C" igS32 fn_800DA520(void* self, igU32* flags, igS32 count) {
    if (FLD(void*, self, 0xC))
        return 0;
    igObject* array = (igObject*)fn_800DDF08(fn_8005A8B4(self));
    if (array)
        array->addRef();
    if (FLD(igObject*, self, 0xC))
        FLD(igObject*, self, 0xC)->release();
    FLD(igObject*, self, 0xC) = array;

    igObject* entry = 0;
    if (*flags & 1)
        addChannel(self, array, entry, fn_800A4C58, count, 0xC, 1, -1);
    if (*flags & 2)
        addChannel(self, array, entry, fn_800A4C58, count, 0xC, 3, -1);
    if (*flags & 4)
        addChannel(self, array, entry, fn_800A5F4C, count, 4, 2, -1);
    if ((*flags >> 16) & 0xF) {
        for (igU32 i = 0; i < ((*flags >> 16) & 0xF); i++)
            addChannel(self, array, entry, fn_800A2EC8, count, 8, 4, i);
    }
    if ((*flags >> 4) & 0xF) {
        igObject* list = (igObject*)fn_80024BF0(fn_8005A8B4(self));
        setCount(list, count * (igS32)((*flags >> 4) & 0xF), 4);
        newEntry(self, entry);
        setData(entry, list);
        FLD(igS32, entry, 0x10) = 5;
        FLD(igS32, entry, 0x18) = (*flags >> 4) & 0xF;
        fn_8005B9F8(FLD(void*, array, 0x10), entry);
        if (list)
            list->release();
    }
    if ((*flags >> 8) & 0xF) {
        igObject* list = (igObject*)fn_8002487C(fn_8005A8B4(self));
        setCount(list, count * (igS32)((*flags >> 8) & 0xF), 1);
        newEntry(self, entry);
        setData(entry, list);
        FLD(igS32, entry, 0x10) = 6;
        FLD(igS32, entry, 0x18) = (*flags >> 8) & 0xF;
        fn_8005B9F8(FLD(void*, array, 0x10), entry);
        if (list)
            list->release();
    }
    igU32 kind = (*flags >> 20) & 3;
    if (kind != 0) {
        newEntry(self, entry);
        FLD(igS32, entry, 0x10) = 9;
        if (kind == 1) {
            igObject* list = (igObject*)fn_80024BF0(fn_8005A8B4(self));
            setCount(list, count, 4);
            setData(entry, list);
            if (list)
                list->release();
        } else if (kind == 2) {
            igObject* list = (igObject*)fn_800A2EC8(fn_8005A8B4(self));
            setCount(list, count, 8);
            setData(entry, list);
            if (list)
                list->release();
        }
        fn_8005B9F8(FLD(void*, array, 0x10), entry);
    }
    if (*flags & 0x400000)
        addChannel(self, array, entry, fn_800A4C58, count, 0xC, 7, -1);
    if (*flags & 0x800000)
        addChannel(self, array, entry, fn_800A4C58, count, 0xC, 8, -1);

    if (entry)
        entry->release();
    if (array)
        array->release();
    return count;
}
