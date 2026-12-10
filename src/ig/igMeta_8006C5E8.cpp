// Engine unit .text 0x8006C5E8..0x8006C614: virtual dispatch through slot
// 0x40 of the object's vtable (fn_8006C5E8).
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
    virtual void m24();
    virtual void m28();
    virtual void m2C();
    virtual void m30();
    virtual void m34();
    virtual void m38();
};

extern "C" void fn_8006C5E8(Interface* self) {
    self->m38();
}
