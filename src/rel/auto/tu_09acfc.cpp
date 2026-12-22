// REL unit .text 0x9ACFC..0x9ADEC (Kart physics): event handler. For event
// type 0x1B it skips the forward when the event position, relative to the
// kart position, projects below -limit on the kart's axis (+0x20..0x28);
// otherwise forwards (type, ev+0x10, ev+0x20) to vtable slot 0x40 of self+0x38.
// The local copies at sp+0x10/0x20 are dead in retail but kept (stores).

typedef signed int s32;
typedef float f32;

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
    virtual void v34();
    virtual void v38();
    virtual void fwd(s32, void*, void*);
};

struct V4 {
    f32 x, y, z, w;
    V4(const f32* s) : x(s[0]), y(s[1]), z(s[2]), w(s[3]) {}
    void sub(const V4& o) {
        x -= o.x;
        y -= o.y;
        z -= o.z;
    }
} __attribute__((aligned(16)));

#define F32(p, off) (*(f32*)((char*)(p) + (off)))
#define PTR(p, off) (*(void**)((char*)(p) + (off)))

extern "C" void fn_1_9ACFC(void* self, void* ev) {
    if (*(s32*)ev == 0x1B) {
        void* k = *(void**)PTR(self, 0x2C);
        void* st = PTR(k, 0x94);
        V4 q((f32*)((char*)st + 0x30));
        V4 p((f32*)((char*)ev + 0x10));
        p.sub(q);
        f32 d = p.z * F32(k, 0x28) + (p.x * F32(k, 0x20) + p.y * F32(k, 0x24));
        f32 lim = F32(*(void**)PTR(PTR(k, 0x94), 0x290), 0x1E0);
        if (d < -lim) return;
    }
    ((Target*)PTR(self, 0x38))->fwd(*(s32*)ev, (char*)ev + 0x10, (char*)ev + 0x20);
}
