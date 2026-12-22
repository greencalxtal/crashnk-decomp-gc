// REL unit .text 0x100448..0x100670 (HUD): builds the 640x480 render target
// object held by a {owner, ref} pair (destructor in rel_1006e4.cpp).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;


extern "C" void fn_800590E4(void* p);

// Engine object: only the two slots called here are identified by offset.
class Rt {
public:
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
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void setSize(s32 w, s32 h); // 0x74
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void* v8C();                // 0x8C
    u32 rc;     // 0x04
    void* f08;  // 0x08
    void release() {
        rc--;
        if ((rc & 0x7FFFFF) == 0)
            fn_800590E4(this);
    }
};

static inline void release(Rt* p) {
    if (p)
        p->release();
}

// Scoped reference taken over from a function result.
struct Ref {
    Rt* p;
    Ref(Rt* o) : p(o) {}
    ~Ref() { release(p); }
};

struct Target {
    void* owner;    // 0x00
    Rt* obj;        // 0x04
};

extern "C" u8* lbl_1_bss_730;
extern "C" void* lbl_1_bss_4604;

extern "C" Rt* fn_1_1997F0(void* mgr);
extern "C" Rt* fn_80144628(void* mgr);
extern "C" Rt* fn_80143538(void* mgr);
extern "C" Rt* fn_80143928(void* mgr);
extern "C" Rt* fn_1_19A580(void* mgr);
extern "C" void fn_801483D8(Rt* a, Rt* b);
extern "C" void fn_80148368(Rt* a, Rt* b);
extern "C" void fn_80148448(Rt* a, Rt* b);
extern "C" void fn_801484B8(Rt* a);
extern "C" void fn_8014B2FC(Rt* obj, Rt* a);
extern "C" Ref fn_1_10598(void* holder);
extern "C" void fn_8014FFB0(void* a, void* b);

extern "C" Target* fn_1_100448(Target* self, void* owner) {
    self->owner = owner;
    self->obj = 0;
    if (self->obj)
        self->obj->rc++;
    void* mgr = *(void**)(lbl_1_bss_730 + 0x58);
    release(self->obj);
    self->obj = fn_1_1997F0(mgr);

    Ref a(fn_80144628(mgr));
    Ref b(fn_80143538(mgr));
    Ref c(fn_80143928(mgr));
    Ref d(fn_1_19A580(mgr));
    fn_801483D8(a.p, b.p);
    fn_80148368(a.p, c.p);
    fn_80148448(a.p, d.p);
    fn_801484B8(a.p);
    fn_8014B2FC(self->obj, a.p);

    Rt* source = fn_1_10598(lbl_1_bss_4604).p; // released at once

    self->obj->setSize(640, 480);
    void* out = self->obj->f08;
    fn_8014FFB0(out, source->v8C());
    return self;
}
