// ig unit .text 0x801045A0-0x8010488C: option registration and the reset of
// the compiled graph's lists.
#include "ig/ig_compile_graph.h"

struct CgGraph {
    igU8 _00[0x20];
    CgList* _20;
    CgList* _24;
    CgList* _28;
    CgList* _2C;
    CgList* _30;
    igU32 _34;
    CgList* _38;
    CgList* _3C;
    CgList* _40;
    CgList* _44;
    CgList* _48;
    igU32 _4C;
    igU32 _50;
};

extern "C" {
extern igU8 lbl_80216F58;
extern char lbl_80216F5C[];
void fn_80058A58(void* self);
void fn_8013FF58(void* config, igS32 idx, char* name, void* addr, igU8 value,
                 igS32 flag);
void fn_80104600(CgGraph* self);
}

extern "C" void fn_801045A0(void* self) {
    fn_80058A58(self);
    igU8 value = lbl_80216F58;
    fn_8013FF58(lbl_802329D0->_38, 4, lbl_80216F5C, &value, value, 1);
    lbl_80216F58 = value;
}

extern "C" void fn_80104600(CgGraph* self) {
    self->_44->removeAll();
    self->_48->removeAll();
    self->_30->removeAll();
    self->_38->_08 = 0;
    self->_40->removeAll();
}

extern "C" void fn_8010482C(CgGraph* self) {
    fn_80104600(self);
    self->_3C->_08 = 0;
    self->_24->_08 = 0;
    self->_28->_08 = 0;
    self->_2C->_08 = 0;
    self->_20->_08 = 0;
    self->_4C = 0;
    self->_50 = 0;
}
