// REL unit .text 0x2074A4..0x207588: per-frame time step callback of the weld
// setup. Method and member names are placeholders.
typedef long long s64;

// Virtual slot offsets: 0x08 + 4 * index.
#define V4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();

struct WeldClock {
    V4(a) V4(b) V4(c) V4(d) V4(e)
    virtual void v58();
    virtual s64 time();    // 0x5C
};

struct WeldAnim {
    V4(a) V4(b) V4(c) V4(d) V4(e) V4(f) V4(g)
    virtual void v78();
    virtual void v7C();
    virtual void apply(WeldClock* clock);    // 0x80
    virtual void v84();
    virtual void v88();
    virtual void advance(float dt);    // 0x8C
    unsigned char pad4[0xA4 - 0x4];
    float last;    // 0xA4
};

extern "C" {
extern const float lbl_1_rodata_17668;
extern const float lbl_1_rodata_1766C;
}

static inline const float& larger(const float& a, const float& b) { return a > b ? a : b; }

extern "C" int fn_1_2074A4(WeldClock* clock, WeldAnim* anim) {
    float now = lbl_1_rodata_17668 * (float)(clock->time() / 1000000);
    if (anim->last < lbl_1_rodata_1766C) anim->last = now;
    anim->advance(larger(lbl_1_rodata_1766C, now - anim->last));
    anim->last = now;
    anim->apply(clock);
    return 0;
}
