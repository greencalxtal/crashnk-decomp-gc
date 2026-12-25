// Default word of a temporary 0xC-byte folder object, .text 0x8003C2CC-0x8003C3A4.
#include "ig/ig_named_chain.h"

using namespace named_chain;

extern "C" char lbl_801F6178[];
extern "C" char lbl_801F6478[];

struct Folder : Base {
    Str path;  // +0x08
    Folder() {
        vt = lbl_801F6178;
        path.p = 0;
    }
    ~Folder() { vt = lbl_801F6178; }
};

struct Leaf : Folder {
    Leaf() { vt = lbl_801F6478; }
    ~Leaf() { vt = lbl_801F6478; }
};

extern "C" igU32 fn_8003C2CC() {
    Leaf* o = new Leaf;
    igU32 value = *(igU32*)((igU8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
