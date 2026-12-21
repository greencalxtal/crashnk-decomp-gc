// REL unit .text 0x9AC8C..0x9ACF4 (Kart physics): event dispatch. Event types
// 6 and 0xE forward the payload (+0x38) to vtable slots 0x38/0x3C of the
// object held at self+0x38. Always returns 1.

typedef signed int s32;

struct Target {
    int pad;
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
    virtual void v2C();
    virtual void v30();
    virtual void on6(void*);
    virtual void onE(void*);
};

extern "C" s32 fn_1_9AC8C(void* self, void* unused, void* ev) {
    s32 type = *(s32*)((char*)ev + 0x24);
    if (type == 6) {
        (*(Target**)((char*)self + 0x38))->on6(*(void**)((char*)ev + 0x38));
    } else if (type == 0xE) {
        (*(Target**)((char*)self + 0x38))->onE(*(void**)((char*)ev + 0x38));
    }
    return 1;
}
