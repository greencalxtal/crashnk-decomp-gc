// Engine unit .text 0x8001B460..0x8001B5A0: arena state creation
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// Allocates and clears the 0x814-byte arena state, gives it a 0x200-entry bin
// array on first use (reporting when that fails) and registers the pool with
// the allocator. The global count at lbl_80232924 is bumped per pool.

#include "ig/ig_arena.h"
#include "string.h"

class Allocator {
public:
    virtual void v0();
    virtual void v1();
    virtual void* vf_010(int size);
    virtual void* vf_014(int size, int align);
};

extern "C" Allocator* lbl_80233B78;
extern "C" igU8 lbl_8023293B;
extern "C" igU32 lbl_80232924;
extern "C" int fn_80064468(const char* fmt, ...);
extern "C" char lbl_801EFED8[];
extern "C" void fn_80058A2C(void* self, void* arg);

extern "C" void fn_8001B460(igArenaMemoryPool* self, void* arg1) {
    self->_08 = (igArenaState*)lbl_80233B78->vf_010(0x814);
    memset(self->_08, 0, 0x814);
    if ((igU32)self->_08->_7E4 == 0) {
        self->_08->_7E4 = (igU32)lbl_80233B78->vf_014(0x200, 4);
        if ((igU32)self->_08->_7E4 == 0) {
            if (lbl_8023293B == 0) {
                int r = fn_80064468(lbl_801EFED8);
                if (r != 1 && r == 2)
                    lbl_8023293B = 1;
            }
        }
        self->_08->_7E8 = 0x200;
        self->_08->_7EC = 0;
        self->_08->_7F0 = 0;
        self->_08->_80C = -1;
        self->_08->_810 = 0;
    }
    lbl_80232924++;
    fn_80058A2C(self, arg1);
}
