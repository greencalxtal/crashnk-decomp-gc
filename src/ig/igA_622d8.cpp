// Engine unit .text 0x800622D8..0x800627B4: resolves a meta entry and swaps
// its name into a caller slot (fn_800622D8), and rebuilds a stream's name list
// from the entry's array (fn_80062454) (2 functions).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802333A8;
extern char* lbl_801FC674;
void* fn_800633C4(void* self, igS32 id, const char* name, igU8 create);
void fn_80062EF4(void* self, igS32 id, const char* name, void* value);
void fn_8006BD54(void* block, void* chunk);
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32);
void* fn_800468DC(void* pool, const char* text);
void* fn_8005A8B4(void* self);
void* fn_8006AF4C(void*);
void fn_8006AC88(void* a, igS32 n, void* b);
void fn_8006A5D0(void* stream, const char* text);
void fn_8006A66C(void* stream, const char* text, igS32 len, igU32 textLen);
void fn_8006AE88(void* stream);
void fn_8002D680(void** out, void* list, igS32 index);
igU32 strlen(const char* s);
}

static inline void ensurePool() {
    if (!lbl_802333A8) {
        igU32 v = fn_80046988(0x10);
        if (v)
            v = fn_8004679C(v);
        lbl_802333A8 = (void*)v;
    }
}

static inline char* intern(const char* text) {
    ensurePool();
    return (char*)fn_800468DC(lbl_802333A8, text);
}

static inline void releaseString(char* s) {
    if (!s)
        return;
    igStringHeader* h = (igStringHeader*)(s - 8);
    if (--h->count == 0)
        fn_8006BD54(h->block, h);
}

extern "C" igS32 fn_800622D8(void* self, igS32 id, const char* name, char** out,
                             const char* srcName, igU8 flag) {
    void* entry = fn_800633C4(self, id, name, 0);
    if (entry) {
        char* s = *(char**)((char*)*(void**)((char*)entry + 0xC) + 8);
        if (!s)
            s = lbl_801FC674;
        char* n = intern(s);
        releaseString(*out);
        *out = n;
    } else {
        char* n = intern(srcName);
        releaseString(*out);
        *out = n;
        if (flag)
            fn_80062EF4(self, id, name, (void*)srcName);
    }
    return entry != 0;
}

struct NameList {
    igU8 _00[8];
    igS32 count;   // +8
    igU8 _0C[4];
    char** data;   // +0x10
};

extern "C" igS32 fn_80062454(void* self, igS32 id, const char* name, NameList* list,
                             igU8 flag) {
    void* entry = fn_800633C4(self, id, name, 0);
    if (entry) {
        fn_8006AC88(*(void**)((char*)entry + 0xC), 0x2C, list);
        void* pool = fn_8005A8B4(self);
        void* stream = fn_8006AF4C(pool);
        igS32 off = 0;
        for (igS32 i = 0; i < list->count; i++) {
            char* elem;
            fn_8002D680((void**)&elem, list, i);
            fn_8006A5D0(stream, elem);
            releaseString(elem);
            fn_8006AE88(stream);
            char* s = *(char**)((char*)stream + 8);
            if (!s)
                s = lbl_801FC674;
            char* n = s ? intern(s) : 0;
            if (list->count != 0 && i >= 0 && i < list->count) {
                char** data = list->data;
                if (n)
                    (*(igS32*)(n - 4))++;
                releaseString(data[i]);
                data[i] = n;
            }
            releaseString(n);
        }
        if (stream)
            ((igObject*)stream)->release();
    } else if (flag) {
        void* pool = fn_8005A8B4(self);
        igS32 count = list->count;
        void* stream = fn_8006AF4C(pool);
        if (count) {
            char* first;
            fn_8002D680((void**)&first, list, 0);
            fn_8006A5D0(stream, first);
            releaseString(first);
        }
        for (igS32 i = 1; i < count; i++) {
            fn_8006A66C(stream, ",", *(igS32*)((char*)stream + 0xC), strlen(","));
            char* elem;
            fn_8002D680((void**)&elem, list, i);
            fn_8006A66C(stream, elem, *(igS32*)((char*)stream + 0xC), strlen(elem));
            releaseString(elem);
        }
        char* s = *(char**)((char*)stream + 8);
        if (!s)
            s = lbl_801FC674;
        fn_80062EF4(self, id, name, s);
        if (stream)
            ((igObject*)stream)->release();
    }
    return entry != 0;
}
