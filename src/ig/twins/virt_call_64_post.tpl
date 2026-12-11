//@ reference: fn_80090AAC
// Virtual call at slot 0x64, then a call on the same object.
#include "main/twins.h"
#ifndef TWIN_VIRT_G
#define TWIN_VIRT_G
class TwinVirtG {
public:
    TWIN_MWCC_VT_HEADER();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
};
#endif
extern "C" void ${s1}(void*);
extern "C" void ${name}(TwinVirtG* self) {
    self->v23();
    ${s1}(self);
}
