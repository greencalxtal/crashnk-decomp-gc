// Engine unit .text 0x8006F738..0x8006F764: virtual dispatch through slot
// 0x10 (the 3rd entry) of the object's vtable (fn_8006F738).
// Flags: cflags_engine in configure.py (GC/2.7).

class Interface {
public:
    virtual void m00();
    virtual void m04();
    virtual void m08();
    virtual void m0C();
    virtual void m10();
};

extern "C" void fn_8006F738(Interface* self) {
    self->m08();
}
