//@ reference: fn_80031D30
// Virtual call without arguments at vtable slot 0x80.
#include "main/twins.h"
#ifndef TWIN_VIRT_A
#define TWIN_VIRT_A
class TwinVirtA {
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
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30(void*, void*, void*);
};
#endif
extern "C" void ${name}(TwinVirtA* self, void* a, void* b, void* c) {
    self->v30(a, b, c); // r4..r6 reach the slot untouched
}
