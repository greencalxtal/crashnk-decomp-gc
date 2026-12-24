// ig unit (fn_8012FD40..fn_8012FD50): the +0x30 float accessors and a function that builds a
// temporary 0x40-byte object to read the default word at lbl_802329D0->_390.
#include "global.h"
#include "ig/ig_named_chain.h"

using namespace named_chain;

extern "C" char lbl_8021D044[];
extern "C" char lbl_8021CF58[];
extern "C" igStringHeader* fn_800FA804(void* ref);

extern "C" void fn_8012FD40(void* self, f32 f) {
    *(f32*)((u8*)self + 0x30) = f;
}

extern "C" f32 fn_8012FD48(void* self) {
    return *(f32*)((u8*)self + 0x30);
}

// This chain finds the string header through fn_800FA804.
struct PooledStr {
    char* p;
    ~PooledStr() {
        if (p) {
            igStringHeader* h = fn_800FA804(this);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
    }
};

struct Parent : Upper<PooledStr> {
    Parent() { vt = lbl_8021D044; }
    ~Parent() { vt = lbl_8021D044; }
};

struct Leaf : Parent {
    u8 pad20[0x40 - 0x20];
    Leaf() { vt = lbl_8021CF58; }
    ~Leaf() { vt = lbl_8021CF58; }
};

extern "C" u32 fn_8012FD50() {
    Leaf* o = new Leaf;
    u32 value = *(u32*)((u8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
