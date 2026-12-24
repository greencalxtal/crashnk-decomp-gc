// REL unit .text 0x20CF8..0x20D38: forward (*p, b) to the singleton's
// base interface at vtable slot 0x20.
//
// EQUIVALENT, not matching (see the unit.py done rows). Same shape as
// fn_1_20E00 (rel_20dc4.cpp), other slot.

extern "C" {

struct InputInterface {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20(void* a, void* b);    // vtable +0x20
};

struct InputObject {
    int pad;                // 0x00
    InputInterface base;    // 0x04
};

extern InputObject* lbl_1_bss_7178;

void fn_1_20CF8(void* p, void* b) {
    lbl_1_bss_7178->base.v20(*(void**)p, b);
}

}
