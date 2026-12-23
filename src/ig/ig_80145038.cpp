// Engine unit .text 0x80145038..0x801450B4 (fn_80145038, 1 function): dispatches a
// message by its tag (msg+0x08) to the update (fn_801450B4) or to fn_80145160.
#include "ig/ig_twins.h"

extern "C" igU32 lbl_8024271C;
extern "C" igU32 lbl_80242724;
extern "C" igU32 lbl_80242864;
extern "C" igU32 lbl_80242718;
extern "C" igU32 lbl_80242728;
extern "C" void fn_801450B4(char* self);
extern "C" void fn_80145160(char* self);

extern "C" void fn_80145038(char* self, char* msg) {
    igU32 tag = *(igU32*)(msg + 0x08);
    if (tag == lbl_8024271C || tag == lbl_80242724 || tag == lbl_80242864 || tag == lbl_80242718) {
        fn_801450B4(self);
    } else if (tag == lbl_80242728) {
        fn_80145160(self);
    }
}
