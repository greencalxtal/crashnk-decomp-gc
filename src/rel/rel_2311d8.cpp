// main_rel unit .text 0x2311D8-0x231290: SsManager entry lookup and teardown.
#include "rel/vv_stencil_ops.h"

extern "C" int fn_1_2311D8(SsManager* self, void* key) {
    return ssFind(self, key);
}

extern "C" void fn_1_23121C(SsManager* self, SsHost* obj) {
    if (obj->f20 != 0) {
        delete (SsDeletable*)obj->f20;
        obj->f20 = 0;
    }
    delete obj;
}
