// Engine unit .text 0x8006F6E4..0x8006F738: calls vtable slot +0x50 of self
// with (1, a, b) (the virtual returns a 12-byte record, so r3 is its hidden
// return slot and self is r4) and stores the global lbl_802339D8 into out.
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" {
extern void* lbl_802339D8;
}

struct R {
    void* p;
};

struct Big {
    void* a;
    void* b;
    void* c;
};

class V {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual Big v18(int, int, int);
};

extern "C" void fn_8006F6E4(R* out, V* self, int a, int b) {
    self->v18(1, a, b);
    out->p = lbl_802339D8;
}
