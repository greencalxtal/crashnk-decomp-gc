// REL unit .text 0x20D80..0x20DBC: forward *p to the singleton's base
// interface at vtable slot 0x28 (one argument).
//
// EQUIVALENT, not matching (see the unit.py done rows). Same shape as
// fn_1_20EB0 (rel_20eb0.cpp), other slot and argument list.

extern "C" {

struct InputInterface {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28(void* a);             // vtable +0x28
};

struct InputObject {
    int pad;                // 0x00
    InputInterface base;    // 0x04
};

extern InputObject* lbl_1_bss_7178;

void fn_1_20D80(void* self) {
    lbl_1_bss_7178->base.v28(*(void**)self);
}

}
