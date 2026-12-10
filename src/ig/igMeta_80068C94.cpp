// Engine unit .text 0x80068C94..0x80068D04: array allocation through the
// class meta object (fn_80068C94). Same shape as fn_8001ECB8
// (igMeta_8001ECB8.cpp): element size from the object, lazy meta init, then
// the virtual allocate with count * element size.
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void* lbl_80233AE0;
extern "C" void fn_8006A1CC();

class PoolMeta {
public:
#define V(n) virtual void* method##n(void*, unsigned);
    V(0)
    V(1)
    V(2)
    V(3)
    V(4)
    V(5)
    V(6)
    V(7)
    V(8)
    V(9)
    V(10)
    V(11)
    V(12)
    V(13)
    V(14)
    V(15)
    V(16)
    V(17)
    V(18)
    V(19)
    V(20)
    V(21)
    V(22)
    V(23)
    V(24)
    V(25)
    V(26)
    V(27)
    V(28)
    V(29)
    V(30)
    V(31)
    V(32)
    V(33)
    V(34)
    V(35)
    V(36)
    V(37)
    V(38)
    V(39)
    V(40)
    V(41)
    V(42)
    V(43)
    V(44)
    V(45)
    V(46)
#undef V
    virtual void* allocate(void* buffer, unsigned size);
};

extern "C" void* fn_80068C94(void* self, void* buffer, unsigned count) {
    unsigned elementSize = *(unsigned*)((char*)self + 0x3C);
    if (lbl_80233AE0 == 0)
        fn_8006A1CC();
    return ((PoolMeta*)lbl_80233AE0)->allocate(buffer, count * elementSize);
}
