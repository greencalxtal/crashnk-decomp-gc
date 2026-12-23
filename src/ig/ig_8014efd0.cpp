// Engine unit .text 0x8014EFD0..0x8014F2AC: four list helpers of one container
// (element count at +8, capacity at +0xC, entries at +0x10).
//   fn_8014EFD0  insert: first NULL slot, else append (fn_800282F4 grows), then
//                a virtual 0x54 call on the element with a zeroed record
//   fn_8014F0DC  remove: clear the first slot holding the element, then 0x54
//   fn_8014F1B4  call slot 0x54 (with arg) on every element except the one whose
//                +4 word equals arg's +4 word
//   fn_8014F23C  call fn_80151E38(element, 0) on every non-NULL entry
// Equivalent C: the count is read once where retail reads it once.

#include "ig/ig_types.h"

#ifndef NULL
#define NULL 0
#endif

extern "C" void fn_800282F4(void* array, igS32 count, igS32 elementSize);
extern "C" void fn_80151E38(void* object, igS32 arg);

#define VSLOT(obj, off) (*(void**)((char*)*(void**)(obj) + (off)))

/* Container header: count at +8, capacity at +0xC, entries at +0x10. */
#define LIST_COUNT(L) (*(igS32*)((char*)(L) + 0x8))
#define LIST_ENTRIES(L) (*(void***)((char*)(L) + 0x10))

extern "C" void fn_8014EFD0(void* self, void* value) {
    igU8* list = *(igU8**)((char*)self + 0x8);
    igS32 found = -1;
    igS32 i;
    igU32 record[3] = {0, 0, 0};

    for (i = 0; i < LIST_COUNT(list); i++) {
        if (LIST_ENTRIES(list)[i] == NULL) {
            found = i;
            break;
        }
    }

    if (found >= 0) {
        igS32 n = LIST_COUNT(list);
        if (n != 0 && found < n)
            LIST_ENTRIES(list)[found] = value;
    } else {
        igS32 n = LIST_COUNT(list);
        if (n >= *(igS32*)(list + 0xC)) {
            fn_800282F4(list, n + 1, 4);
        } else {
            LIST_COUNT(list) = n + 1;
        }
        LIST_ENTRIES(list)[n] = value;
    }

    ((void (*)(void*, void*))VSLOT(value, 0x54))(value, record);
}

extern "C" void fn_8014F0DC(void* self, void* obj) {
    igU32 record[3] = {1, 0, 0};
    igU8* list;
    igS32 found = -1;
    igS32 i;

    ((void (*)(void*, void*))VSLOT(obj, 0x54))(obj, record);

    list = *(igU8**)((char*)self + 0x8);
    for (i = 0; i < LIST_COUNT(list); i++) {
        if (LIST_ENTRIES(list)[i] == obj) {
            found = i;
            break;
        }
    }
    if (found >= 0 && LIST_COUNT(list) != 0 && found < LIST_COUNT(list))
        LIST_ENTRIES(list)[found] = NULL;
}

extern "C" void fn_8014F1B4(void* self, void* arg) {
    igS32 i;

    for (i = 0; i < LIST_COUNT(*(igU8**)((char*)self + 0x8)); i++) {
        void* entry = LIST_ENTRIES(*(igU8**)((char*)self + 0x8))[i];
        if (entry != NULL && entry != *(void**)((char*)arg + 0x4))
            ((void (*)(void*, void*))VSLOT(entry, 0x54))(entry, arg);
    }
}

extern "C" void fn_8014F23C(void* self) {
    igU8* list = *(igU8**)((char*)self + 0x8);
    igS32 count = LIST_COUNT(list);
    igS32 i;

    for (i = 0; i < count; i++) {
        if (LIST_ENTRIES(list)[i] != NULL)
            fn_80151E38(LIST_ENTRIES(list)[i], 0);
    }
}
