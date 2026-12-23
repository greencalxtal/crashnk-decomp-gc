// REL unit .text 0x1EB888..0x1EB9D0: create-read-delete of a 0x20-byte SceneInfo object.
// Allocates the object, reads the word at the context's +0x390 offset, deletes
// it and returns the word.
#include "rel/vv_scene.h"

extern "C" extern char lbl_1_data_2B200[];

struct SceneInfoObj : SceneObj {
    u8 padC[0x10];
    RefT r1C;
    SceneInfoObj() {
        vt = (void**)lbl_1_data_2B200;
        r1C.p = 0;
    }
    ~SceneInfoObj() { vt = (void**)lbl_1_data_2B200; }
};

extern "C" u32 fn_1_1EB888() {
    SceneInfoObj* obj = new SceneInfoObj;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
