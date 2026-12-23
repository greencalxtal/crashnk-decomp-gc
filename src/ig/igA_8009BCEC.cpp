// Engine unit .text 0x8009BCEC..0x8009BE90: callback table registration plus
// the small accessors of a 16-bit field at +0x4C and the virtual dispatch that
// feeds a matrix into two vtable slots (6 functions). Reconstructed from the
// retail disassembly; every call's arguments were traced in the asm.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igS32 s32;
typedef igU16 u16;
typedef igU8 u8;

struct M44 {
    f32 m[16];
};

struct VTable {
    u8 _00[0x74];
    void (*f74)(void* self, void* m);
    u8 _78[0x330 - 0x78];
    void (*f330)(void* self, s32 count, void* m);
};

struct Obj {
    VTable* vt;
};

extern "C" {
extern void* lbl_802397A0;

struct Table {
    u8 _00[0x18];
    s32 f18[2];
    u8 _20[0x30 - 0x20];
    s32 f30[2];
    s32 f38[2];
    s32 f40[2];
};
extern Table lbl_802042C0;
extern s32 fn_80056B18(void* a);
extern void fn_800566BC(void* a, void* b, s32 c);
extern void* fn_80056674(void* a, s32 b);
extern void fn_80056738(void* a, void* b, void* c, void* d, s32 e);
extern void fn_8009B6CC();
extern void fn_800E3978(void* a, s32 b, void* c);
extern void fn_80086E74(void* a, s32 b);
extern void fn_80086E7C(void* a);
extern void fn_800A66FC(M44* m);
extern void fn_800A6E3C(void* out, void* m);
}

extern "C" void fn_8009BCEC() {
    Table* table = &lbl_802042C0;
    void* object = lbl_802397A0;
    s32 index = fn_80056B18(object);
    fn_800566BC(object, &table->f18, 2);
    void* e1 = fn_80056674(object, index + 1);
    *(void**)((char*)e1 + 0x30) = (void*)fn_8009B6CC;
    fn_80056738(object, &table->f30, &table->f38, &table->f40, index);
}

extern "C" void fn_8009BD7C(void* self, void* out) {
    fn_800E3978(out, *(u16*)((char*)self + 0x4C) + 0xA, (char*)self + 0xC);
}

extern "C" void fn_8009BDB0(void* self) {
    *(u16*)((char*)self + 0xA) = *(u16*)((char*)self + 0x4C);
}

extern "C" void fn_8009BDBC(void* self, s32 value) {
    *(u16*)((char*)self + 0x4C) = (u16)value;
    fn_80086E74(self, value);
}

extern "C" void fn_8009BDE0(void* self) {
    fn_80086E7C(self);
    fn_80086E74(self, (s32)*(u16*)((char*)self + 0x4C));
}

extern "C" void fn_8009BE1C(void* self, void* obj) {
    M44 m;
    fn_800A66FC(&m);
    ((Obj*)obj)->vt->f330(obj, *(u16*)((char*)self + 0x4C) + 0xA, &m);
    ((Obj*)self)->vt->f74(self, &m);
}

// 0x8009BE90: forwards the matrix argument to the normaliser, with the
// object's +0xC vector as the destination.
extern "C" void fn_8009BE90(void* self, void* m) {
    fn_800A6E3C((char*)self + 0xC, m);
}
