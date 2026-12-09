// Engine unit .text 0x8005FF30..0x800600C0: purges a list of objects (1 function).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233C80;
}

class igVt {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void* vf18(); // +0x50
    virtual void vf19(void* out, void* arg); // +0x54
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual igU8 vf27(); // +0x74
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38();
    virtual void vf39(void* out, void* arg); // +0xA4
};

extern "C" void fn_8005FF30(void* self) {
    void* list = *(void**)((char*)self + 8);
    igS32 count = *(igS32*)((char*)list + 8);
    for (igS32 i = 0; i < count; i++) {
        igObject* obj = (*(igObject***)((char*)list + 0x10))[i];
        igS32 local1;
        igS32 local2;
        if (((igVt*)obj)->vf27())
            ((igVt*)obj)->vf39(&local1, obj);
        if (((igVt*)obj)->vf27()) {
            void* q = ((igVt*)lbl_80233C80)->vf18();
            ((igVt*)q)->vf19(&local2, obj);
        }
        obj->release();
    }
    if (count > 0) {
        list = *(void**)((char*)self + 8);
        for (igS32 i = 0; i < *(igS32*)((char*)list + 8); i++) {
            igObject* obj = (*(igObject***)((char*)list + 0x10))[i];
            if (obj)
                obj->release();
        }
        igS32 n = *(igS32*)((char*)list + 8);
        for (igS32 i = 0; i < n; i++)
            (*(igObject***)((char*)list + 0x10))[i] = 0;
        *(igS32*)((char*)list + 8) = 0;
    }
}
