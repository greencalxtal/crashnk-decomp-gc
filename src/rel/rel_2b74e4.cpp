// REL unit .text 0x2B74E4..0x2B7528 (carved from auto/tu_2b74e4):
// constructor of an object whose three base constructors each store a vtable
// at +0, then zeroes the fields at +4..+0x18.
typedef signed int s32;

struct Obj74E4 {
    void *vt;    // 0x00
    s32 f4;      // 0x04
    s32 f8;      // 0x08
    s32 fC;      // 0x0C
    s32 f10;     // 0x10
    s32 f14;     // 0x14
    s32 f18;     // 0x18
};

extern "C" {
extern void *lbl_1_data_38B70;
extern void *lbl_1_data_38B80;
extern void *lbl_1_data_38B58;
void fn_1_2B74E4(Obj74E4 *o);
}

void fn_1_2B74E4(Obj74E4 *o) {
    o->vt = &lbl_1_data_38B70;
    o->vt = &lbl_1_data_38B80;
    o->vt = &lbl_1_data_38B58;
    o->fC = 0;
    o->f10 = 0;
    o->f14 = 0;
    o->f18 = 0;
    o->f4 = 0;
    o->f8 = 0;
}
