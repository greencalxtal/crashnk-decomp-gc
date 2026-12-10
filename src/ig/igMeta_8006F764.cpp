// Engine unit .text 0x8006F764..0x8006F790: virtual dispatch through slot
// 0x20 (the 7th entry) of the object's vtable (fn_8006F764).
// Flags: cflags_engine in configure.py (GC/2.7).

class Interface {
public:
    virtual void m00();
    virtual void m04();
    virtual void m08();
    virtual void m0C();
    virtual void m10();
    virtual void m14();
    virtual void m18();
    virtual void m1C();
    virtual void m20();
};

extern "C" void fn_8006F764(Interface* self) {
    self->m18();
}
