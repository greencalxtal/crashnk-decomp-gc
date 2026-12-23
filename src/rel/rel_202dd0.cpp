// REL unit .text 0x202DD0..0x202EB0: one update of a smoke object, timed by
// the caller's 64-bit clock.

typedef signed long long s64;

struct Clock {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58();
    virtual s64 time();    // 0x5C
};

struct Target {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84();
    virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94();
    virtual void v98();
    virtual void begin(Clock* c);          // 0x9C
    virtual void finish(Clock* c, int a);  // 0xA0
    virtual void vA4(); virtual void vA8(); virtual void vAC(); virtual void vB0();
    virtual void vB4(); virtual void vB8();
    virtual void step(float a, float b);   // 0xBC
    virtual void apply(Clock* c);          // 0xC0
};

extern "C" float lbl_1_rodata_17600;
extern "C" float lbl_1_rodata_175E0;

extern "C" int fn_1_202DD0(Clock* c, Target* t) {
    s64 now = c->time();
    t->begin(c);
    t->step(lbl_1_rodata_17600 * (float)(now / 1000000), lbl_1_rodata_175E0);
    t->apply(c);
    t->finish(c, 0);
    return 0;
}
