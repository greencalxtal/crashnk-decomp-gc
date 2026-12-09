// Engine unit .text 0x8005F9D8..0x8005FB6C: reads a sized value through an
// owner's stream into a cached buffer (1 function).
#include "ig/ig_object.h"

extern "C" {
void fn_8005E220(void* table, void* name, igS32 size, ...);
void fn_8005E4F8();
void* fn_8005A648(void* a, void* c);
void* memset(void*, igS32, igU32);
extern char lbl_801FAFF8[];
}

struct Owner {
    igU8  _00[8];
    igS32 _08;
    void* _0C;
};

class igVt {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void vf20(void* out); // +0x58
    virtual void v21();
    virtual igS32 vf22(void* buf, void* size, igS32 one); // +0x60
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32();
    virtual igS32 vf33(void* b, igS32 zero); // +0x8C
};

extern "C" igResult fn_8005F9D8(Owner* a, void* b, void* c, void** d) {
    igS32 index = ((igVt*)a->_0C)->vf33(b, 0);
    if (index == -1) {
        fn_8005E220(lbl_801FAFF8 + 0x14, b, a->_08);
        fn_8005E4F8();
        igS32 local;
        ((igVt*)a)->vf20(&local);
        return lbl_802339DC;
    }
    if (*d == 0) {
        *d = fn_8005A648(a, c);
        if (*d == 0) {
            fn_8005E220(lbl_801FAFF8 + 0x3C, c, a->_08);
            fn_8005E4F8();
            igS32 local2;
            ((igVt*)a)->vf20(&local2);
            return lbl_802339DC;
        }
    }
    memset(*d, 0, (igU32)c);
    if (((igVt*)a->_0C)->vf22(*d, c, 1) != 1) {
        fn_8005E220(lbl_801FAFF8 + 0x68, (void*)a->_08, 0);
        fn_8005E4F8();
        igS32 local3;
        ((igVt*)a)->vf20(&local3);
        return lbl_802339DC;
    }
    return lbl_802339D8;
}
