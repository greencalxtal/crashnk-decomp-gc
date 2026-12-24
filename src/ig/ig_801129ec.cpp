// Engine unit .text 0x801129EC..0x80112AFC: one-time setup of the three fields
// registered for a class (fn_801129EC): name table at lbl_80218818, a shared
// pool value cached in lbl_80240A78 and the vector and float defaults.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

struct FieldDesc {
    igU8 _00[0x24];
    igU8 flag24;  // 0x24
    igU8 _25[0x34 - 0x25];
    igU8 flag34;  // 0x34
    igU8 _35[0x38 - 0x35];
    void* ptr38;  // 0x38
};

struct Vec3f {
    igF32 x, y, z;
};

struct SetupContext {
    igU8 _00[0x34];
    void* _34; // argument of fn_800575B0
};

extern "C" {
extern void* lbl_802408C0;   // meta object of the class
extern igU8 lbl_80218818[];  // field names: +0x14, +0x38, +0x44, +0x50
extern igU32 lbl_80240A78;   // cached value, 0 until first use
extern igF32 lbl_801E7C20;   // default component of the vector
extern igF32 lbl_801E7C24;   // default value of the float field
extern SetupContext* lbl_802329D0;

igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
void* fn_80056674(void* meta, igS32 index);
void* fn_800575B0(void* p);
void fn_800ADC60(void* field, const Vec3f* v);
void fn_8003A1D4(void* field, igF32 value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);

void fn_801129EC(void) {
    void* meta = lbl_802408C0;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, (const char*)(lbl_80218818 + 0x14), 3);
    FieldDesc* f0 = (FieldDesc*)fn_80056674(meta, idx);
    if (lbl_80240A78 == 0)
        lbl_80240A78 = (igU32)fn_800575B0(lbl_802329D0->_34);
    f0->ptr38 = (void*)lbl_80240A78;
    f0->flag24 = 3;
    f0->flag34 = 1;
    void* f1 = fn_80056674(meta, idx + 1);
    igF32 c = lbl_801E7C20;
    Vec3f v = {c, c, c};
    fn_800ADC60(f1, &v);
    void* f2 = fn_80056674(meta, idx + 2);
    fn_8003A1D4(f2, lbl_801E7C24);
    fn_80056738(meta, (const char*)(lbl_80218818 + 0x38), (const char*)(lbl_80218818 + 0x44),
                (const char*)(lbl_80218818 + 0x50), idx);
}
}
