// ig unit .text 0x80031F3C-0x800320B0: object creation through the registered
// class, and the default-value slot of a temporary 0x38-byte object.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80232C80;
extern void* lbl_801F48E4[];
extern void* lbl_801F9E10[];
void* fn_80058F80(igS32 size, void* a, void* b);
void* fn_80031F00(void*);
void fn_80058A78(void*, void*);
void* fn_80031E3C(void*, void*, igS32);
}

struct EngineObj38 {
    void** vtable;     // 0x00
    igU32 refCount;    // 0x04
    igU8 _08[0x04];
    char* str0C;       // 0x0C
    igU8 _10[0x28];
};

extern "C" void* fn_80031F3C(void* arg) {
    void* result;
    if (lbl_80232C80 && (*(igU32*)((char*)lbl_80232C80 + 0x24) & 4)) {
        result = fn_80058F80(0x38, *(void**)((char*)lbl_80232C80 + 0x20), arg);
        if (result)
            result = fn_80031F00(result);
        fn_80058A78(result, lbl_80232C80);
    } else {
        result = fn_80058F80(0x38, 0, arg);
        if (result)
            result = fn_80031E3C(result, lbl_80232C80, 1);
    }
    return result;
}

extern "C" igS32 fn_80031FF4() {
    EngineObj38* obj = (EngineObj38*)igObject::operator new(0x38, 0);
    if (obj != 0)
        obj = (EngineObj38*)fn_80031F00(obj);
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    if (obj != 0) {
        // inlined destructor chain: every base level tests `this` again
        obj->vtable = lbl_801F48E4;
        if (obj != 0) {
            char** str = &obj->str0C;
            obj->vtable = lbl_801F9E10;
            if (str != 0 && obj->str0C != 0) {
                igStringHeader* h = (igStringHeader*)(obj->str0C - 8);
                if (--h->count == 0)
                    fn_8006BD54(h->block, h);
            }
        }
        igObject::operator delete(obj);
    }
    return value;
}
