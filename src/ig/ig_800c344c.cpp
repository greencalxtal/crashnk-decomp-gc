// Engine unit .text 0x800C344C..0x800C3FE4 (fn_800C344C): the field
// initialiser of one class. It reads the class meta object from lbl_8023A728,
// asks the builder for the first free field index n, then configures about
// 110 fields by index n+k (types, sizes, default values, cached globals) and
// finally stores the post-init callback fn_800C3FE4 at meta+0x40.
// Each field lookup is fn_80056674(meta, n+k); the index offsets and the
// constants below were traced in the retail asm (one call per statement).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_8023A728;
extern char lbl_8020B000[];
extern void* lbl_8023A700;
extern void* lbl_8023AB90;
extern void* lbl_8023ACC8;
extern void* lbl_80242568;
extern void* lbl_80239B54;
extern igF32 lbl_801E7320;
extern igF32 lbl_801E7324;
extern igF32 lbl_801E7328;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* names, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 first);
void* fn_800575B0(void* context);
void fn_800ADDB8(void);
void fn_80031D30(void* field, const char* name);
void fn_80045500(void* field, igS32 value);
void fn_80045A94(void* field, igS32 value);
void fn_8001F2FC(void* field, igS32 value);
void fn_80020F90(void* field, igS32 value);
void fn_800318C8(void* field, igS32 value);
void fn_8002153C(void* field, igS32 value);
void fn_800710F8(void* field, igS32 value);
void fn_80066930(void* field, igS32 value);
void fn_8003A1D4(void* field, igF32 value);
void fn_800AEF1C(void* field, igF32* vector);
void fn_8001CBF4(void);
void fn_800C3FE4(void);
}

/* Field record returned by fn_80056674: type word at +0x34, default
 * pointers at +0x38 and +0x3C, byte flags at +0x35, +0x40 and +0x41. */
struct MetaField {
    igU8  _00[0x34];
    igU32 _34;
    void* _38;
    void* _3C;
    igU8  _40;
    igU8  _41;
};

static MetaField* F(igMetaObject* meta, igS32 index) {
    return (MetaField*)fn_80056674(meta, index);
}

/* Field of index i with its type word set to v. */
static MetaField* typed(igMetaObject* meta, igS32 index, igU32 v) {
    MetaField* f = F(meta, index);
    f->_34 = v;
    return f;
}

/* Shared default object of a global slot, created on first use. */
static void* cached(void** slot) {
    if (!*slot)
        *slot = fn_800575B0(lbl_802329D0->_34);
    return *slot;
}

/* Attribute flags of a field whose default is lbl_80239B54. */
static void attribute(MetaField* f) {
    if (!lbl_80239B54)
        fn_800ADDB8();
    f->_3C = lbl_80239B54;
    ((igU8*)f)[0x35] = 1;
    f->_40 = 1;
    f->_41 = 1;
}

extern "C" void fn_800C344C() {
    igMetaObject* meta = lbl_8023A728;
    char* const base = lbl_8020B000;
    igS32 n = fn_80056B18(meta);
    igF32 vec[4];
    MetaField* f;

    fn_800566BC(meta, base + 0x2C, 0x9A);

    fn_80045500(typed(meta, n + 3, 0x10), -1);
    fn_80045A94(F(meta, n + 4), -1);
    fn_80045A94(F(meta, n + 6), -1);
    fn_80045A94(F(meta, n + 9), -1);
    fn_80045A94(F(meta, n + 0xA), -1);
    fn_8001F2FC(F(meta, n + 0xB), 1);

    typed(meta, n + 0xC, 0x10);
    f = F(meta, n + 0xE);
    f->_38 = (void*)0x10;
    fn_800318C8(f, 0);
    f->_34 = (igU32)(void*)fn_8001CBF4;

    f = F(meta, n + 0xF);
    f->_38 = (void*)0x10;
    fn_800318C8(f, 0);
    f->_34 = (igU32)(void*)fn_8001CBF4;

    typed(meta, n + 0x10, 0x10);
    fn_80020F90(typed(meta, n + 0x13, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x14, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x15, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x16, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x17, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x18, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x19, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x1A, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x1B, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x1C, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x1D, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x1E, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x1F, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x20, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x21, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x22, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x23, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x24, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x25, 0x10), 0);

    fn_80045A94(F(meta, n + 0x27), -1);

    vec[0] = vec[1] = vec[2] = vec[3] = lbl_801E7320;
    fn_800AEF1C(F(meta, n + 0x2A), vec);
    fn_8003A1D4(F(meta, n + 0x2B), lbl_801E7324);
    fn_80066930(F(meta, n + 0x31), 0x280);
    fn_80066930(F(meta, n + 0x32), 0x1E0);
    fn_8003A1D4(F(meta, n + 0x34), lbl_801E7324);
    fn_80066930(F(meta, n + 0x35), 0x280);
    fn_80066930(F(meta, n + 0x36), 0x1E0);

    F(meta, n + 0x37)->_38 = cached(&lbl_8023A700);
    F(meta, n + 0x38)->_38 = cached(&lbl_8023AB90);
    F(meta, n + 0x39)->_38 = cached(&lbl_8023ACC8);
    fn_80045A94(F(meta, n + 0x3E), -1);

    F(meta, n + 0x41)->_38 = cached(&lbl_80242568);
    F(meta, n + 0x42)->_38 = cached(&lbl_80242568);

    f = F(meta, n + 0x4B);
    fn_80031D30(f, base + 0x1430);
    f->_34 = (igU32)(void*)fn_8001CBF4;
    f = F(meta, n + 0x4E);
    fn_80031D30(f, base + 0x1434);
    f->_34 = (igU32)(void*)fn_8001CBF4;
    f = F(meta, n + 0x4F);
    fn_80031D30(f, base + 0x1438);
    f->_34 = (igU32)(void*)fn_8001CBF4;

    fn_80045A94(F(meta, n + 0x54), 0x280);
    fn_80045A94(F(meta, n + 0x55), 0x1E0);
    fn_8001F2FC(F(meta, n + 0x56), 1);
    fn_8001F2FC(F(meta, n + 0x57), 1);
    fn_8001F2FC(F(meta, n + 0x58), 1);
    fn_8001F2FC(F(meta, n + 0x59), 1);

    f = F(meta, n + 0x5A);
    fn_80031D30(f, base + 0x143C);
    f->_34 = (igU32)(void*)fn_8001CBF4;
    f = F(meta, n + 0x5C);
    fn_80031D30(f, base + 0x1440);
    f->_34 = (igU32)(void*)fn_8001CBF4;
    fn_8001F2FC(F(meta, n + 0x5D), 1);

    f = F(meta, n + 0x5F);
    fn_80031D30(f, base + 0x1444);
    f->_34 = (igU32)(void*)fn_8001CBF4;
    f = F(meta, n + 0x61);
    fn_80031D30(f, base + 0x1448);
    f->_34 = (igU32)(void*)fn_8001CBF4;
    f = F(meta, n + 0x62);
    fn_80031D30(f, base + 0x144C);
    f->_34 = (igU32)(void*)fn_8001CBF4;
    f = F(meta, n + 0x65);
    fn_80031D30(f, base + 0x1450);
    f->_34 = (igU32)(void*)fn_8001CBF4;

    vec[0] = vec[1] = vec[2] = vec[3] = lbl_801E7320;
    fn_800AEF1C(F(meta, n + 0x66), vec);
    fn_8003A1D4(F(meta, n + 0x67), lbl_801E7324);
    fn_8003A1D4(F(meta, n + 0x68), lbl_801E7328);
    fn_8001F2FC(F(meta, n + 0x6B), 1);

    f = F(meta, n + 0x6E);
    fn_80031D30(f, base + 0x1454);
    f->_34 = (igU32)(void*)fn_8001CBF4;
    fn_80045A94(F(meta, n + 0x6F), 2);
    fn_80045A94(F(meta, n + 0x70), 1);
    fn_8001F2FC(F(meta, n + 0x71), 1);
    fn_8002153C(F(meta, n + 0x72), 0);

    typed(meta, n + 0x74, 0x10);
    f = F(meta, n + 0x75);
    fn_80031D30(f, base + 0x1458);
    f->_34 = (igU32)(void*)fn_8001CBF4;
    typed(meta, n + 0x7B, 8);
    fn_8003A1D4(F(meta, n + 0x80), lbl_801E7324);

    attribute(F(meta, n + 0x81));
    attribute(F(meta, n + 0x83));

    typed(meta, n + 0x85, 4);
    f = F(meta, n + 0x86);
    f->_38 = (void*)4;
    fn_800318C8(f, 0);
    f->_34 = (igU32)(void*)fn_8001CBF4;

    typed(meta, n + 0x87, 4);
    f = F(meta, n + 0x88);
    f->_38 = (void*)0x10;
    fn_800318C8(f, 0);
    f->_34 = (igU32)(void*)fn_8001CBF4;

    typed(meta, n + 0x89, 0x10);
    fn_80045500(typed(meta, n + 0x8A, 4), -1);

    fn_80020F90(typed(meta, n + 0x8C, 4), 0);
    fn_80020F90(typed(meta, n + 0x8D, 4), 0);
    fn_80020F90(typed(meta, n + 0x8E, 4), 0);
    fn_80020F90(typed(meta, n + 0x8F, 4), 0);
    fn_80020F90(typed(meta, n + 0x90, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x91, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x92, 0x10), 0);
    fn_80020F90(typed(meta, n + 0x93, 0x10), 0);

    typed(meta, n + 0x94, 4);
    typed(meta, n + 0x95, 4);
    typed(meta, n + 0x96, 0x10);
    fn_800710F8(F(meta, n + 0x98), 0);

    f = F(meta, n + 0x99);
    fn_80031D30(f, base + 0x145C);
    f->_34 = (igU32)(void*)fn_8001CBF4;
    fn_80056738(meta, base + 0xCF8, base + 0xF60, base + 0x11C8, n);

    *(void**)((char*)meta + 0x40) = (void*)fn_800C3FE4;
}
