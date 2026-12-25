// Default word of a temporary igGamecubeFile, .text 0x8003BA18-0x8003BBB0.
#include "ig/ig_file_leaf.h"

extern "C" char lbl_801F62A4[];

struct GamecubeFile : FileBase {
    igU8 _2C[0x7C - 0x2C];
    named_chain::Ref _7C;
    igU8 _80[4];
    GamecubeFile() {
        vt = lbl_801F62A4;
        _7C.p = 0;
    }
    ~GamecubeFile() { vt = lbl_801F62A4; }
};

extern "C" igU32 fn_8003BA18() {
    GamecubeFile* o = new GamecubeFile;
    igU32 value = *(igU32*)((igU8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
