// REL unit .text 0xCD874..0xCDD90 (weapons/items: item icon set and its
// per-kind creation; auto unit tu_0cd874).
//
// fn_1_CD874 lays out the two-digit item count: it formats count/10 and
// count%10 into two strings, positions the +0x20 widget and creates/reuses
// the three +0x40 icon handles through fn_1_68E30, each placed one step
// higher and registered with fn_1_CC46C.
// fn_1_CDA4C runs the base update (fn_1_CC634), then either refreshes the
// icon set (fn_1_CD874) or looks the +0x18 id up in the lbl_1_bss_1ED2C
// table (fn_1_813A4 key, linear fn_8003D81C scan) and creates the +0x20
// handle for it; it always copies +0x18 to +0x14.
// fn_1_CDBAC creates the icon handle for a kind: the +0x28 slot index comes
// from a switch (1 -> 0, 2 -> 1, 3..5 -> 2, 6..0xF -> 3) and the name from the
// same table lookup; the +0xB8 "visible" path creates the first slot through
// lbl_1_data_11C74 once fn_1_7FF50 reaches 0xD.
//
// When the table lookup misses, retail indexes the table with -1 and reads
// four bytes before it (base - 4); the same pointer arithmetic is kept here.
// A kind outside 1..0xF makes the +0x28 slot index -1, which retail lets
// alias the +0x24 word; the index arithmetic is kept over the object bytes.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0cd874.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Widget {
    u8 pad0[0x60];
    u8 b60;  // 0x60
};

struct Handle {
    Widget* obj;  // 0x00
};

struct Sub {
    u8 pad0[0x38];
    u8 b38;  // 0x38
    u8 pad39[7];
    u8 b40;  // 0x40
};

struct Table {
    u8 pad0[0x10];
    u8* f10;  // 0x10, entries of 8 bytes
    s32 f14;  // 0x14
};

struct Mgr {
    u8 pad0[0x34];
    Table* f34;  // 0x34
};

struct Self {
    u8 pad0[8];
    Sub* f8;  // 0x08
    s32 fC;   // 0x0C
    s32 f10;  // 0x10
    s32 f14;  // 0x14
    s32 f18;  // 0x18
    s32 f1C;  // 0x1C
    Handle* f20;  // 0x20
    u8 pad24[4];
    Handle* f28[4];  // 0x28..0x38
    u8 pad38[8];
    Handle* f40[3];  // 0x40..0x4C
};

extern "C" {
extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_1ED2C;
extern char lbl_1_data_11C68[];
extern char lbl_1_data_11C74[];
extern void* lbl_1_rodata_15570[];
extern f32 lbl_1_rodata_1557C;
extern f32 lbl_1_rodata_15580;
extern f32 lbl_1_rodata_15584;
extern f32 lbl_1_rodata_15588;
extern f32 lbl_1_rodata_1552C;
extern f32 lbl_1_rodata_15538;

void* fn_1_68E30(void* pool, void* name, s32 a, void* b);
void fn_1_6C33C(void* stream, f32* vec);
void fn_1_CC46C(void* self, void* handle, s32 a);
void fn_1_CC634(void* self);
u32 fn_1_813A4(s32 id);
s32 fn_8003D81C(void* entry, u32 key);
u32 fn_1_7FF50(void* mgr, s32 a);
int sprintf(char* buf, const char* fmt, ...);
}

extern "C" void fn_1_CD874(Self* self) {
    s32 count = self->f1C;
    if (count <= 0) {
        return;
    }
    char str1[0x20];
    char str2[0x20];
    void* names[3];
    sprintf(str1, lbl_1_data_11C68, count / 10);
    sprintf(str2, lbl_1_data_11C68, count - (count / 10) * 10);
    int twoDigit = count >= 10;
    f32 y = twoDigit ? lbl_1_rodata_1557C : lbl_1_rodata_15580;
    if (self->f20) {
        f32 v[3] = {y, lbl_1_rodata_1552C, lbl_1_rodata_1552C};
        fn_1_6C33C(self->f20, v);
    }
    y += lbl_1_rodata_15584;
    names[0] = lbl_1_rodata_15570[0];
    names[1] = str1;
    names[2] = str2;
    for (s32 i = 0; i < 3; i++) {
        if (i == 1 && !twoDigit) {
            continue;
        }
        if (i == 2 && twoDigit) {
            y -= lbl_1_rodata_15538;
        }
        self->f40[i] = (Handle*)fn_1_68E30(lbl_1_bss_16CB0, names[i], 1, 0);
        self->f40[i]->obj->b60 = 0;
        f32 v[3] = {y, lbl_1_rodata_1552C, lbl_1_rodata_1552C};
        fn_1_6C33C(self->f40[i], v);
        y += lbl_1_rodata_15588;
        fn_1_CC46C(self, self->f40[i], 0);
    }
}

extern "C" s32 fn_1_CDA4C(Self* self) {
    Sub* sub = self->f8;
    Mgr* mgr = (Mgr*)lbl_1_bss_1ED2C;
    fn_1_CC634(self);
    if (sub->b40) {
        return 0;
    }
    if (self->f18) {
        if (sub->b38) {
            fn_1_CD874(self);
        } else {
            u32 key = fn_1_813A4(self->f18);
            Table* table = mgr->f34;
            u8* base = table->f10;
            u8* found = 0;
            for (s32 i = 0; i < table->f14; i++) {
                if (fn_8003D81C(*(void**)(base + i * 8), key) == 0) {
                    found = base + i * 8;
                    break;
                }
            }
            // Retail reads base-4 when the lookup misses (index -1).
            s32 idx = found ? (s32)(found - base) / 8 : -1;
            void* name = *(void**)(base + idx * 8 + 4);
            self->f20 = (Handle*)fn_1_68E30(lbl_1_bss_16CB0, name, 1, 0);
            self->f20->obj->b60 = 0;
            fn_1_CC46C(self, self->f20, 0);
            f32 v[3] = {lbl_1_rodata_1552C, lbl_1_rodata_1552C,
                        lbl_1_rodata_1552C};
            fn_1_6C33C(self->f20, v);
            fn_1_CD874(self);
        }
    }
    self->f14 = self->f18;
    return 1;
}

extern "C" void fn_1_CDBAC(Self* self, s32 kind) {
    Mgr* mgr = (Mgr*)lbl_1_bss_1ED2C;
    if (self->f8->b40) {
        if (fn_1_7FF50(mgr, 3) < 0xD) {
            return;
        }
        if (self->f28[0]) {
            return;
        }
        self->f28[0] = (Handle*)fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11C74, 1,
                                          0);
        self->f28[0]->obj->b60 = 0;
        fn_1_CC46C(self, self->f28[0], 1);
        return;
    }
    s32 idx;
    switch (kind) {
    case 1:
        idx = 0;
        break;
    case 2:
        idx = 1;
        break;
    case 3:
    case 4:
    case 5:
        idx = 2;
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        idx = 3;
        break;
    default:
        idx = -1;  // retail then aliases the +0x24 word
        break;
    }
    // The slot address is kept as byte arithmetic: an index of -1 points at
    // the word before the array, as in retail.
    Handle** slot = (Handle**)((u8*)self + 0x28 + idx * 4);
    if (*slot) {
        return;
    }
    u32 key = fn_1_813A4(kind);
    Table* table = mgr->f34;
    u8* base = table->f10;
    u8* found = 0;
    for (s32 i = 0; i < table->f14; i++) {
        if (fn_8003D81C(*(void**)(base + i * 8), key) == 0) {
            found = base + i * 8;
            break;
        }
    }
    s32 pos = found ? (s32)(found - base) / 8 : -1;
    void* name = *(void**)(base + pos * 8 + 4);
    *slot = (Handle*)fn_1_68E30(lbl_1_bss_16CB0, name, 1, 0);
    (*slot)->obj->b60 = 0;
    fn_1_CC46C(self, *slot, idx + 1);
}
