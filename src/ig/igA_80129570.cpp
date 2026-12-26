// Engine unit .text 0x80129570..0x8012AE14 (12 functions): the draw-package
// ordering pass. A manager (arg0) keeps pairs of parallel lists (+0x14/+0x18
// and +0x1C, +0x20/+0x28, +0x2C, +0x30/+0x34, +0x38, +0x3C, +0x40, +0x44/+0x48,
// +0x50/+0x54, +0x58, +0x5C/+0x60, +0x68/+0x6C) whose entries are sorted by
// the comparators below and walked against the global id table
// lbl_80241FA4 (an igDataList of nodes with a byte offset at +0x14 and a
// float key at +0x18).
// Reconstructed from the retail disassembly; EQUIVALENT, not matching.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_meta_object.h"
#include "ig/ig_vtable.h"

struct Array;

extern "C" {
void fn_800282F4(void* array, igS32 count, igS32 elementSize);
void fn_8002878C(void* list, igS32 count, void* source);
void fn_800590E4(igObject* object);
void fn_8005B9F8(void* list, void* value);
igU8 fn_8005A5AC(void* object, igMetaObject* meta);
void fn_8007B464(void* array, igS32 count, igS32 elementSize,
                 igS32 (*compare)(igS32*, igS32*));
void fn_8008BB40();
void fn_8009005C();
void fn_80090CD8();
void fn_800F6B40(void* manager, void* out, void* list);
void fn_8012AF7C(void* self, void* sub, void* value);

extern Array* lbl_80241FA4;
extern igF32 lbl_801E7E48;
extern igS32 lbl_8021BE50;
extern igMetaObject* lbl_80239358;
extern igMetaObject* lbl_802393E0;
extern igMetaObject* lbl_80239418;
extern igMetaObject* lbl_80239490;
extern igMetaObject* lbl_802394C0;
extern igMetaObject* lbl_80239530;
}

/* Engine array object: count +8, capacity +0xC, elements +0x10. */
struct Array {
    void* _00;
    igU32 _04;
    igS32 _08;
    igS32 _0C;
    void** _10;
};

/* Node of the global id table: byte offset +0x14, sort key +0x18. */
struct SortEntry {
    igU8 _00[0x14];
    igS32 _14;
    igF32 _18;
};

/* Variant record reached from a package (+0x10): tag at +8, payload at +0x10. */
struct Variant {
    void* _00;
    igU32 _04;
    igS32 _08;
    igS32 _0C;
    igS32* _10;
};

/* Drawable package (element of the context's +0x10 list). */
struct Package {
    void* _00;
    igU32 _04;
    igU8 _08[4];
    Array* _0C;
    Variant* _10;
    igObject* _14;
    igU8 _18[4];
    Array* _1C;
    igU8 _20[4];
    igObject* _24;
    igU8 _28[8];
    igObject* _30;
};

/* Dependency entry (element of a package's +0x1C list). */
struct Element {
    void* _00;
    igU32 _04;
    igS16 _08;
    igS16 _0A;
    igS16 _0C;
    igS16 _0E;
    igS32 _10;
};

/* Per-frame context handed to the ordering pass: package list +0x10, the
   sorted value lists +0x24/+0x28 and the id -> byte offset table +0x44. */
struct Context {
    igU8 _00[0x10];
    Array* _10;
    igU8 _14[0x10];
    Array* _24;
    Array* _28;
    igU8 _2C[0x18];
    igS32* _44;
};

/* Sub-object at manager +0x64: its +0x20 list is the one reset by
   fn_80129668. */
struct Sub64 {
    igU8 _00[0x20];
    Array* _20;
};

/* Wrapper objects (+0x08, +0x28, +0x2C, +0x30): the list they own sits at
   +0xC. */
struct Sub {
    igU8 _00[0xC];
    Array* _0C;
};

struct Manager {
    igU8 _00[8];
    Sub* _08;
    igU32 _0C;
    igU8 _10[4];
    Array* _14;
    Array* _18;
    Array* _1C;
    Array* _20;
    igObject* _24;
    Sub* _28;
    Sub* _2C;
    Sub* _30;
    Array* _34;
    Array* _38;
    Array* _3C;
    igObject* _40;
    igObject* _44;
    igObject* _48;
    igS32 _4C;
    Array* _50;
    Array* _54;
    Array* _58;
    Sub* _5C;
    Sub* _60;
    Sub64* _64;
    Array* _68;
    Array* _6C;
    igU8 _70[0x10];
    igU8 _80;
};

/* Forward declarations of the unit's own functions. */
extern "C" igS32 fn_80129570(igS32* a, igS32* b);
extern "C" igS32 fn_801295C0(igS32* a, igS32* b);
extern "C" igS32 fn_801295FC(igS32* a, igS32* b);
extern "C" void fn_80129668(Manager* self, void* arg1, void* arg2);
extern "C" void fn_8012973C(Manager* self, void* context);
extern "C" void fn_80129768(Manager* self, Array* packages, Array* order,
                           Sub* out, Context* context);
extern "C" void fn_80129CA8(Manager* self, igS32 lo, igS32 hi);
extern "C" void fn_8012A0B0(Manager* self);
extern "C" void fn_8012A14C(Manager* self);
extern "C" void fn_8012A26C(Manager* self, igU8 arg1);
extern "C" void* fn_8012A3B8(Manager* self, Context* context);
extern "C" void fn_8012AD5C(Manager* self);

#define VT(obj) ((igObjectVt*)(obj))

static inline void addRefObject(igObject* object) {
    if (object)
        object->_refCount++;
}

static inline void releaseObject(igObject* object) {
    if (object) {
        object->_refCount--;
        if ((object->_refCount & 0x7FFFFF) == 0)
            fn_800590E4(object);
    }
}

/* Retail resize-if-needed: set the count in place, or grow through
   fn_800282F4 with 4-byte elements. */
static inline void setCount(Array* array, igS32 count) {
    if (count >= 0) {
        if (count <= array->_0C)
            array->_08 = count;
        else
            fn_800282F4(array, count, 4);
    }
}

static inline void appendPtr(Array* array, void* value) {
    igS32 count = array->_08;
    if (count < array->_0C)
        array->_08 = count + 1;
    else
        fn_800282F4(array, count + 1, 4);
    array->_10[count] = value;
}

extern "C" igS32 fn_80129570(igS32* arg0, igS32* arg1) {
    if (((SortEntry*)lbl_80241FA4->_10[arg1[0]])->_18 -
        ((SortEntry*)lbl_80241FA4->_10[arg0[0]])->_18 > lbl_801E7E48)
        return 1;
    return -1;
}

extern "C" igS32 fn_801295C0(igS32* arg0, igS32* arg1) {
    return (((SortEntry*)lbl_80241FA4->_10[arg0[0]])->_14 -
            ((SortEntry*)lbl_80241FA4->_10[arg1[0]])->_14) / 12;
}

extern "C" igS32 fn_801295FC(igS32* arg0, igS32* arg1) {
    igS32 diff = (((SortEntry*)lbl_80241FA4->_10[arg1[0]])->_14 -
                  ((SortEntry*)lbl_80241FA4->_10[arg0[0]])->_14) / 12;
    if (diff != 0)
        return diff;
    if (((SortEntry*)lbl_80241FA4->_10[arg0[0]])->_18 -
        ((SortEntry*)lbl_80241FA4->_10[arg1[0]])->_18 > lbl_801E7E48)
        return 1;
    return -1;
}

extern "C" void fn_80129668(Manager* self, void* arg1, void* arg2) {
    Array* list = self->_64->_20;
    fn_8005B9F8(list, arg1);
    fn_8012AF7C(self, self->_64, arg2);
    igS32 count = list->_08;
    for (igS32 i = 0; i < count; i++)
        releaseObject((igObject*)list->_10[i]);
    igS32 n = list->_08;
    for (igS32 i = 0; i < n; i++)
        list->_10[i] = 0;
    list->_08 = 0;
}

extern "C" void fn_8012973C(Manager* self, void* context) {
    fn_800F6B40(context, self->_08->_0C, self->_08);
}

static inline igS32 metaId(igMetaObject* meta) {
    return *(igS32*)((char*)meta + 8);
}

/* Binary search of a value in a sorted array, -1 when absent. */
static inline igS32 findSorted(Array* array, igU32 value) {
    igS32 count = array->_08;
    igS32 lo = 0;
    igS32 hi = count - 1;
    while (lo < hi) {
        igS32 mid = (lo + hi) >> 1;
        igU32 item = (igU32)array->_10[mid];
        if (item < value) {
            lo = mid + 1;
        } else if (item > value) {
            hi = mid - 1;
        } else {
            return mid;
        }
    }
    if (count == 0)
        return -1;
    return (igU32)array->_10[lo] == value ? lo : -1;
}

/* Swap two elements of an array after the retail bounds guard. */
static inline void swapChecked(Array* array, igS32 i, igS32 j) {
    igS32 count = array->_08;
    if (count != 0 && i >= 0 && i < count && j >= 0 && j < count) {
        void* tmp = array->_10[i];
        array->_10[i] = array->_10[j];
        array->_10[j] = tmp;
    }
}

static inline void assignArray(Array** slot, Array* value) {
    addRefObject((igObject*)value);
    releaseObject((igObject*)*slot);
    *slot = value;
}

/* Walk the package graph and rebuild the sorted id list (out->_0C). */
extern "C" void fn_80129768(Manager* self, Array* packages, Array* order,
                           Sub* out, Context* context) {
    Array* outList = out->_0C;
    igS32 packageCount = packages->_08;
    Package** lookup = (Package**)context->_10->_10;
    igS32 inSublist = 0;
    igS32 subIndex = 0;
    Array* lastElements = 0;

    for (igS32 i = 0; i < packageCount; i++) {
        Package* package = (Package*)packages->_10[(igS32)order->_10[i]];
        Array* groups = package->_1C;
        igS32 groupCount = groups->_08;
        Package* group = package;
        if (inSublist == 0 && groupCount != 0) {
            inSublist = 1;
            subIndex = 0;
        }
        if (inSublist != 0) {
            group = (Package*)groups->_10[subIndex];
            subIndex++;
            if (subIndex >= groupCount)
                inSublist = 0;
            else
                i--;
        }
        Array* elements = group->_0C;
        /* Groups in a row may share one element list: emit it once. */
        if (elements != lastElements) {
            lastElements = elements;
            igS32 elementCount = elements->_08;
            igS32 outCount = outList->_08;
            igS32 base = outCount + (elementCount + self->_6C->_08);
            setCount(outList, base);
            setCount(self->_68, elementCount);
            igS32 writeIndex = 0;
            for (igS32 k = 0; k < elementCount; k++) {
                Element* elem = (Element*)elements->_10[k];
                igS32 value;
                if (VT(elem)->v0x04C(elem) == (void*)lbl_80239530) {
                    igS32 index = findSorted(context->_24, (igU32)elem->_10);
                    value = (igS32)context->_28->_10[index] +
                            context->_44[elem->_08];
                } else {
                    value = elem->_0A + context->_44[elem->_08];
                }
                self->_68->_10[writeIndex] = (void*)value;
                Package* entry = lookup[value];
                entry->_30 = (igObject*)group;
                if ((igObject*)elem != entry->_24) {
                    entry->_24 = (igObject*)elem;
                    outList->_10[outCount] = elem;
                    outCount++;
                }
                writeIndex++;
            }
            igS32 storeIndex = outCount;
            for (igS32 k = 0; k < self->_6C->_08; k++) {
                Package* entry = lookup[(igS32)self->_6C->_10[k]];
                if (entry->_30 != (igObject*)group) {
                    igObject* value = (igObject*)entry->_14;
                    if (entry->_24 != value) {
                        entry->_24 = value;
                        outList->_10[storeIndex] = value;
                        storeIndex++;
                    }
                }
            }
            outCount = storeIndex;
            setCount(outList, outCount);

            /* Swap the two work lists and clear the new spare one. */
            Array* tmp = self->_6C;
            addRefObject((igObject*)tmp);
            assignArray(&self->_6C, self->_68);
            assignArray(&self->_68, tmp);
            releaseObject((igObject*)tmp);
            self->_68->_08 = 0;
        }

        Variant* variant = group->_10;
        switch (variant->_08) {
        case 1:
            appendPtr(outList, (void*)variant->_10[0]);
            break;
        case 2:
            appendPtr(outList, (void*)variant->_10[0]);
            appendPtr(outList, (void*)variant->_10[1]);
            break;
        default:
            fn_8002878C(outList, variant->_08, variant->_10);
            break;
        }
    }
}

/* In-place sort of self->_3C by the global table's +0x14 offsets. */
extern "C" void fn_80129CA8(Manager* self, igS32 lo, igS32 hi) {
    igS32 start = lo;
    igS32 end = hi - 2;
    igS32 left = 0;
    do {
        Array* list = self->_3C;
        igS32 mid = (start + hi) / 2;
        igS32* data = (igS32*)list->_10;
        igS32 x = data[mid];
        left = hi;
        igS32 y = data[start];
        igS32 scan = start;
        SortEntry** table = (SortEntry**)lbl_80241FA4->_10;
        if ((igU32)table[y]->_14 > (igU32)table[x]->_14)
            swapChecked(list, start, mid);
        list = self->_3C;
        data = (igS32*)list->_10;
        table = (SortEntry**)lbl_80241FA4->_10;
        igS32 z = data[mid];
        if ((igU32)table[data[hi]]->_14 < (igU32)table[z]->_14)
            swapChecked(list, hi, mid);
        list = self->_3C;
        data = (igS32*)list->_10;
        table = (SortEntry**)lbl_80241FA4->_10;
        igS32 w = data[mid];
        igS32 v = data[start];
        if ((igU32)table[v]->_14 > (igU32)table[w]->_14)
            swapChecked(list, start, mid);
        list = self->_3C;
        igS32 pivot = (igU32)table[data[mid]]->_14;
        do {
            left--;
        } while (pivot < (igU32)table[data[left]]->_14);
        do {
            scan++;
        } while (pivot > (igU32)table[data[scan]]->_14);
        while (left > scan) {
            swapChecked(list, scan, left);
            do {
                left--;
            } while (pivot < (igU32)table[data[left]]->_14);
            do {
                scan++;
            } while (pivot > (igU32)table[data[scan]]->_14);
        }
        igS32 last = left - 1;
        if (start < last)
            fn_80129CA8(self, start, left);
        else if (start == last)
            swapChecked(list, start, left);
        if (left < end) {
            start = left + 1;
        } else if (left == end) {
            Array* list2 = self->_3C;
            igS32* data2 = (igS32*)list2->_10;
            SortEntry** table2 = (SortEntry**)lbl_80241FA4->_10;
            if ((igU32)table2[data2[hi]]->_14 < (igU32)table2[data2[left + 1]]->_14) {
                igS32 count2 = list2->_08;
                if (count2 != 0 && left + 1 >= 0 && left + 1 < count2 &&
                    hi >= 0 && hi < count2) {
                    igS32* slot = data2 + left;
                    igS32 tmp = slot[1];
                    slot[1] = data2[hi];
                    data2[hi] = tmp;
                }
            }
        }
    } while (left < end);
}

extern "C" void fn_8012A0B0(Manager* self) {
    Array* list = self->_3C;
    igS32 count = list->_08;
    if (count > 2) {
        fn_80129CA8(self, 0, count - 1);
        return;
    }
    if (count == 2) {
        igS32* data = (igS32*)list->_10;
        igS32 a = data[0];
        igS32 b = data[1];
        SortEntry** table = (SortEntry**)lbl_80241FA4->_10;
        if ((igU32)table[b]->_14 < (igU32)table[a]->_14)
            swapChecked(list, 0, 1);
    }
}

/* Insertion sort of self->_3C by the global table's +0x14 offsets. */
extern "C" void fn_8012A14C(Manager* self) {
    igS32 gap = 1;
    igS32 count = self->_3C->_08;
    if (count < 2)
        return;
    do {
        if (gap > 0) {
            igS32 i = gap;
            igS32 id = (igS32)self->_3C->_10[gap - 1];
            igS32 offset = gap * 4;
            gap = 0;
            igU32 key = (igU32)((SortEntry**)lbl_80241FA4->_10)[id]->_14;
            igS32 left = count - i;
            if (i < count) {
                do {
                    Array* list = self->_3C;
                    igS32* slot = (igS32*)((char*)list->_10 + offset);
                    igS32 other = *slot;
                    igU32 otherKey = (igU32)((SortEntry**)lbl_80241FA4->_10)[other]->_14;
                    if (key > otherKey) {
                        igS32 listCount = list->_08;
                        if (listCount != 0 && i >= 0 && i < listCount &&
                            i - 1 >= 0 && i - 1 < listCount) {
                            igS32* slot = (igS32*)list->_10 + i;
                            igS32 tmp = *slot;
                            *slot = slot[-1];
                            slot[-1] = tmp;
                        }
                        if (gap == 0)
                            gap = i > 1 ? i - 1 : 1;
                    }
                    key = otherKey;
                    i++;
                    offset += 4;
                    left--;
                } while (left != 0);
            }
        }
    } while (gap > 0);
}

extern "C" void fn_8012A26C(Manager* self, igU8 arg1) {
    if (arg1 == 0) {
        fn_8012AD5C(self);
        VT(self->_40)->v0x074((void*)0);
        VT(self->_44)->v0x074((void*)1);
        VT(self->_44)->v0x078((void*)1);
        VT(self->_48)->v0x074((void*)0);
        VT(self->_48)->v0x078((void*)1);
        self->_50->_0C = self->_50->_08;
        appendPtr(self->_54, self->_50);
        if (self->_58->_0C >= 1)
            self->_58->_08 = 1;
        else
            fn_800282F4(self->_58, 1, 4);
        if (self->_58->_08 != 0 && self->_58->_08 > 0)
            ((igS32*)self->_58->_10)[0] = lbl_8021BE50;
    }
}

extern "C" void* fn_8012A3B8(Manager* self, Context* context) {
    if (self->_80 != 0)
        return self->_08;
    self->_80 = 1;
    fn_8012973C(self, context);

    igS32 count = self->_1C->_08;
    if ((self->_0C & 0x70) || count != 0) {
        Array* list = self->_3C;
        igU8 unchanged = 1;
        if (count != list->_08) {
            unchanged = 0;
            setCount(list, count);
            for (igS32 i = 0; i < count; i++) {
                if (list->_08 != 0 && i >= 0 && i < list->_08)
                    list->_10[i] = (void*)i;
            }
        }
        lbl_80241FA4 = self->_1C;
        igU32 flags = self->_0C;
        if (flags & 0x20) {
            if (unchanged == 0)
                fn_8012A0B0(self);
            else
                fn_8012A14C(self);
        } else if (flags & 0x10) {
            fn_8007B464(list->_10, list->_08, 4, fn_80129570);
        } else if (flags & 0x40) {
            fn_8007B464(list->_10, list->_08, 4, fn_801295FC);
        }
        fn_80129768(self, self->_1C, self->_3C, self->_30, context);
        appendPtr(self->_08->_0C, self->_30);
    }

    igS32 count2 = self->_18->_08;
    if ((self->_0C & 5) || count2 != 0) {
        Array* list = self->_38;
        setCount(list, count2);
        for (igS32 i = 0; i < count2; i++) {
            if (list->_08 != 0 && i >= 0 && i < list->_08)
                list->_10[i] = (void*)i;
        }
        lbl_80241FA4 = self->_18;
        igU32 flags = self->_0C;
        if (flags & 4)
            fn_8007B464(list->_10, list->_08, 4, fn_80129570);
        else if (flags & 8)
            fn_8007B464(list->_10, list->_08, 4, fn_801295C0);
        switch (self->_4C) {
        case 0:
            fn_80129768(self, self->_18, self->_38, self->_2C, context);
            break;
        case 1:
            appendPtr(self->_2C->_0C, self->_40);
            fn_80129768(self, self->_18, self->_38, self->_2C, context);
            appendPtr(self->_2C->_0C,
                      ((Package**)context->_10->_10)
                          [context->_44[metaId(lbl_80239418)]]->_14);
            break;
        case 2: {
            fn_80129768(self, self->_18, self->_38, self->_2C, context);
            if (lbl_802393E0 == 0 || !(lbl_802393E0->_flags & 4))
                fn_8008BB40();
            igMetaObject* meta = lbl_802393E0;
            igObject* found = 0;
            self->_14->_08 = 0;
            Array* list2 = self->_2C->_0C;
            for (igS32 i = 0; i < list2->_08; i++) {
                igObject* object = (igObject*)list2->_10[i];
                if (VT(object)->v0x04C(object) == meta) {
                    found = object;
                    appendPtr(self->_14, object);
                } else {
                    if (lbl_802394C0 == 0 || !(lbl_802394C0->_flags & 4))
                        fn_80090CD8();
                    if (fn_8005A5AC(object, lbl_802394C0) == 0) {
                        if (lbl_80239490 == 0 || !(lbl_80239490->_flags & 4))
                            fn_8009005C();
                        if (fn_8005A5AC(object, lbl_80239490) != 0)
                            goto block_74;
                        appendPtr(self->_14, object);
                    } else {
block_74:
                        appendPtr(self->_14, self->_44);
                        appendPtr(self->_14, object);
                        appendPtr(self->_14, self->_48);
                        appendPtr(self->_14, object);
                        if (found != 0)
                            appendPtr(self->_14, found);
                        else
                            appendPtr(self->_14,
                                      ((Package**)context->_10->_10)
                                          [context->_44[metaId(meta)]]->_14);
                    }
                }
            }
            setCount(list2, self->_14->_08);
            for (igS32 i = 0; i < self->_14->_08; i++) {
                if (list2->_08 != 0 && i >= 0 && i < list2->_08)
                    list2->_10[i] = self->_14->_10[i];
            }
            break;
        }
        }
        appendPtr(self->_08->_0C, self->_2C);
    }

    fn_80129768(self, self->_54, self->_58, self->_5C, context);
    appendPtr(self->_08->_0C, self->_5C);
    appendPtr(self->_08->_0C,
              ((Package**)context->_10->_10)[context->_44[metaId(lbl_80239358)]]->_14);

    igS32 count3 = self->_20->_08;
    setCount(self->_34, count3);
    for (igS32 i = 0; i < count3; i++) {
        if (self->_34->_08 != 0 && i >= 0 && i < self->_34->_08)
            self->_34->_10[i] = (void*)i;
    }
    fn_80129768(self, self->_20, self->_34, self->_28, context);
    fn_80129768(self, self->_54, self->_58, self->_60, context);
    appendPtr(self->_28->_0C, self->_60);
    return self->_08;
}

extern "C" void fn_8012AD5C(Manager* self) {
    appendPtr(self->_08->_0C, self->_24);
    appendPtr(self->_08->_0C, self->_28);
}
