// REL unit .text 0x1DDA18..0x1DDBF4: builds the two resources of a sprite pool
// (the object at rel_1ddcdc.cpp) and links them. Names are placeholders: only
// offsets and call targets are verified from retail.

typedef unsigned long u32;

struct RefObj {
    u32 vt;  // 0x00
    u32 rc;  // 0x04
};

extern "C" void fn_800590E4(void* p);

struct Ref {
    RefObj* p;
    Ref() { p = 0; }
    Ref& operator=(const Ref& o) {
        RefObj* n = o.p;
        if (n) n->rc++;
        release();
        p = n;
        return *this;
    }
    ~Ref() { release(); }
    void release() {
        if (p) {
            p->rc = p->rc - 1;
            if ((p->rc & 0x7FFFFF) == 0) fn_800590E4(p);
        }
    }
};

extern "C" {
Ref fn_1_1DD610(void* self, void* fx);
Ref fn_1_1DD470(void* self, void* fx, void* mem);
void fn_80112E94(void* a, void* b);

int fn_1_1DDA18(void* self, void* fx) {
    Ref a;
    Ref b;
    Ref c;  // never assigned; retail still releases it
    a = fn_1_1DD610(self, fx);
    b = fn_1_1DD470(self, fx, (char*)self + 0x54);
    fn_80112E94(a.p, b.p);
    fn_80112E94(self, a.p);
    return 1;
}
}
