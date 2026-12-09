// Engine unit .text 0x800239A8..0x800239D4: virtual dispatch helper, no
// arguments (1 function). Flags: cflags_engine in configure.py (GC/2.7).

class VirtualTarget {
public:
#define VIRTUAL(n) virtual void method##n();
    VIRTUAL(0) VIRTUAL(1) VIRTUAL(2) VIRTUAL(3) VIRTUAL(4) VIRTUAL(5)
    VIRTUAL(6) VIRTUAL(7) VIRTUAL(8) VIRTUAL(9) VIRTUAL(10) VIRTUAL(11)
    VIRTUAL(12) VIRTUAL(13) VIRTUAL(14) VIRTUAL(15)
#undef VIRTUAL
};

extern "C" void fn_800239A8(VirtualTarget* self) {
    self->method14();
}
