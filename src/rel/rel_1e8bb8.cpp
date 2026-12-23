// REL unit .text 0x1E8BB8..0x1E8E0C: builds a temporary vvDBGeometryAttr to
// read one of its default words (the member offset held by the global object
// at +0x390). Class layout names are placeholders.
#include "rel/vv_particle.h"

extern "C" {
void fn_80007024(void* array, void (*ctor)(), void (*dtor)(), u32 size, u32 count);
void fn_80006FAC(void* array, void (*dtor)(), u32 size, u32 count);
void fn_1_128F8();
void fn_1_1E61E4();
extern char lbl_801FEB08[];
extern char lbl_1_data_2A2D0[];
extern char lbl_80200D10[];
extern char lbl_80200DB0[];
extern char lbl_1_data_2A548[];
}

struct Attr : ObjBase {
    Attr() { vt = (void**)lbl_801FEB08; }
};
struct AttrNamed : Attr {
    AttrNamed() { vt = (void**)lbl_1_data_2A2D0; }
};
struct Geometry : AttrNamed {
    u8 pad08[4];
    RefT r0C;
    RefT r10;
    u8 pad14[0xC];
    RefT r20;
    u8 pad24[4];
    RefT r28;
    RefT r2C;
    Geometry() {
        vt = (void**)lbl_80200D10;
        r0C.p = 0;
        r10.p = 0;
        r20.p = 0;
        r28.p = 0;
        r2C.p = 0;
    }
    ~Geometry() { vt = (void**)lbl_80200D10; }
};
struct Geometry15 : Geometry {
    RefT r30;
    Geometry15() {
        vt = (void**)lbl_80200DB0;
        r30.p = 0;
    }
    ~Geometry15() { vt = (void**)lbl_80200DB0; }
};
struct DBGeometry : Geometry15 {
    u8 buffers[8];  // +0x34: two handles
    DBGeometry() {
        vt = (void**)lbl_1_data_2A548;
        fn_80007024(buffers, fn_1_1E61E4, fn_1_128F8, 4, 2);
    }
    ~DBGeometry() {
        vt = (void**)lbl_1_data_2A548;
        fn_80006FAC(buffers, fn_1_128F8, 4, 2);
    }
};

extern "C" u32 fn_1_1E8BB8() {
    DBGeometry* obj = new DBGeometry;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
