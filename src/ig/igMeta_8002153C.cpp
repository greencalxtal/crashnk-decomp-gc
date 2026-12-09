// Engine unit .text 0x8002153C..0x80021570: one virtual dispatch helper
// (1 function). Calls the 33rd virtual method of an object with a pointer to
// a byte argument. Flags: cflags_engine in configure.py (GC/2.7).

class VirtualTarget {
public:
#define VIRTUAL(n) virtual void method##n();
    VIRTUAL(0) VIRTUAL(1) VIRTUAL(2) VIRTUAL(3) VIRTUAL(4) VIRTUAL(5)
    VIRTUAL(6) VIRTUAL(7) VIRTUAL(8) VIRTUAL(9) VIRTUAL(10) VIRTUAL(11)
    VIRTUAL(12) VIRTUAL(13) VIRTUAL(14) VIRTUAL(15) VIRTUAL(16) VIRTUAL(17)
    VIRTUAL(18) VIRTUAL(19) VIRTUAL(20) VIRTUAL(21) VIRTUAL(22) VIRTUAL(23)
    VIRTUAL(24) VIRTUAL(25) VIRTUAL(26) VIRTUAL(27) VIRTUAL(28) VIRTUAL(29)

#undef VIRTUAL
    virtual void dispatch(char* arg);
};

extern "C" void fn_8002153C(VirtualTarget* self, char c) {
    self->dispatch(&c);
}
