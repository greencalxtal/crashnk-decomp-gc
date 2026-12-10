// Engine unit .text 0x800893F0..0x800895BC: attribute registration with
// seven fields (callbacks, a lazily created default object, a float default)
// and a two-word forwarder (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80239300;
extern char lbl_801FF198[];
extern void* lbl_8023A2A0;
extern igF32 lbl_801E6ED0;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_80031D30(void* field, const char* name);
void* fn_800575B0(void* context);
void fn_800710F8(void* field, igS32 value);
void fn_8003A1D4(void* field, igF32 value);
void fn_800C8150();
void fn_8001CBF4();
void fn_800890A8();
void fn_80089110();
void fn_800B3928(void* arg, igU32 a, igU32 b);
}

/* Attribute field: flag bytes at +0x26..+0x2C, callback/default pointers at
 * +0x30, +0x34 and +0x38. */
struct Field {
    igU8 _00[0x26];
    igU8 b26;       // 0x26
    igU8 b27;       // 0x27
    igU8 b28;       // 0x28
    igU8 _29[0x2C - 0x29];
    igU8 b2C;       // 0x2C
    igU8 _2D[3];
    void* p30;      // 0x30
    void* p34;      // 0x34
    void* p38;      // 0x38
};

extern "C" void fn_800893F0() {
    igMetaObject* meta = lbl_80239300;
    char* const base = lbl_801FF198;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 7);

    Field* field = (Field*)fn_80056674(meta, n);
    fn_80031D30(field, base + 0xE4);
    field->p34 = (void*)fn_800C8150;

    field = (Field*)fn_80056674(meta, n + 1);
    fn_80031D30(field, base + 0xE8);
    field->p34 = (void*)fn_800C8150;

    field = (Field*)fn_80056674(meta, n + 2);
    fn_80031D30(field, base + 0xEC);
    field->p34 = (void*)fn_8001CBF4;

    field = (Field*)fn_80056674(meta, n + 3);
    if (!lbl_8023A2A0)
        lbl_8023A2A0 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    field->p38 = lbl_8023A2A0;
    field->b28 = 1;
    field->b27 = 1;
    field->b2C = 3;

    field = (Field*)fn_80056674(meta, n + 4);
    fn_800710F8(field, 0);

    field = (Field*)fn_80056674(meta, n + 5);
    field->p30 = (void*)fn_800890A8;

    field = (Field*)fn_80056674(meta, n + 6);
    fn_8003A1D4(field, lbl_801E6ED0);
    field->b26 = 0;
    field->p30 = (void*)fn_80089110;

    fn_80056738(meta, base + 0x90, base + 0xAC, base + 0xC8, n);
}

extern "C" void fn_8008958C(void* self, void* arg) {
    fn_800B3928(arg, *(igU32*)((char*)self + 0x10), *(igU32*)((char*)self + 0x0C));
}
