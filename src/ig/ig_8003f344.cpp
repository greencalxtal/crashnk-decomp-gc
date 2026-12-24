// Stream file (same object as src/ig/ig_80040e64.cpp): open/close and the writers\n// of the chunk tables. Stream at +0x5C, pool at +0x100, byte swapper at +0xB8,\n// +0x94 set when the file has the other byte order.
// Flags: cflags_engine (GC/2.7).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VF(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
void fn_80045CE0();
void* fn_80039850(void* pool);
void fn_80039250(void* stream, void* source);
void fn_80039354(void* stream, igS32 n);
void* fn_80025A9C(void* pool);
void* fn_8002642C(void* pool);
void fn_800282F4(void* array, igS32 count, igS32 elementSize);
void* fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* pool, const char* text);
igS32 fn_80056B18(void* meta);
igS32 fn_80056A68(void* meta);
void* fn_800569BC(void* meta, igS32 index);
igS32 fn_80056EA0(void* list, void* meta);
void fn_8005BE88(void* list, void* value);
void fn_80066B8C();
int strcmp(const char* a, const char* b);
char* strcpy(char* dst, const char* src);
igU32 strlen(const char* s);
extern void* lbl_80233394;
extern void* lbl_802333A8;
extern void* lbl_802339EC;
extern void* lbl_80232B88;
extern void* lbl_802337FC;
extern void* lbl_802335F0;
extern void* lbl_802329D4;
extern char* lbl_801FC674;
extern char lbl_801F6D48[];
extern igS32 lbl_801F6D4C;
extern igS32 lbl_801F6D50;
}

/* Reference count at +4, freed through fn_800590E4 when its low 23 bits reach 0. */
static inline void addref(void* p) {
    if (p)
        FLD(igU32, p, 4) += 1;
}
static inline void release(void* p) {
    if (p)
        ((igObject*)p)->release();
}

/* Byte-swaps `count` elements in place (vtable slot 0xC4). */
static inline void swapData(void* swapper, void* data, igS32 count) {
    ((void (*)(void*, void*, igS32))VF(swapper, 0xC4))(swapper, data, count);
}
/* Allocation from the pool (vtable slot 0xB8). */
static inline void* poolAlloc(void* pool, igU32 size, igU32 align) {
    return ((void* (*)(void*, igU32, igU32))VF(pool, 0xB8))(pool, size, align);
}
static inline void setCount(void* list, igS32 n) {
    if (n >= 0) {
        if (n > FLD(igS32, list, 0xC))
            fn_800282F4(list, n, 4);
        else
            FLD(igS32, list, 0x8) = n;
    }
}

/* retail fn_8003F344: the second word of a record, in host byte order. */
extern "C" igS32 fn_8003F344(void* obj, const igS32* record) {
    igS32 value = record[1];
    if (FLD(igU8, obj, 0x94)) {
        if (lbl_80233394 == 0)
            fn_80045CE0();
        swapData(lbl_80233394, &value, 1);
    }
    return value;
}

static inline void attachNewStream(void* obj) {
    void* stream = fn_80039850(FLD(void*, obj, 0x100));
    addref(stream);
    release(FLD(void*, obj, 0x5C));
    FLD(void*, obj, 0x5C) = stream;
    release(stream);
}

/* Defined ahead of its two callees so that mwcc does not inline them. */
extern "C" void fn_8003F3B0(igResult* out, void* obj, void* source, igS32 mode);
extern "C" void fn_8003F628(void* obj);

extern "C" void fn_8003F72C(igResult* out, void* obj, void* source) {
    if (FLD(void*, obj, 0x5C) == 0 && source == 0) {
        *out = lbl_802339DC;
        return;
    }
    if (FLD(void*, obj, 0x5C) == 0) {
        igResult tmp;
        fn_8003F3B0(&tmp, obj, source, 5);
        if (tmp.value == lbl_802339DC.value) {
            if (source != 0) {
                release(FLD(void*, obj, 0x5C));
                FLD(void*, obj, 0x5C) = 0;
            }
            *out = lbl_802339DC;
            return;
        }
        FLD(igS32, obj, 0xB0) = 1;
    }
    if (FLD(void*, obj, 0x5C) == 0) {
        *out = lbl_802339DC;
        return;
    }
    fn_8003F628(obj);
    fn_80039354(FLD(void*, obj, 0x5C), 5);
    *out = lbl_802339D8;
}

/* retail fn_8003F3B0: opens the stream (slot 0x50) on `source`, creating the
 * stream object when there is none. */
extern "C" void fn_8003F3B0(igResult* out, void* obj, void* source, igS32 mode) {
    /* The callee writes its result straight into `out`. */
    typedef void (*OpenFn)(igResult*, void*, igS32);
    if (source == 0 && FLD(void*, obj, 0x5C) == 0) {
        *out = lbl_802339DC;
        return;
    }
    if (source == 0 && FLD(void*, obj, 0x5C) != 0) {
        ((OpenFn)VF(FLD(void*, obj, 0x5C), 0x50))(out, FLD(void*, obj, 0x5C), mode);
        return;
    }
    if (FLD(void*, obj, 0x5C) == 0 && source != 0) {
        attachNewStream(obj);
        if (FLD(void*, obj, 0x5C) == 0) {
            *out = lbl_802339DC;
            return;
        }
    } else {
        ((void (*)(void*))VF(FLD(void*, obj, 0x5C), 0x54))(FLD(void*, obj, 0x5C));
        attachNewStream(obj);
    }
    fn_80039250(FLD(void*, obj, 0x5C), source);
    ((OpenFn)VF(FLD(void*, obj, 0x5C), 0x50))(out, FLD(void*, obj, 0x5C), mode);
}

extern "C" void fn_8003F5B4(void* obj) {
    if (FLD(void*, obj, 0x5C)) {
        ((void (*)(void*))VF(FLD(void*, obj, 0x5C), 0x54))(FLD(void*, obj, 0x5C));
        release(FLD(void*, obj, 0x5C));
        FLD(void*, obj, 0x5C) = 0;
    }
}

/* retail fn_8003F628: while the name at +0x14 is unset, takes it from the file
 * name part of the stream path. */
extern "C" void fn_8003F628(void* obj) {
    if (FLD(char*, obj, 0x14) != 0 && strcmp(FLD(char*, obj, 0x14), lbl_801F6D48) != 0)
        return;
    const char* path = FLD(const char*, FLD(void*, obj, 0x5C), 0xC);
    igS32 i = strlen(path) - 1;
    while (i > 0 && path[i - 1] != '/' && path[i - 1] != '\\')
        i--;
    if (lbl_802333A8 == 0) {
        void* table = fn_80046988(0x10);
        if (table)
            table = fn_8004679C(table);
        lbl_802333A8 = table;
    }
    char* name = fn_800468DC(lbl_802333A8, path + i);
    char* old = FLD(char*, obj, 0x14);
    if (old) {
        igStringHeader* h = (igStringHeader*)(old - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
    FLD(char*, obj, 0x14) = name;
}

extern "C" igResult fn_8003F844(void* obj) {
    void* list = fn_80025A9C(FLD(void*, obj, 0x100));
    addref(list);
    release(FLD(void*, obj, 0xAC));
    FLD(void*, obj, 0xAC) = list;
    release(list);
    fn_80056EA0(FLD(void*, obj, 0xAC), lbl_80232B88);
    void* meta = lbl_80232B88;
    igU32 n = fn_80056A68(meta);
    for (igU32 i = 0; i < n; i++)
        fn_8005BE88(FLD(void*, obj, 0xAC), fn_800569BC(meta, i));
    return lbl_802339D8;
}

extern "C" igResult fn_8003F950(void* self) {
    for (igS32 i = 0; i < FLD(igS32, self, 0x64); i++) {
        FLD(igS32, FLD(void**, self, 0x10)[i], 0xC) = i;
        void* item = FLD(void**, self, 0x10)[i];
        ((void (*)(void*, void*))VF(item, 0x7C))(item, self);
    }
    return lbl_802339D8;
}

extern "C" igResult fn_8003F9D8(void* self) {
    FLD(igS32, self, 0x7C) = 0;
    FLD(igS32, self, 0x84) = 0;
    FLD(igS32, self, 0x80) = 0;
    FLD(igS32, self, 0x88) = 0;
    for (igS32 i = 0; i < FLD(igS32, self, 0x64); i++) {
        void* item = FLD(void**, self, 0x10)[i];
        ((void (*)(void*, void*))VF(item, 0x80))(item, self);
    }
    return lbl_802339D8;
}

/* Meta object i of the list at +0xAC. */
static inline void* metaAt(void* obj, igS32 i) {
    return FLD(void**, FLD(void*, obj, 0xAC), 0x10)[i];
}

/* retail fn_8003FA64: builds the meta object table: 0x18-byte records, then per
 * meta object its name and a 6-byte entry per written field. */
extern "C" igResult fn_8003FA64(void* obj) {
    FLD(igS32, obj, 0x6C) = FLD(igS32, FLD(void*, obj, 0xAC), 0x8);
    FLD(igS32, obj, 0x70) = FLD(igS32, obj, 0x6C) * 0x18;

    void* nFields = fn_8002642C(FLD(void*, obj, 0x100));
    setCount(nFields, FLD(igS32, obj, 0x6C));
    igS32 i;
    for (i = 0; i < FLD(igS32, nFields, 0x8); i++)
        FLD(igS32*, nFields, 0x10)[i] = lbl_801F6D4C;
    void* nAll = fn_8002642C(FLD(void*, obj, 0x100));
    setCount(nAll, FLD(igS32, obj, 0x6C));
    for (i = 0; i < FLD(igS32, nAll, 0x8); i++)
        FLD(igS32*, nAll, 0x10)[i] = lbl_801F6D50;

    igS32 first = fn_80056B18(lbl_802337FC);
    for (i = 0; i < FLD(igS32, obj, 0x6C); i++) {
        void* meta = metaAt(obj, i);
        void* fields = FLD(void*, meta, 0x28);
        for (igS32 j = first; j < FLD(igS32, fields, 0xC); j++) {
            void* field = FLD(void**, fields, 0x8)[j];
            if (!FLD(igU8, field, 0x25)) {
                if (FLD(igU8, field, 0x26)) {
                    FLD(igS32, obj, 0x70) += 6;
                    FLD(igS32*, nFields, 0x10)[i] += 1;
                }
                FLD(igS32*, nAll, 0x10)[i] += 1;
            }
        }
        FLD(igS32, obj, 0x70) += strlen(FLD(char*, meta, 0x1C)) + 1;
        FLD(igS32, obj, 0x70) = (FLD(igS32, obj, 0x70) + 1) & ~1;
    }

    FLD(void*, obj, 0x98) =
        poolAlloc(FLD(void*, obj, 0x100), FLD(igS32, obj, 0x70), 0x10);
    igS32* record = FLD(igS32*, obj, 0x98);
    for (i = 0; i < FLD(igS32, obj, 0x6C); i++, record += 6) {
        void* meta = metaAt(obj, i);
        record[0] = (strlen(FLD(char*, meta, 0x1C)) + 2) & ~1;
        record[1] = FLD(igS32, meta, 0x10);
        record[2] = FLD(igS32, meta, 0x14);
        record[3] = FLD(igS32*, nFields, 0x10)[i];
        void* parent = FLD(void*, meta, 0x38);
        igS32 index = -1;
        for (igS32 k = 0; k < FLD(igS32, FLD(void*, obj, 0xAC), 0x8); k++) {
            if (parent == metaAt(obj, k)) {
                index = k;
                break;
            }
        }
        record[4] = index;
        record[5] = first + FLD(igS32*, nAll, 0x10)[i];
    }

    char* cursor = (char*)FLD(void*, obj, 0x98) + FLD(igS32, obj, 0x6C) * 0x18;
    if (lbl_802339EC == 0)
        fn_80066B8C();
    void* swapper16 = lbl_802339EC;
    for (i = 0; i < FLD(igS32, obj, 0x6C); i++) {
        void* meta = metaAt(obj, i);
        strcpy(cursor, FLD(char*, meta, 0x1C));
        void* fields = FLD(void*, meta, 0x28);
        cursor += FLD(igS32*, obj, 0x98)[i * 6];
        igS16* entry = (igS16*)cursor;
        for (igS32 j = first; j < FLD(igS32, fields, 0xC); j++) {
            void* field = FLD(void**, fields, 0x8)[j];
            if (FLD(igU8, field, 0x26) && !FLD(igU8, field, 0x25)) {
                entry[0] = FLD(igS16, field, 0x10);
                entry[1] = FLD(igS16, field, 0x12);
                entry[2] = FLD(igU16, field, 0x14);
                entry += 3;
            }
        }
        if (FLD(igU8, obj, 0x94))
            swapData(swapper16, cursor, FLD(igS32*, nFields, 0x10)[i] * 3);
        cursor = (char*)entry;
    }
    if (FLD(igU8, obj, 0x94))
        swapData(FLD(void*, obj, 0xB8), FLD(void*, obj, 0x98), FLD(igS32, obj, 0x6C) * 6);

    igResult result = lbl_802339D8;
    release(nAll);
    release(nFields);
    return result;
}

static inline void* metaOf(void* object) {
    return ((void* (*)(void*))VF(object, 0x4C))(object);
}

/* retail fn_8003FEF8: the table of the objects listed in lbl_802335F0: three
 * words per object, then the class names. */
extern "C" igResult fn_8003FEF8(void* obj) {
    FLD(igS32, obj, 0x74) = FLD(igS32, lbl_802335F0, 0xC);
    FLD(igS32, obj, 0x78) = FLD(igS32, obj, 0x74) * 12;
    igS32 i;
    for (i = 0; i < FLD(igS32, obj, 0x74); i++) {
        void* meta = metaOf(FLD(void**, lbl_802335F0, 0x8)[i]);
        FLD(igS32, obj, 0x78) += strlen(FLD(char*, meta, 0x1C)) + 1;
    }
    FLD(void*, obj, 0xA4) =
        poolAlloc(FLD(void*, obj, 0x100), FLD(igS32, obj, 0x78), 0x10);
    igS32* record = FLD(igS32*, obj, 0xA4);
    for (i = 0; i < FLD(igS32, obj, 0x74); i++, record += 3) {
        void* object = FLD(void**, lbl_802335F0, 0x8)[i];
        record[0] = strlen(FLD(char*, metaOf(object), 0x1C)) + 1;
        record[1] = FLD(igS32, metaOf(object), 0x10);
        record[2] = FLD(igS32, metaOf(object), 0x14);
    }
    char* cursor = (char*)FLD(void*, obj, 0xA4) + FLD(igS32, obj, 0x74) * 12;
    for (i = 0; i < FLD(igS32, obj, 0x74); i++) {
        void* meta = metaOf(FLD(void**, lbl_802335F0, 0x8)[i]);
        strcpy(cursor, FLD(char*, meta, 0x1C));
        cursor += FLD(igS32*, obj, 0xA4)[i * 3];
    }
    if (FLD(igU8, obj, 0x94))
        swapData(FLD(void*, obj, 0xB8), FLD(void*, obj, 0xA4), FLD(igS32, obj, 0x74) * 3);
    return lbl_802339D8;
}

static inline const char* entryName(void* list, igS32 i) {
    const char* name = FLD(const char*, FLD(void**, list, 0x10)[i], 0x8);
    return name ? name : lbl_801FC674;
}

/* retail fn_80040114: the string table of the list at lbl_802329D4+0x28:
 * {size, 1, count}, the lengths, then the strings. */
extern "C" igResult fn_80040114(void* obj) {
    void* list = FLD(void*, lbl_802329D4, 0x28);
    addref(list);
    FLD(igS32, obj, 0xE0) = list ? FLD(igS32, list, 0x8) : 0;
    FLD(igS32, obj, 0xD8) = FLD(igS32, obj, 0xE0) * 4 + 0xC;
    igS32 i;
    for (i = 0; i < FLD(igS32, obj, 0xE0); i++)
        FLD(igS32, obj, 0xD8) += strlen(entryName(list, i)) + 1;
    FLD(void*, obj, 0xD4) =
        poolAlloc(FLD(void*, obj, 0x100), FLD(igS32, obj, 0xD8), 0x10);
    igS32* header = FLD(igS32*, obj, 0xD4);
    igS32* lengths = header + 3;
    header[0] = FLD(igS32, obj, 0xD8);
    header[1] = 1;
    header[2] = FLD(igS32, obj, 0xE0);
    for (i = 0; i < FLD(igS32, obj, 0xE0); i++)
        lengths[i] = strlen(entryName(list, i)) + 1;
    char* cursor = (char*)(lengths + FLD(igS32, obj, 0xE0));
    for (i = 0; i < FLD(igS32, obj, 0xE0); i++) {
        strcpy(cursor, entryName(list, i));
        cursor += lengths[i];
    }
    if (FLD(igU8, obj, 0x94))
        swapData(FLD(void*, obj, 0xB8), FLD(void*, obj, 0xD4), FLD(igS32, obj, 0xE0) + 3);
    igResult result = lbl_802339D8;
    release(list);
    return result;
}

static inline const char* stringAt(void* obj, igS32 i) {
    return FLD(const char*, FLD(void**, FLD(void*, obj, 0x18), 0x10)[i], 0x14);
}

/* retail fn_8004033C: the string table of the list at +0x18, same layout. */
extern "C" igResult fn_8004033C(void* obj) {
    void* list = FLD(void*, obj, 0x18);
    igS32 n;
    if (list && (n = FLD(igS32, list, 0x8)) > 0) {
        FLD(igU8, obj, 0xBD) = 1;
        igS32 size = (n + 3) * 4;
        FLD(igS32, obj, 0xCC) = size;
        igS32 i;
        for (i = 0; i < n; i++)
            FLD(igS32, obj, 0xCC) += strlen(stringAt(obj, i)) + 1;
        FLD(void*, obj, 0xC8) =
            poolAlloc(FLD(void*, obj, 0x100), FLD(igS32, obj, 0xCC), 0x10);
        FLD(igS32*, obj, 0xC8)[0] = FLD(igS32, obj, 0xCC);
        FLD(igS32*, obj, 0xC8)[1] = 1;
        FLD(igS32*, obj, 0xC8)[2] = n;
        igS32* lengths = FLD(igS32*, obj, 0xC8) + 3;
        for (i = 0; i < n; i++)
            lengths[i] = strlen(stringAt(obj, i)) + 1;
        char* cursor = (char*)FLD(void*, obj, 0xC8) + size;
        for (i = 0; i < n; i++) {
            strcpy(cursor, stringAt(obj, i));
            cursor += strlen(cursor) + 1;
        }
        if (FLD(igU8, obj, 0x94))
            swapData(FLD(void*, obj, 0xB8), FLD(void*, obj, 0xC8), n + 2);
    } else {
        FLD(igU8, obj, 0xBD) = 0;
    }
    return lbl_802339D8;
}
