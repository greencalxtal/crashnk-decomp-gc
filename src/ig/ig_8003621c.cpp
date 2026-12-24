// ig unit .text 0x8003621C-0x80036CDC: string-slot lookups, file open/read
// wrappers around the sub-objects at +0x44/+0x54, directory load and the
// interning of the extension/name tables into the string table at +0x28.
#include "ig/ig_object.h"
#include "string.h"

#define VFN(obj, off) (*(void**)((igU8*)*(void**)(obj) + (off)))
#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" igS32 fn_8006CC28(void* table, igS32 index);
extern "C" igU32 fn_8004710C(void* self);
extern "C" void fn_80036CDC(void* info);
extern "C" void fn_80036E50(void* info, igS32 flag);
extern "C" void fn_8005E220(const char* format, ...);
extern "C" void fn_8005E4F8();
extern "C" void* fn_8005A8B4(void* self);
extern "C" void* fn_800440B8(void* pool);
extern "C" void fn_800282F4(void* vec, igS32 n, igS32 elem);
/* The callee reads three arguments; retail also clears r6 here. */
extern "C" igS32 fn_8002B370(void* dir, void* obj, const char* name, igS32 unused);
extern "C" void fn_8006C978(void* table, igS32 value);
extern "C" void fn_8006C980(void* table, igS32 value);
extern "C" void fn_8006C988(void* table);
extern "C" igS32 fn_8006CD3C(void* table, const char* s);
extern "C" igResult lbl_802339D8;
extern "C" igResult lbl_802339DC;
extern "C" char lbl_80232CA0[];
extern "C" char* lbl_801F4AF0[];
extern "C" char lbl_801F4A68[];

/* The 0x90-byte request record built by fn_80036CDC; word 0 is its type. */
struct Request {
    igS32 type;
    igU8  _04[0x90 - 4];
};

/* Array header: count at +8, capacity at +0xC. */
struct CountedList {
    igU8  _00[8];
    igS32 count;
    igS32 capacity;
};

static inline void setCount(CountedList* list, igS32 n) {
    if (n >= 0) {
        if (n <= list->capacity)
            list->count = n;
        else
            fn_800282F4(list, n, 1);
    }
}

#define SLOT_LOOKUP(NAME, LIMIT, OFF)                              \
    extern "C" igS32 NAME(void* self, igS32 index) {               \
        if (index >= 0 && index < (LIMIT) &&                       \
            FLD(igS32, self, (OFF) + index * 4) != -1)             \
            return fn_8006CC28(FLD(void*, self, 0x28),             \
                               FLD(igS32, self, (OFF) + index * 4)); \
        return 0;                                                  \
    }

SLOT_LOOKUP(fn_8003621C, 0x20, 0x58)
SLOT_LOOKUP(fn_8003626C, 0x20, 0xDC)
SLOT_LOOKUP(fn_800362BC, 0x20, 0x15C)
SLOT_LOOKUP(fn_8003630C, 0x10, 0x1DC)
SLOT_LOOKUP(fn_8003635C, 0x40, 0x21C)

/* vtable +0x94 splits `path` into directory and name; +0x64 of the object at
 * +0x54 then takes the pieces. */
typedef igResult (*SplitFn)(void* self, const char* path, char* dir, igS32 dirMax, char** dirOut,
                            char* name, igS32 nameMax, char** nameOut);

extern "C" igResult fn_800363AC(void* self, const char* path, igU32 a, igU32 b, igU32 c) {
    char dir[0x100];
    char name[0x100];
    char* dirOut;
    char* nameOut;
    igResult result = ((SplitFn)VFN(self, 0x94))(self, path, dir, 0xFF, &dirOut, name, 0xFF, &nameOut);
    void* obj = FLD(void*, self, 0x54);
    ((igResult (*)(void*, const char*, char*, char*, char*, char*, igU32, igU32, igU32))VFN(obj, 0x64))(
        obj, path, dir, dirOut, name, nameOut, a, b, c);
    return result;
}

typedef igResult (*OpenFn)(void* self, igU32 a, igU32 b, igU32 c, igU32* d, igU32 e, igU32 f, igS32* g);

extern "C" igResult fn_80036460(void* self, igU32 a, igU32 b, igU32 c, igU32* d, igU32 e, igU32 f, igS32* g) {
    char* stats = lbl_80232CA0;
    igResult result;
    if ((igU8)fn_8004710C(FLD(void*, self, 0x44))) {
        void* first = FLD(void*, self, 0x44);
        result = ((OpenFn)VFN(first, 0x60))(first, a, b, c, d, e, f, g);
        if (result.value == lbl_802339DC.value &&
            (igU8)((igU32 (*)(void*))VFN(FLD(void*, self, 0x54), 0x58))(FLD(void*, self, 0x54))) {
            void* second = FLD(void*, self, 0x54);
            result = ((OpenFn)VFN(second, 0x60))(second, a, b, c, d, e, f, g);
            first = FLD(void*, self, 0x44);
            ((void (*)(void*, igU32, igU32, igU32, igU32, igS32))VFN(first, 0x68))(first, a, b, *d, e, *g);
            FLD(igS32, stats, 0x20C)++;
        } else {
            FLD(igS32, stats, 0x210)++;
        }
    } else {
        void* second = FLD(void*, self, 0x54);
        result = ((OpenFn)VFN(second, 0x60))(second, a, b, c, d, e, f, g);
        FLD(igS32, stats, 0x20C)++;
    }
    FLD(igS32, stats, 0x208)++;
    return result;
}

typedef igResult (*StatFn)(void* self, const void* name, Request* request);

extern "C" void fn_80036600(void* self, const char* name) {
    Request request;
    fn_80036CDC(&request);
    igResult result = ((StatFn)VFN(self, 0x60))(self, name, &request);
    if (result.value != lbl_802339D8.value) {
        fn_80036E50(&request, -1);
    } else {
        char* path = (char*)self + 0x31C;
        ((void (*)(void*, Request*, char*, igS32))VFN(self, 0x8C))(self, &request, path, 0x2003);
        igS32 length = strlen(path);
        /* Prints the text in pieces of 0x80 characters. */
        for (igS32 i = 0; i < length; i += 0x80) {
            char saved = FLD(char, self, 0x39C + i);
            FLD(char, self, 0x39C + i) = 0;
            fn_8005E220((char*)self + i + 0x31C);
            fn_8005E4F8();
            FLD(char, self, 0x39C + i) = saved;
        }
        fn_80036E50(&request, -1);
    }
}

extern "C" void fn_800366F0(void* self) {
    for (igS32 id = 0; id != -1; id = ((igS32 (*)(void*, igS32))VFN(self, 0x7C))(self, id))
        ((void (*)(void*, igS32))VFN(self, 0x98))(self, id);
}

extern "C" void fn_80036764(void* self) {
    igS32 count = FLD(igS32, FLD(void*, self, 0x4C), 8);
    Request request;
    fn_80036CDC(&request);
    for (igS32 i = 0; i < count; i++) {
        igS32 id = FLD(igS32*, FLD(void*, self, 0x4C), 0x10)[i];
        if (id != -1) {
            igResult result = ((StatFn)VFN(self, 0x60))(self, (const void*)id, &request);
            if (result.value != lbl_802339DC.value && request.type != 3 && request.type != 8 &&
                request.type != 2 && request.type != 7)
                ((void (*)(void*, igS32))VFN(self, 0x98))(self, id);
        }
    }
    fn_80036E50(&request, -1);
}

/* Loads `self` through the directory of its pool: flag bit 1 is forced on and
 * the list at +0x48 opened to its capacity while the directory works. */
extern "C" igResult fn_80036850(void* self, void* arg) {
    igU32 flags = FLD(igU32, self, 8);
    FLD(igU32, self, 8) = flags | 2;
    igU32 wasSet = (flags >> 1) & 1;
    if (!(FLD(igU32, self, 8) & 4))
        ((void (*)(void*))VFN(self, 0xA8))(self);
    igObject* dir = (igObject*)fn_800440B8(fn_8005A8B4(self));
    CountedList* list = FLD(CountedList*, self, 0x48);
    igS32 saved = list->count;
    setCount(list, list->capacity);
    fn_8002B370(dir, self, lbl_801F4AF0[0], 0);
    igResult result;
    result.value = ((igU32 (*)(void*, void*))VFN(dir, 0x64))(dir, arg);
    setCount(FLD(CountedList*, self, 0x48), saved);
    if (dir)
        dir->release();
    if (wasSet)
        FLD(igU32, self, 8) |= 2;
    else
        FLD(igU32, self, 8) &= ~2;
    return result;
}

/* Splits every path of the NULL-separated groups of the list; when there is no
 * list, bit 1 of the flags stays set (retail behaviour). */
extern "C" void fn_800369B0(void* self) {
    void* source = FLD(void*, self, 0x40);
    igS32 count = ((igS32 (*)(void*))VFN(source, 0x50))(source);
    char* nameOut = 0;
    char* dirOut = 0;
    igU32 flags = FLD(igU32, self, 8);
    FLD(igU32, self, 8) = flags | 2;
    igU32 wasSet = (flags >> 1) & 1;
    source = FLD(void*, self, 0x40);
    const char** path = ((const char** (*)(void*))VFN(source, 0x58))(source);
    if (path) {
        char dir[0x100];
        char name[0x100];
        for (igS32 i = 0; i < count; i++) {
            for (; *path; path++)
                ((SplitFn)VFN(self, 0x94))(self, *path, dir, 0xFF, &dirOut, name, 0xFF, &nameOut);
            path++;
        }
        FLD(igU32, self, 8) |= 4;
        if (wasSet)
            FLD(igU32, self, 8) |= 2;
        else
            FLD(igU32, self, 8) &= ~2;
    }
}

/* Forwarders to the object at +0x54: the arguments pass through untouched. */
extern "C" igU32 fn_80036AC0(void* self, igU32 a, igU32 b, igU32 c, igU32 d, igU32 e) {
    void* obj = FLD(void*, self, 0x54);
    return ((igU32 (*)(void*, igU32, igU32, igU32, igU32, igU32))VFN(obj, 0x68))(obj, a, b, c, d, e);
}

extern "C" igU32 fn_80036AF0(void* self, igU32 a, igU32 b, igU32 c, igU32 d, igU32 e) {
    void* obj = FLD(void*, self, 0x54);
    return ((igU32 (*)(void*, igU32, igU32, igU32, igU32, igU32))VFN(obj, 0x6C))(obj, a, b, c, d, e);
}

#define INTERN(OFF, TABLE, N)                                          \
    {                                                                  \
        const char** names = (const char**)(lbl_801F4A68 + (TABLE));   \
        for (igS32 i = 0; i < (N); i++)                                \
            FLD(igS32, self, (OFF) + i * 4) =                          \
                fn_8006CD3C(FLD(void*, self, 0x28), names[i]);         \
    }

extern "C" void fn_80036B20(void* self) {
    FLD(igU8, self, 0x2320) = 0;
    FLD(igU8, self, 0x241F) = 0;
    FLD(igU8, self, 0x2424) = 0;
    FLD(igU8, self, 0x2523) = 0;
    if (lbl_802329D0) {
        FLD(igU32, self, 0x0C) = lbl_802329D0->_7C;
        FLD(igU32, self, 0x10) = lbl_802329D0->_80;
        FLD(igU32, self, 0x14) = lbl_802329D0->_84;
        FLD(igU32, self, 0x18) = lbl_802329D0->_88;
    }
    fn_8006C978(FLD(void*, self, 0x28), 0x1000);
    fn_8006C980(FLD(void*, self, 0x28), 0x100);
    fn_8006C988(FLD(void*, self, 0x28));
    memset((char*)self + 0x58, 0xFF, 0x80);
    memset((char*)self + 0xDC, 0xFF, 0x80);
    memset((char*)self + 0x15C, 0xFF, 0x80);
    memset((char*)self + 0x1DC, 0xFF, 0x40);
    memset((char*)self + 0x21C, 0xFF, 0x100);
    INTERN(0xDC, 0x180, 0x20)
    INTERN(0x15C, 0x2F4, 0x20)
    INTERN(0x1DC, 0x3B0, 0x10)
    INTERN(0x21C, 0x438, 0x40)
}
