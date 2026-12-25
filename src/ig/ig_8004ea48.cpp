// ig unit .text 0x8004EA48-0x8004F5F8: twelve helpers that take an object from a virtual slot of self, write a
// 0x10 record through fn_80036D40 and hand it to the 0xE8 slot of self, then fn_80036E50 (fn_8004EA48 to fn_8004F544).
// The words past r10 are stack arguments, the trailing parameters of each function.
#include "ig/ig_object.h"

#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" unsigned long strlen(const char* s);
extern "C" igU32 fn_8004B34C(void* p);
extern "C" void fn_80036D40(void* out, igS32 a, void* obj, igU32 h, igU32 m, igS32 p8, igS32 p9, igS32 p10, igS32 p11, igS32 p12, igS32 p13);
extern "C" void fn_80036E50(void* out, igS32 value);

extern "C" void* fn_8004EA48(void* self, igU32 a, igU32 b, void* c, igU32 d, igU32 e, igU32 f, igU32 g, igU32 h) {
    void* obj = ((void* (*)(void*))VFN(self, 0xB8))(self);
    if (obj) {
        igU8 tmp[0x10];
        fn_80036D40(tmp, 1, obj, a, (igU16)b, d, 0, 0, e, f, g);
        ((void (*)(void*, void*, void*, igU32))VFN(self, 0xE8))(self, tmp, c, h + 1);
        fn_80036E50(tmp, -1);
    }
    return obj;
}

extern "C" void* fn_8004EB10(void* self, igU32 a, igU32 b, void* c, igU32 d, igU32 e, igU32 f, igU32 g, igU32 h) {
    void* obj = ((void* (*)(void*))VFN(self, 0xBC))(self);
    if (obj) {
        igU16 m = (igU16)((igU32 (*)(void*))VFN(self, 0x8C))(self);
        igU8 tmp[0x10];
        fn_80036D40(tmp, 1, obj, a * b, m, d, 0, 0, e, f, g);
        ((void (*)(void*, void*, void*, igU32))VFN(self, 0xE8))(self, tmp, c, h + 1);
        fn_80036E50(tmp, -1);
    }
    return obj;
}

extern "C" void* fn_8004EBEC(void* self, igU32 a, igU32 b, igU32 c, igU32 d, igU32 e, igU32 f, igU32 g, igU32 h, igU32 h2) {
    void* obj = ((void* (*)(void*))VFN(self, 0xC0))(self);
    if (obj) {
        igU8 tmp[0x10];
        fn_80036D40(tmp, 1, obj, a * b, (igU16)c, e, 0, 0, f, g, h);
        ((void (*)(void*, void*, igU32, igU32))VFN(self, 0xE8))(self, tmp, d, h2 + 1);
        fn_80036E50(tmp, -1);
    }
    return obj;
}

extern "C" void* fn_8004ECB8(void* self, void* a, igU32 b, void* c, igU32 d, igU32 e, igU32 f, igU32 g, igU32 h) {
    if (a) {
        igU32 m = (igU16)((igU32 (*)(void*))VFN(self, 0x8C))(self);
        igU32 hash = fn_8004B34C(a);
        igU8 tmp[0x10];
        fn_80036D40(tmp, 3, a, hash, m, d, 0, 0, e, f, g);
        ((void (*)(void*, void*, void*, igU32))VFN(self, 0xE8))(self, tmp, c, h + 1);
        fn_80036E50(tmp, -1);
    }
    void* result = ((void* (*)(void*, void*, igU32))VFN(self, 0xC4))(self, a, b);
    if (result) {
        igU32 m = (igU16)((igU32 (*)(void*))VFN(self, 0x8C))(self);
        igU8 tmp[0x10];
        fn_80036D40(tmp, 1, result, b, m, d, 0, 0, e, f, g);
        ((void (*)(void*, void*, void*, igU32))VFN(self, 0xE8))(self, tmp, c, h + 1);
        fn_80036E50(tmp, -1);
    }
    return result;
}

extern "C" void* fn_8004EE1C(void* self, void* a, igU32 b, igU32 c, void* d, igU32 e, igU32 f, igU32 g, igU32 h, igU32 h2) {
    if (a) {
        igU32 hash = fn_8004B34C(a);
        igU8 tmp[0x10];
        fn_80036D40(tmp, 3, a, hash, 0, e, 0, 0, f, g, h);
        ((void (*)(void*, void*, void*, igU32))VFN(self, 0xE8))(self, tmp, d, h2 + 1);
        fn_80036E50(tmp, -1);
    }
    void* result = ((void* (*)(void*, void*, igU32, igU32))VFN(self, 0xC8))(self, a, b, c);
    if (result) {
        igU8 tmp[0x10];
        fn_80036D40(tmp, 1, result, b, (igU16)c, e, 0, 0, f, g, h);
        ((void (*)(void*, void*, void*, igU32))VFN(self, 0xE8))(self, tmp, d, h2 + 1);
        fn_80036E50(tmp, -1);
    }
    return result;
}

extern "C" void* fn_8004EF60(void* self, const char* a, igU32 b, igU32 c, igU32 d, igU32 e, igU32 f, igU32 g) {
    void* obj = ((void* (*)(void*))VFN(self, 0xCC))(self);
    if (obj) {
        igU16 m = (igU16)((igU32 (*)(void*))VFN(self, 0x8C))(self);
        igU32 len = strlen(a);
        igU8 tmp[0x10];
        fn_80036D40(tmp, 1, obj, len + 1, m, c, 0, 0, d, e, f);
        ((void (*)(void*, void*, igU32, igU32))VFN(self, 0xE8))(self, tmp, b, g + 1);
        fn_80036E50(tmp, -1);
    }
    return obj;
}

extern "C" void* fn_8004F048(void* self, const char* a, igU32 b, igU32 c, igU32 d, igU32 e, igU32 f, igU32 g, igU32 h) {
    void* obj = ((void* (*)(void*))VFN(self, 0xD0))(self);
    if (obj) {
        igU32 len = strlen(a);
        igU8 tmp[0x10];
        fn_80036D40(tmp, 1, obj, len + 1, (igU16)b, d, 0, 0, e, f, g);
        ((void (*)(void*, void*, igU32, igU32))VFN(self, 0xE8))(self, tmp, c, h + 1);
        fn_80036E50(tmp, -1);
    }
    return obj;
}

extern "C" void fn_8004F11C(igResult* out, void* obj, igU32 count, igU32* arr, void** pobj, void* e, igU32 f, igU32 g, igU32 h, igU32 h2, igU32 h3) {
    igResult ret;
    ((void (*)(igResult*, void*))VFN(obj, 0xD4))(&ret, obj);
    if ((igU16)count != 0 && arr && pobj && ret.value == lbl_802339D8.value) {
        igU32 sum = 0;
        for (igU32 i = 0; i < (igU16)count; i++) {
            sum += arr[i];
        }
        igU32 m = (igU16)((igU32 (*)(void*))VFN(obj, 0x8C))(obj);
        igU8 tmp[0x10];
        fn_80036D40(tmp, 1, *pobj, sum, m, f, 0, 0, g, h, h2);
        ((void (*)(void*, void*, void*, igU32))VFN(obj, 0xE8))(obj, tmp, e, h3 + 1);
        fn_80036E50(tmp, -1);
    }
    *out = ret;
}

extern "C" void fn_8004F250(igResult* out, void* obj, igU32 count, igU32* arr, void** pobj, void* unused, igU32 f, igU32 g, igU32 h, igU32 h2, igU32 h3, igU32 h4) {
    igResult ret;
    ((void (*)(igResult*, void*))VFN(obj, 0xD8))(&ret, obj);
    if ((igU16)count != 0 && arr && pobj && ret.value == lbl_802339D8.value) {
        igU32 sum = 0;
        for (igU32 i = 0; i < (igU16)count; i++) {
            sum += arr[i];
        }
        igU8 tmp[0x10];
        fn_80036D40(tmp, 1, *pobj, sum, 0, g, 0, 0, h, h2, h3);
        ((void (*)(void*, void*, igU32, igU32))VFN(obj, 0xE8))(obj, tmp, f, h4 + 1);
        fn_80036E50(tmp, -1);
    }
    *out = ret;
}

extern "C" void fn_8004F368(void* self, igU32 count, void** arr, void* c, igU32 d, igU32 e, igU32 f, igU32 g, igU32 h) {
    ((void (*)(void*))VFN(self, 0xDC))(self);
    if (count != 0 && arr != 0) {
        void* obj = arr[0];
        igU32 sum = 0;
        for (igU32 i = 0; i < count; i++) {
            if (arr[i]) {
                sum += fn_8004B34C(arr[i]);
            }
        }
        igU8 tmp[0x10];
        fn_80036D40(tmp, 3, obj, sum, 0, d, 0, 0, e, f, g);
        ((void (*)(void*, void*, void*, igU32))VFN(self, 0xE8))(self, tmp, c, h + 1);
        fn_80036E50(tmp, -1);
    }
}

extern "C" void* fn_8004F46C(void* self, igU32 a, igU32 b, igU32 c, igU32 d, igU32 e, igU32 f, igU32 g) {
    void* obj = ((void* (*)(void*))VFN(self, 0xE0))(self);
    if (obj) {
        igU16 m = (igU16)((igU32 (*)(void*))VFN(self, 0x8C))(self);
        igU8 tmp[0x10];
        fn_80036D40(tmp, 1, obj, a, m, c, 0, 0, d, e, f);
        ((void (*)(void*, void*, igU32, igU32))VFN(self, 0xE8))(self, tmp, b, g + 1);
        fn_80036E50(tmp, -1);
    }
    return obj;
}

extern "C" void fn_8004F544(void* self, void* ptr, igU32 b, igU32 c, igU32 d, igU32 e, igU32 f, igU32 g) {
    if (ptr) {
        igU8 tmp[0x10];
        fn_80036D40(tmp, 3, ptr, 0, 0, c, 0, 0, d, e, f);
        ((void (*)(void*, void*, igU32, igU32))VFN(self, 0xE8))(self, tmp, b, g + 1);
        fn_80036E50(tmp, -1);
    }
    ((void (*)(void*, void*))VFN(self, 0xE4))(self, ptr);
}
