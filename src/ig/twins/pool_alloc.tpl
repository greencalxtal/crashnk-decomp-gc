//@ reference: fn_8001ECB8
// Pool allocation through a class meta object: the element size lives at
// +0x34 of the first argument; the meta slot is registered lazily.
#include "main/twins.h"

class PoolMeta_1ECB8 {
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

extern "C" void* ${s1};
extern "C" void ${s2}();

extern "C" void* ${name}(void* self, void* buffer, unsigned count) {
    unsigned elementSize = *(unsigned*)((char*)self + 0x34);
    if (${s1} == 0)
        ${s2}();
    return ((PoolMeta_1ECB8*)${s1})->allocate(buffer, count * elementSize);
}
