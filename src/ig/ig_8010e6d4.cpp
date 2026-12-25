// ig unit .text 0x8010E6D4-0x8010E8A8
// Registers the seven fields of the meta object lbl_80240390: an identity
// matrix, two object fields and two floats get default values.
#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_80240390;
extern char lbl_802182E0[];
extern void* lbl_80239378;
extern void* lbl_80239928;
extern const igF32 lbl_801E7C08; // 1
extern const igF32 lbl_801E7C0C; // 0
extern const igF32 lbl_801E7C10; // 2
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, int n);
void* fn_80056674(igMetaObject* meta, igS32 index);
void* fn_800575B0(void* pool);
void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 first);
void fn_800A9634(void* field, const igF32* matrix);
void fn_8003A1D4(void* field, igF32 value);
void fn_80056B24(void* callback);
void fn_8010E8D4();
}

template <class T>
static inline T load(T& slot) { return slot; }

static inline void setObject(char* field, void*& shared) {
    if (shared == 0)
        shared = fn_800575B0(load(lbl_802329D0)->_34);
    *(void**)(field + 0x38) = load(shared);
    field[0x34] = 1;
}

#pragma opt_propagation off // retail keeps the copy of the meta pointer
extern "C" void fn_8010E6D4() {
    igMetaObject* meta = load(lbl_80240390);
    char* const data = lbl_802182E0;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x24, 7);

    void* field = fn_80056674(meta, first);
    igF32 zero, one;
    one = lbl_801E7C08;
    zero = lbl_801E7C0C;
    /* m[0..3] is an unused (1,0,0,0) that retail stores as well. */
    igF32 m[20];
    m[0] = one;   m[1] = zero;  m[2] = zero;  m[3] = zero;
    m[4] = one;   m[5] = zero;  m[6] = zero;  m[7] = zero;
    m[8] = zero;  m[9] = one;   m[10] = zero; m[11] = zero;
    m[12] = zero; m[13] = zero; m[14] = one;  m[15] = zero;
    m[16] = zero; m[17] = zero; m[18] = zero; m[19] = one;
    fn_800A9634(field, &m[4]);

    setObject((char*)fn_80056674(meta, first + 3), lbl_80239378);
    fn_8003A1D4(fn_80056674(meta, first + 4), lbl_801E7C08);
    fn_8003A1D4(fn_80056674(meta, first + 5), lbl_801E7C10);
    setObject((char*)fn_80056674(meta, first + 6), lbl_80239928);

    fn_80056738(meta, data + 0xB4, data + 0xD0, data + 0xEC, first);
    fn_80056B24((void*)fn_8010E8D4);
}
#pragma opt_propagation reset
