// Engine unit .text 0x80091714..0x80091ACC: sixteen-field attribute
// registration with vector defaults and flag bytes (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_802394E0;
extern char lbl_802013E8[];
extern void* lbl_8023B010;
extern igF32 lbl_801E6F28;
extern igF32 lbl_801E6F2C;
extern igF32 lbl_801E6F30;
extern igF32 lbl_801E6F34;
extern igF32 lbl_801E6F38;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_80031D30(void* field, const char* name);
void* fn_800575B0(void* pool);
void fn_80045A94(void* field, igS32 n);
void fn_8001F2FC(void* field, igS32 n);
void fn_8003A1D4(void* field, igF32 angle);
void fn_800ADC60(void* self, const igF32* vec);
void fn_800AEF1C(void* self, const igF32* vec);

void fn_8009141C();
void fn_800C8544();
}

/* A registered meta field: the bytes and slots this unit writes. */
struct Field : igObject {
    igU8 _08[0x1E];
    igU8 b26;        // 0x26
    igU8 b27;        // 0x27
    igU8 b28;        // 0x28
    igU8 _29[3];
    igU8 b2C;        // 0x2C
    igU8 _2D[3];
    void* p30;       // 0x30
    void* p34;       // 0x34
    void* p38;       // 0x38
};

extern "C" void fn_80091714() {
    igMetaObject* meta = lbl_802394E0;
    char* const base = lbl_802013E8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 16);

    Field* field = (Field*)fn_80056674(meta, n);
    fn_80031D30(field, base + 0x1D8);
    field->p30 = (void*)fn_8009141C;
    field->p34 = (void*)fn_800C8544;

    field = (Field*)fn_80056674(meta, n + 1);
    fn_80045A94(field, -1);
    field->b26 = 0;
    field->b28 = 4;
    field->b27 = 4;
    field->b2C = 3;

    igF32 v2[3];
    igF32 v3[4];
    igF32 v4[4];
    igF32 v5[4];
    igF32 v6[3];
    igF32 v9[3];
    igF32 vB[3];
    igF32 vC[3];
    igF32 x, y;

    field = (Field*)fn_80056674(meta, n + 2);
    x = lbl_801E6F28;
    v2[0] = x;
    v2[1] = x;
    v2[2] = x;
    fn_800ADC60(field, v2);
    field->p30 = (void*)fn_8009141C;

    field = (Field*)fn_80056674(meta, n + 3);
    x = lbl_801E6F2C;
    v3[0] = x;
    v3[1] = x;
    v3[2] = x;
    v3[3] = lbl_801E6F30;
    fn_800AEF1C(field, v3);
    field->p30 = (void*)fn_8009141C;

    field = (Field*)fn_80056674(meta, n + 4);
    x = lbl_801E6F30;
    v4[0] = x;
    v4[1] = x;
    v4[2] = x;
    v4[3] = x;
    fn_800AEF1C(field, v4);
    field->p30 = (void*)fn_8009141C;

    field = (Field*)fn_80056674(meta, n + 5);
    x = lbl_801E6F28;
    v5[0] = x;
    v5[1] = x;
    v5[2] = x;
    v5[3] = lbl_801E6F30;
    fn_800AEF1C(field, v5);
    field->p30 = (void*)fn_8009141C;

    field = (Field*)fn_80056674(meta, n + 6);
    x = lbl_801E6F28;
    v6[0] = x;
    v6[1] = x;
    v6[2] = lbl_801E6F30;
    fn_800ADC60(field, v6);
    field->p30 = (void*)fn_8009141C;

    field = (Field*)fn_80056674(meta, n + 7);
    field->p30 = (void*)fn_8009141C;

    field = (Field*)fn_80056674(meta, n + 8);
    fn_8003A1D4(field, lbl_801E6F34);
    field->p30 = (void*)fn_8009141C;

    field = (Field*)fn_80056674(meta, n + 9);
    x = lbl_801E6F28;
    y = lbl_801E6F30;
    v9[1] = x;
    v9[0] = y;
    v9[2] = x;
    fn_800ADC60(field, v9);
    field->p30 = (void*)fn_8009141C;

    field = (Field*)fn_80056674(meta, n + 10);
    field->p30 = (void*)fn_8009141C;

    field = (Field*)fn_80056674(meta, n + 11);
    x = lbl_801E6F28;
    vB[0] = x;
    vB[1] = x;
    vB[2] = x;
    fn_800ADC60(field, vB);

    field = (Field*)fn_80056674(meta, n + 12);
    x = lbl_801E6F28;
    y = lbl_801E6F38;
    vC[2] = y;
    vC[0] = x;
    vC[1] = x;
    fn_800ADC60(field, vC);

    field = (Field*)fn_80056674(meta, n + 13);
    if (!lbl_8023B010)
        lbl_8023B010 = fn_800575B0(lbl_802329D0->_34);
    field->p38 = lbl_8023B010;
    field->b26 = 0;
    field->b28 = 1;
    field->b27 = 1;
    field->b2C = 3;

    field = (Field*)fn_80056674(meta, n + 14);
    fn_8001F2FC(field, 1);
    field->b26 = 0;

    field = (Field*)fn_80056674(meta, n + 15);
    fn_8001F2FC(field, 1);
    field->b26 = 0;

    fn_80056738(meta, base + 0x118, base + 0x158, base + 0x198, n);
}
