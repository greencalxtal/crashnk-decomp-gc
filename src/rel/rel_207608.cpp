// REL unit .text 0x207608..0x2076B4: activation toggle of a weld effect node.
// Method and member names are placeholders.
struct WeldSource {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84();
    virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94();
    virtual void v98(); virtual void v9C(); virtual void vA0(); virtual void vA4();
    virtual void* lookup(void* key);    // 0xA8
};

struct WeldEffect {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C(); virtual void v60();
    virtual void setFlag(int mask, int on);    // 0x64
    unsigned char pad4[0x1C - 0x4];
    unsigned char enabled;    // 0x1C
    unsigned char pad1D[0x20 - 0x1D];
    WeldSource* source;    // 0x20
    unsigned char pad24[0x84 - 0x24];
    void* key;    // 0x84
    unsigned char pad88[0x8C - 0x88];
    void* found;    // 0x8C
    unsigned char pad90[0x94 - 0x90];
    int f94;    // 0x94
};

extern "C" {
void fn_1_207E10(WeldEffect* self);
void fn_1_207F00(WeldEffect* self);
void fn_8011CE18(WeldEffect* self, bool on);
}

extern "C" void fn_1_207608(WeldEffect* self, bool on) {
    if (self->enabled) {
        if (on) {
            self->found = self->source->lookup(self->key);
            fn_1_207E10(self);
            fn_1_207F00(self);
        }
    } else {
        self->f94 = 0;
        self->found = 0;
    }
    fn_8011CE18(self, on);
    self->setFlag(0x40, 1);
}
