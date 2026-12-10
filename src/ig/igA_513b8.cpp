// Engine unit .text 0x800513B8..0x800519B0: prints the block statistics of the
// current memory pool and renames the objects of a collection
// (fn_800513B8, fn_8005180C).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern char lbl_801F8DB8[];
extern char lbl_801F94AC[];
}

extern "C" igS32 fn_800326DC(void* object);
extern "C" igS32 fn_8003626C(void* object, igS32 index);
extern "C" igS32 fn_8004C1A4(igS32 size);
extern "C" void fn_8005E220(const char* format, ...);
extern "C" void fn_8005E4F8();
extern "C" igS32 fn_8006CAC8(igU32 arg);
extern "C" igS32 fn_8006CC28(igU32 arg0, igS32 arg1);
extern "C" igS32 fn_8006CEB8(igU32 arg0, igS32 arg1);
extern "C" void fn_8007B464(void* base, igS32 count, igS32 size, ...);
extern "C" void* memset(void* dst, igS32 value, igU32 size);
extern "C" int sprintf(char* buffer, const char* format, ...);
extern "C" char* strncpy(char* dst, const char* src, igU32 count);
extern "C" igS32 fn_80051390(const char** a, const char** b);

// Seven arguments after the object: per-block statistics (start, size, ...).
typedef void (*PoolStatsFn)(void*, igS32, igS32, igS32, igS32*, igS32*, igS32*, igS32*);
// Hidden result pointer, object, then the two arguments.
typedef void (*ResultFn2)(void*, void*, void*);
typedef void (*ResultFn1)(void*, void*);

extern "C" void fn_800513B8(void** collection, void* arg1) {
    const char* names = lbl_801F8DB8;
    void* pool = (void*)lbl_802329D0->_54;
    igS32 sp60;
    igS32 sp5C;
    igS32 sp58;
    igS32 sp54;
    char sp64[0x100];
    char sp134[0x100];
    if (pool != 0) {
        if (lbl_802329D0->_74 != 0) {
            igU32 blocks = *(igU32*)((char*)pool + 0x30);
            if (blocks != 0) {
                igS32 count = fn_8006CAC8(blocks);
                igS32 size = count * 4;
                igS32 next = 0;
                igS32* array = (igS32*)fn_8004C1A4(size);
                memset(array, 0, (igU32)size);
                fn_8005E220(names + 0x52C);
                fn_8005E4F8();
                igS32 i = 0;
                igS32 offset = 0;
                while (i < count && next != -1) {
                    array[offset / 4] = fn_8006CC28(blocks, next);
                    next = fn_8006CEB8(blocks, next);
                    offset += 4;
                    i++;
                }
                fn_8007B464(array, count, 4, &fn_80051390);
                igS32 j = 0;
                igS32 offset2 = 0;
                while (j < count) {
                    igS32 block = array[offset2 / 4];
                    (*(PoolStatsFn*)((char*)*(void***)pool + 0x78))(
                        pool, 0, -1, block, &sp60, &sp5C, &sp58, &sp54);
                    sprintf(sp134, names + 0x584, block);
                    fn_8005E220(names + 0x588, sp134, sp60, sp5C, sp58, sp54);
                    fn_8005E4F8();
                    j++;
                    offset2 += 4;
                }
            }
        }
        if (lbl_802329D0->_73 != 0) {
            void* sp50 = 0;
            igS32 sp4C = 0;
            igS32 sp48 = 0;
            igS32 sp44 = 0;
            igS32 sp40 = 0;
            igS32* sp3C = 0;
            igS32* sp38 = 0;
            igS32 sp34 = 0;
            igS32 sp30 = 0;
            igS32 spB4[0x20];
            (*(PoolStatsFn*)((char*)*(void***)pool + 0x74))(
                pool, 0, -1, (igS32)&sp50, (igS32*)((char*)&spB4), &sp4C, &sp48, &sp44);
            igS32 k = 0;
            do {
                if (spB4[k] != 0) {
                    sprintf(sp64, names + 0x5A8, fn_8003626C(pool, k));
                    fn_8005E220(names + 0x5AC, sp64, spB4[k]);
                    fn_8005E4F8();
                }
                k++;
            } while (k < 0x20);
            fn_8005E220(names + 0x5C0, sp50, sp4C, sp48, sp44, sp40, sp34, sp30);
            fn_8005E4F8();
        }
    }
    for (igS32 i = 0; i < 0x27; i++) {
        void* object = ((igObjectVt2*)collection)->v0x008(collection, (void*)i);
        if (object == 0)
            continue;
        void* meta = ((igObjectVt0*)object)->v0x134();
        if (meta == 0)
            continue;
        igS32 found = 0;
        for (igS32 j = 0; j < i; j++) {
            void* other = ((igObjectVt2*)collection)->v0x008(collection, (void*)j);
            if (other != 0 && ((igObjectVt0*)other)->v0x134() == meta) {
                found = 1;
                break;
            }
        }
        if (found)
            continue;
        if (lbl_802329D0->_72 != 0 && (igS32)((igObjectVt0*)meta)->v0x080() > 0)
            ((igObjectVt0*)meta)->v0x0A0();
        ((igObjectVt0*)meta)->v0x054();
    }
    for (igS32 i = 0; i < 0x27; i++) {
        void* object = ((igObjectVt2*)collection)->v0x008(collection, (void*)i);
        if (object != 0 && ((igObjectVt0*)object)->v0x134() != 0)
            ((igObjectVt*)object)->v0x138((void*)0);
    }
    lbl_802329D0->_54 = 0;
}

extern "C" void fn_8005180C(void** collection, void* arg1) {
    for (igS32 i = 0; i < 0x27; i++) {
        void* object = ((igObjectVt2*)collection)->v0x008(collection, (void*)i);
        if (object == 0)
            continue;
        void* meta = ((igObjectVt0*)object)->v0x134();
        if (meta == 0)
            continue;
        igS32 found = 0;
        for (igS32 j = 0; j < i; j++) {
            void* other = ((igObjectVt2*)collection)->v0x008(collection, (void*)j);
            if (other != 0 && ((igObjectVt0*)other)->v0x134() == meta) {
                found = 1;
                break;
            }
        }
        if (found || meta == 0)
            continue;
        char name[0x108];
        char* src;
        if (i == 0)
            src = (char*)lbl_802329D0 + 0x20C;
        else if (i == 3)
            src = (char*)lbl_802329D0 + 0x28C;
        else
            src = 0;
        if (src != 0)
            strncpy(name, src, 0xFF);
        else
            name[0] = 0;
        if (name[0] == 0)
            sprintf(name, lbl_801F94AC, ((igObjectVt2*)collection)->v0x014(collection, (void*)i));
        if (fn_800326DC(meta) != 0) {
            void* result;
            (*(ResultFn2*)((char*)*(void***)meta + 0xA4))(&result, meta, name);
        }
    }
}
