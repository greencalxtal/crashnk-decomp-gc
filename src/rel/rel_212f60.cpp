// REL unit .text 0x212F60..0x2130A0: registers the five meta fields of the
// class whose meta object is lbl_1_bss_5D538 (same shape as fn_80098538).
//
// Names are local placeholders: only offsets, constants and call targets are
// verified from retail.

typedef unsigned char u8;
typedef short s16;

struct MetaField {
    u8 _00[0x14];
    s16 f14;    // 0x14
    u8 _16[0x1E];
    u8 f34;     // 0x34
    u8 _35[3];
    void* f38;  // 0x38
};

struct Context {
    u8 _00[0x34];
    void* f34;  // 0x34
};

extern "C" {
extern void* lbl_1_bss_5D538;
extern void* lbl_1_bss_5D530;
extern void* lbl_80233CA8;
extern Context* lbl_802329D0;
extern char lbl_1_data_2F010[];
int fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* names, int count);
MetaField* fn_80056674(void* meta, int index);
void fn_80056738(void* meta, void* a, void* b, void* c, int index);
void* fn_800575B0(void* context);
}

#pragma opt_propagation off
extern "C" void fn_1_212F60() {
    void*& slot = lbl_1_bss_5D538;
    void* current = slot;
    void* meta = current;
    char* table = lbl_1_data_2F010;
    int index = fn_80056B18(meta);
    fn_800566BC(meta, table + 0xE90, 5);
    MetaField* f = fn_80056674(meta, index + 1);
    f->f14 = 8;
    f = fn_80056674(meta, index + 2);
    if (lbl_80233CA8 == 0)
        lbl_80233CA8 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_80233CA8;
    f = fn_80056674(meta, index + 3);
    if (lbl_1_bss_5D530 == 0)
        lbl_1_bss_5D530 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_1_bss_5D530;
    f->f34 = 1;
    f = fn_80056674(meta, index + 4);
    f->f14 = 0x40E0;
    fn_80056738(meta, table + 0xEF8, table + 0xF0C, table + 0xF20, index);
}
