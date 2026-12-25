// Default word of a temporary 0x38-byte igFile leaf, .text 0x8003C618-0x8003C778.
#include "ig/ig_file_leaf.h"

extern "C" char lbl_801F64F0[];

struct Leaf : FileBase {
    igU8 _2C[0x38 - 0x2C];
    Leaf() { vt = lbl_801F64F0; }
    ~Leaf() { vt = lbl_801F64F0; }
};

extern "C" igU32 fn_8003C618() {
    Leaf* o = new Leaf;
    igU32 value = *(igU32*)((igU8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
