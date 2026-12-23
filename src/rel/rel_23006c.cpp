// main_rel unit .text 0x23006C-0x230858
// Builds the nodes of a three-pass scene graph under self+0x24. The class
// behind each factory is unknown: the classes below only place the virtuals.

extern "C" {
void* fn_8005A8B4(void* self);
void* fn_8009ACD8(void* pool);
void* fn_80089F80(void* pool);
void* fn_80089144(void* pool);
void* fn_8008AFB0(void* pool);
void* fn_80086BA8(void* pool);
void* fn_8008BA80(void* pool);
void* fn_8008CC54(void* pool);
void* fn_8008CFA0(void* pool);
void* fn_8008829C(void* pool);
void* fn_800924F0(int zero);
void* fn_8008ABC0(int zero);
void fn_8005B9F8(void* node, void* child);
void fn_800590E4(void* obj);
void fn_80127380(void* self, int pass, int on);
extern const float lbl_1_rodata_17A48;  // 0.0f
extern const float lbl_1_rodata_17A4C;  // 0.3f
}

// Owning handle of a new object: releases the reference at scope end.
struct Handle {
    void* p;
    Handle(void* object) : p(object) {}
    ~Handle() {
        if (p) {
            unsigned long* rc = (unsigned long*)p + 1;
            *rc = *rc - 1;
            if ((*rc & 0x7FFFFF) == 0) fn_800590E4(p);
        }
    }
};

struct SgFlags {
    unsigned char pad[0xC];
    bool fC;
    bool fD;
};

struct Color4 {
    float r, g, b, a;
};

struct SgNode {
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
    virtual void attach(void* first, void* second, int z);  // 0x54
    virtual void v58(int v);  // 0x58
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74(int v);  // 0x74
    virtual void v78(int v);  // 0x78
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C(int v);  // 0x9C
};

struct SgNode4 {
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
    virtual void v74(int a, int b, int c, int d);  // 0x74
};

struct SgNodeColor {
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
    virtual void v74(Color4* color);  // 0x74
};

extern "C" void fn_1_23006C(void* self) {
    Handle a(fn_8009ACD8(fn_8005A8B4(self)));
    ((SgNode*)a.p)->v58(0);
    ((SgNode*)a.p)->v74(0);
    Handle b(fn_80089F80(fn_8005A8B4(self)));
    ((SgNode*)b.p)->v74(1);
    Handle c(fn_80089144(fn_8005A8B4(self)));
    ((SgNode*)c.p)->v58(0);
    ((SgNode*)c.p)->v74(0);
    ((SgNode*)c.p)->v78(1);
    Handle d(fn_80089144(fn_8005A8B4(self)));
    ((SgNode*)d.p)->v58(0);
    ((SgNode*)d.p)->v74(8);
    ((SgNode*)d.p)->v78(9);
    Handle e(fn_80089F80(fn_8005A8B4(self)));
    ((SgNode*)e.p)->v74(0);
    Handle f(fn_8008AFB0(fn_8005A8B4(self)));
    ((SgNode4*)f.p)->v74(0, 0, 0, 1);
    Handle g(fn_80086BA8(fn_8005A8B4(self)));
    ((SgNode*)g.p)->v74(0);
    Handle h(fn_8008BA80(fn_8005A8B4(self)));
    ((SgNode*)h.p)->v78(1);
    ((SgNode*)h.p)->v74(0);
    Handle i(fn_8008BA80(fn_8005A8B4(self)));
    ((SgNode*)i.p)->v78(1);
    ((SgNode*)i.p)->v74(1);
    Handle j(fn_8008CC54(fn_8005A8B4(self)));
    ((SgNode*)j.p)->v74(0);
    Handle k(fn_8008CFA0(fn_8005A8B4(self)));
    ((SgFlags*)k.p)->fC = true;
    ((SgFlags*)k.p)->fD = false;
    Handle l(fn_800924F0(0));
    ((SgNode*)l.p)->v74(0);
    Handle m(fn_8008ABC0(0));
    Color4 color;
    color.r = lbl_1_rodata_17A48;
    color.g = lbl_1_rodata_17A48;
    color.b = lbl_1_rodata_17A48;
    color.a = lbl_1_rodata_17A4C;
    ((SgNodeColor*)m.p)->v74(&color);
    Handle n(fn_8008829C(fn_8005A8B4(self)));
    fn_8005B9F8(n.p, a.p);
    fn_8005B9F8(n.p, j.p);
    fn_8005B9F8(n.p, e.p);
    fn_8005B9F8(n.p, f.p);
    fn_8005B9F8(n.p, g.p);
    fn_8005B9F8(n.p, h.p);
    fn_8005B9F8(n.p, l.p);
    fn_8005B9F8(n.p, m.p);
    Handle o(fn_8008829C(fn_8005A8B4(self)));
    fn_8005B9F8(o.p, h.p);
    Handle q(fn_8008829C(fn_8005A8B4(self)));
    fn_8005B9F8(q.p, i.p);
    fn_8005B9F8(q.p, k.p);
    Handle r(fn_8008829C(fn_8005A8B4(self)));
    fn_8005B9F8(r.p, k.p);
    fn_8005B9F8(r.p, i.p);
    fn_8005B9F8(r.p, g.p);
    fn_8005B9F8(r.p, f.p);
    fn_8005B9F8(r.p, e.p);
    Handle s(fn_8008829C(fn_8005A8B4(self)));
    fn_8005B9F8(s.p, b.p);
    fn_8005B9F8(s.p, d.p);
    fn_8005B9F8(s.p, h.p);
    Handle t(fn_8008829C(fn_8005A8B4(self)));
    fn_8005B9F8(t.p, h.p);
    fn_8005B9F8(t.p, d.p);
    fn_8005B9F8(t.p, b.p);
    fn_8005B9F8(t.p, j.p);
    fn_8005B9F8(t.p, a.p);
    fn_8005B9F8(t.p, l.p);
    fn_8005B9F8(t.p, m.p);
    void* parent = *(void**)((char*)self + 0x24);
    ((SgNode*)parent)->attach(n.p, o.p, 0);
    ((SgNode*)parent)->attach(q.p, r.p, 0);
    ((SgNode*)parent)->attach(s.p, t.p, 0);
    fn_80127380(self, 0, 1);
    fn_80127380(self, 1, 1);
    fn_80127380(self, 2, 1);
    ((SgNode*)self)->v9C(1);
}
