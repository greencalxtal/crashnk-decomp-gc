//@ reference: fn_80102050
// A global call first, then a virtual call at slot 0x70.
#include "main/twins.h"
#ifndef TWIN_VIRT_H
#define TWIN_VIRT_H
class TwinVirtH {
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
};
#endif
extern "C" void ${s1}(TwinVirtH*, void*);
extern "C" void ${name}(TwinVirtH* self, void* a1) {
    ${s1}(self, a1);
    self->v26();
}
