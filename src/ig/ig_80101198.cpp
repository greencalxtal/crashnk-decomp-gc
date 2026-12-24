// Engine unit .text 0x80101198..0x80101D1C: field registration of the
// igCommonTraversal meta object (retail fn_80101198, 1 function; the field
// names, globals and offsets are the three tables at lbl_802165F8 + 0x378).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_meta_object.h"

extern "C" {
extern igMetaObject* lbl_8023F728;
extern char lbl_802165F8[];
extern igF32 lbl_801E7B78; /* 1.0f */
extern igF32 lbl_801E7B7C; /* 0.0f */

extern void* lbl_8023EC38;
extern void* lbl_802422E0;
extern void* lbl_8023B010;
extern void* lbl_8023A2A8;
extern void* lbl_80239290;
extern void* lbl_802392D0;
extern void* lbl_80241FF8;
extern void* lbl_80241B48;
extern void* lbl_80241B50;
extern void* lbl_80241B60;
extern void* lbl_80241B78;
extern void* lbl_80241B68;
extern void* lbl_80241B70;
extern void* lbl_80241B58;
extern void* lbl_80239578;
extern void* lbl_802395A0;
extern void* lbl_80242590;
extern void* lbl_80242560;
extern void* lbl_802422F0;
extern void* lbl_80232AF8;
extern void* lbl_80233B00;
extern void* lbl_80240A80;
extern void* lbl_80241B38;
extern void* lbl_80239780;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_80048270(void* field, long long value);
void* fn_800575B0(void* context);
void fn_800A9634(void* field, const igF32* m);
void fn_80056B24(void* callback);
void fn_80101D48();
}

/* Meta field: flag at +0x26, flags byte at +0x34, default value at +0x38. */
struct Field {
    igU8 _00[0x26];
    igU8 flag26;
    igU8 _27[0x34 - 0x27];
    igU8 flag;
    igU8 _35[3];
    void* value;
};

/* The shared default object is created on first use from the engine context. */
static inline void* shared(void*& global) {
    if (!global)
        global = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    return global;
}

/* Default value: the identity matrix (retail also stores an unused (1,0,0,0)
 * next to each one; those dead stores are not reproduced). */
static inline void setIdentity(void* field) {
    igF32 one = lbl_801E7B78;
    igF32 zero = lbl_801E7B7C;
    igMatrix44f m;
    for (igS32 r = 0; r < 4; r++)
        for (igS32 c = 0; c < 4; c++)
            m.m[r][c] = r == c ? one : zero;
    fn_800A9634(field, m.m[0]);
}

#define FIELD(i) ((Field*)fn_80056674(meta, n + (i)))
#define DEFAULT(i, global)             \
    f = FIELD(i);                      \
    f->value = shared(global)
#define DEFAULT_FLAG(i, global)        \
    DEFAULT(i, global);                \
    f->flag = 1
#define DEFAULT_FLAG26(i, global)      \
    DEFAULT_FLAG(i, global);           \
    f->flag26 = 0

extern "C" void fn_80101198() {
    igMetaObject* meta = lbl_8023F728;
    char* const base = lbl_802165F8;
    igS32 n = fn_80056B18(meta);
    Field* f;
    fn_800566BC(meta, base + 0x78, 0x23);

    DEFAULT_FLAG(0, lbl_8023EC38);
    DEFAULT_FLAG(1, lbl_802422E0);
    DEFAULT(2, lbl_8023B010);
    DEFAULT(3, lbl_8023A2A8);
    DEFAULT(4, lbl_80239290);
    DEFAULT_FLAG(5, lbl_802392D0);
    DEFAULT_FLAG(6, lbl_80241FF8);
    DEFAULT_FLAG(7, lbl_80241B48);
    DEFAULT_FLAG(8, lbl_80241B50);
    DEFAULT_FLAG(9, lbl_80241B60);
    DEFAULT_FLAG(10, lbl_80241B78);
    DEFAULT_FLAG(11, lbl_80241B68);
    DEFAULT_FLAG(12, lbl_80241B70);
    DEFAULT_FLAG(13, lbl_80241B58);
    setIdentity(FIELD(14));
    setIdentity(FIELD(15));
    DEFAULT_FLAG(17, lbl_80239578);
    DEFAULT_FLAG(18, lbl_802395A0);
    DEFAULT_FLAG(19, lbl_80242590);
    DEFAULT_FLAG26(20, lbl_80242560);
    f = FIELD(21);
    fn_80048270(f, -1);
    f->flag26 = 0;
    FIELD(22)->flag26 = 0;
    DEFAULT_FLAG26(23, lbl_802422F0);
    DEFAULT_FLAG26(24, lbl_802422F0);
    DEFAULT_FLAG26(25, lbl_80232AF8);
    DEFAULT_FLAG26(26, lbl_80233B00);
    DEFAULT_FLAG26(27, lbl_80240A80);
    DEFAULT_FLAG26(28, lbl_80241B38);
    setIdentity(FIELD(29));
    DEFAULT_FLAG(30, lbl_80239780);
    FIELD(31)->flag26 = 0;
    f = FIELD(32);
    setIdentity(f);
    f->flag26 = 0;
    f = FIELD(33);
    setIdentity(f);
    f->flag26 = 0;
    FIELD(34)->flag26 = 0;

    fn_80056738(meta, base + 0x378, base + 0x404, base + 0x490, n);
    fn_80056B24((void*)fn_80101D48);
}
