// ig unit .text 0x8014DAD4..0x8014DCC8: list append (fn_8014DAD4, fn_8014DB00) and two lookups (fn_8014DBC8, fn_8014DC48).

#include "ig/ig_twins.h"

extern "C" igObject* fn_8014DCD8(int pool);
extern "C" void* fn_8005A8B4(void* self);
extern "C" void fn_8005B9F8(void* list, void* value);

static void addRef(igObject* o) {
    if (o)
        o->_refCount++;
}

static void releaseRef(igObject* o) {
    o->_refCount--;
    if ((o->_refCount & 0x7FFFFF) == 0)
        fn_800590E4(o);
}

extern "C" void fn_8014DB00(void* self, void* a, void* b, igObject* c) {
    igObject* x = fn_8014DCD8((int)fn_8005A8B4(self));
    *(void**)((char*)x + 8) = a;
    *(void**)((char*)x + 0xC) = b;
    addRef(c);
    igObject* old = *(igObject**)((char*)x + 0x10);
    if (old)
        releaseRef(old);
    *(igObject**)((char*)x + 0x10) = c;
    fn_8005B9F8(*(void**)((char*)self + 8), x);
    releaseRef(x);
}

extern "C" void fn_8014DAD4(void* self, void* a, void* b) {
    fn_8014DB00(self, 0, a, (igObject*)b);
}

extern "C" igS32 fn_8014DBC8(void* self, igU32 key, igU32 flag) {
    if ((flag & 0xFF) == 0)
        return 0;
    char* list = *(char**)((char*)self + 8);
    igS32 n = *(igS32*)(list + 8);
    char** arr = *(char***)(list + 0x10);
    for (igS32 i = 0; i < n; i++) {
        char* e = arr[i];
        if (*(igU32*)(e + 8) == key) {
            void* o = *(void**)(e + 0x10);
            void (*fn)(void*) = *(void (**)(void*))(*(char**)o + 0x50);
            fn(o);
            return 1;
        }
    }
    return 0;
}

extern "C" igS32 fn_8014DC48(void* self, igU32 unused, igU32 key, igU32 flag) {
    if ((flag & 0xFF) == 0)
        return 0;
    char* list = *(char**)((char*)self + 8);
    igS32 n = *(igS32*)(list + 8);
    char** arr = *(char***)(list + 0x10);
    for (igS32 i = 0; i < n; i++) {
        char* e = arr[i];
        if (*(igU32*)(e + 0xC) == key) {
            void* o = *(void**)(e + 0x10);
            void (*fn)(void*) = *(void (**)(void*))(*(char**)o + 0x50);
            fn(o);
            return 1;
        }
    }
    return 0;
}
