// Engine unit .text 0x8005F970..0x8005F9D8: two-slot virtual teardown
// (1 function): calls the member's +0x54 slot and the object's +0x50 slot,
// then returns success.
#include "ig/ig_object.h"

extern "C" {
extern igResult lbl_802339D8;
}

class igVt {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void vf18(); // +0x50
    virtual void vf19(); // +0x54
};

extern "C" igResult fn_8005F970(void* self) {
    (*(igVt**)((char*)self + 0xC))->vf19();
    ((igVt*)self)->vf18();
    return lbl_802339D8;
}
