// Engine unit .text 0x80136154..0x801361BC: calls virtual slot +0x50 of
// self with arg, then fn_80136080(self, arg), then virtual slot +0x54 of
// self with arg (retail fn_80136154, 1 function).
// Flags: cflags_engine in configure.py (GC/2.7).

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
    virtual void v18(void* arg); // +0x50
    virtual void v19(void* arg); // +0x54
};

extern "C" int fn_80136080(void* self, void* arg);

extern "C" void fn_80136154(V* self, void* arg) {
    self->v18(arg);
    fn_80136080(self, arg);
    self->v19(arg);
}
