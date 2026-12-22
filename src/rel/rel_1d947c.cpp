// REL unit .text 0x1D947C..0x1D9604 (VV rendering: list lookups on one object).
//
// The object keeps two parallel capacity lists at 0x1C (arrays of 4-byte
// entries): fn_1_1D947C inserts a pointer into the first list, fn_1_1D951C
// removes it from the window [0x2C+0x30+0x34, +0x38) of the second.
// Type, member and helper names are local placeholders: only offsets, call
// targets and the refcount protocol are verified from the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

// Header of a refcounted object: vtable, then the reference count.
struct Rt {
    void** vt;
    u32 rc;
};

// Dynamic array of 4-byte entries.
struct List {
    u8 pad0[8];
    s32 count;      // 0x08
    u8 padC[4];
    void** items;   // 0x10
};

struct Obj {
    u8 pad0[0x1C];
    List* list;     // 0x1C
    u8 pad20[0xC];
    s32 unk2C;      // 0x2C
    s32 unk30;      // 0x30
    s32 unk34;      // 0x34
    s32 unk38;      // 0x38
};

extern "C" {
void fn_1_1DA200();
void fn_80112E94(Obj* self, void* item);
void fn_8011302C(Rt** out, Obj* self, s32 index);
void fn_800590E4(void* p);

static inline s32 findIndex(List* l, void* item) {
    for (s32 i = 0; i < l->count; i++) {
        if (item == l->items[i]) return i;
    }
    return -1;
}

void fn_1_1D947C(Obj* self, void* item) {
    fn_1_1DA200();
    s32 i = findIndex(self->list, item);
    if (i == -1) {
        fn_80112E94(self, item);
        self->unk38 = self->unk38 + 1;
    }
    fn_1_1DA200();
}

void fn_1_1D951C(Obj* self, void* item) {
    fn_1_1DA200();
    s32 idx = -1;
    s32 start = self->unk2C + self->unk30 + self->unk34;
    s32 i = start;
    s32 end = self->unk38 + start;
    for (; i < end; i++) {
        if (item == self->list->items[i]) {
            idx = i;
            break;
        }
    }
    if (idx != -1) {
        Rt* h;
        fn_8011302C(&h, self, idx);
        if (h) {
            h->rc = h->rc - 1;
            if ((h->rc & 0x7FFFFF) == 0) fn_800590E4(h);
        }
        self->unk38 = self->unk38 - 1;
    }
    fn_1_1DA200();
}
}
