// REL unit .text 0x20DC4..0x20E74: the front of the input/controller object:
// two forwarders into the global input interface and a state query.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// The global 0x7178 object is a pointer to an interface whose vtable is at
// offset 4; the two forwarders call slots 0x2C and 0x30 with the caller's
// first field. Names are local placeholders: only offsets, vtable slots and
// call targets are verified from retail.

typedef unsigned char u8;

struct InputInterface {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C(void* a);            // vtable +0x2C
    virtual void v30(void* a, void* b);    // vtable +0x30
};

struct InputObject {
    int pad;                // 0x00
    InputInterface base;    // 0x04
};

extern "C" InputObject* lbl_1_bss_7178;

extern "C" void fn_1_20DC4(void* p) {
    lbl_1_bss_7178->base.v2C(*(void**)p);
}

extern "C" void fn_1_20E00(void* p, void* b) {
    lbl_1_bss_7178->base.v30(*(void**)p, b);
}

extern "C" int fn_1_20E40(void* p) {
    if (*(u8*)((char*)p + 4) != 0) {
        if (*(u8*)((char*)p + 5) == 0) {
            return 2;
        }
        return 3;
    }
    return *(u8*)((char*)p + 5) != 0;
}
