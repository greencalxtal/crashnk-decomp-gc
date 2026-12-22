// Engine unit .text 0x8005F7FC..0x8005F970: rebinds the name and sub-object of
// a field from a string, then finalises it through the sub-object's vtable
// (1 function). Returns failure when the sub-object reports a failure.
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802333A8;
extern char lbl_801FAFF8[];
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32);
void* fn_800468DC(void* pool, const char* text);
void* fn_8005A8B4(void* self);
void* fn_80039850(void* self);
void fn_80039250(void* a, void* b);
void fn_8005E220(void* table, void* name, ...);
void fn_8005E4F8();
}

class igVt {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void vf18(); // +0x50
};

class igVtArgs {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void vf18(void* out, igS32 size); // +0x50
};

extern "C" igResult fn_8005F7FC(void* self, void* arg) {
    ((igVt*)self)->vf18();
    if (!lbl_802333A8) {
        igU32 v = fn_80046988(0x10);
        if (v)
            v = fn_8004679C(v);
        lbl_802333A8 = (void*)v;
    }
    char* text = (char*)fn_800468DC(lbl_802333A8, (const char*)arg);
    char** name = (char**)((char*)self + 8);
    if (*name) {
        igStringHeader* h = (igStringHeader*)(*name - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
    *name = text;
    void* value = fn_8005A8B4(self);
    igObject** sub = (igObject**)((char*)self + 0xC);
    if (*sub)
        (*sub)->release();
    *sub = (igObject*)fn_80039850(value);
    fn_80039250(*sub, *name);
    igS32 result = 0;
    (*(igVtArgs**)((char*)self + 0xC))->vf18(&result, 4);
    if (result == (igS32)lbl_802339DC.value) {
        fn_8005E220(lbl_801FAFF8, *name);
        fn_8005E4F8();
        return lbl_802339DC;
    }
    return lbl_802339D8;
}
