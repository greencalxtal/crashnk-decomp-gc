// Engine unit .text 0x8001D9E0..0x8001DA3C: mark a node and notify its owner
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// The owner at +0x54 gets virtual slot +0xAC (41 after igObject's 18) and is
// then registered with fn_800326E4 under the name at lbl_801F0DEC.

#include "ig/ig_object.h"

class Node : public igObject {
public:
    char _08[0x18];
    void* _20;
    char _24[0x30];
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
    V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22)
#undef V
    virtual void target();
};

extern "C" char lbl_801F0DEC[];
extern "C" void fn_800326E4(void* a, void* b);

extern "C" void fn_8001D9E0(Node* self) {
    *(unsigned char*)((char*)self + 0x15) = 1;
    if (*(Node**)((char*)self + 0x54)) {
        (*(Node**)((char*)self + 0x54))->target();
        fn_800326E4(*(void**)((char*)self + 0x54), lbl_801F0DEC);
    }
}
