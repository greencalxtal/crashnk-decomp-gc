// Engine unit .text 0x8011418C..0x801141F4: true when fn_8012534C accepts the
// object, else the answer of vf_050 of the object at +0x28.

#include "ig/ig_types.h"

extern "C" unsigned char fn_8012534C(void* p);

// vf_050: 18 dummies place it at retail offset 0x50.
struct Checker {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C();
    virtual unsigned char check(void* other);
};

extern "C" int fn_8011418C(void* self) {
    int result = 0;
    if (fn_8012534C(self) != 0 || (*(Checker**)((char*)self + 0x28))->check(self) != 0)
        result = 1;
    return result;
}
