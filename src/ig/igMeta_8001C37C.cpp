// Engine unit .text 0x8001C37C..0x8001C3B4: allocator service call
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

class Allocator {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
#undef V
    virtual void vf_030();
};

extern "C" Allocator* lbl_80233B78;

extern "C" void fn_8001C37C() {
    lbl_80233B78->vf_030();
}
