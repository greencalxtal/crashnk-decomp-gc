// REL unit .text 0xCEE98..0xCEFB4 (weapons: item effect resource creation,
// suffix of auto unit tu_cd874; the rest stays auto).
//
// fn_1_CEE98: returns when the descriptor's +0x40 byte or the +0x24 handle is
// set. Else it picks a resource descriptor by the +0x24 kind (2..4, 5..7,
// 8..0xA, 0xB..0xD -> lbl_1_data_11B88 + 0x1CC/0x1E0/0x1F4/0x208, none
// otherwise), creates the handle with fn_1_68E30(pool, descriptor, 1), clears
// the created object's +0x60 byte, fills it with fn_1_CC46C(self, handle, 0),
// sets a zero vector through fn_1_6C33C, enables it with fn_1_6C43C and arms
// the +0x70 timer at 0x3E8.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_cd874.s. Every call's arguments were
// traced in the asm.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;

struct DescCE {
    u8 pad0[0x24];
    s32 f24;  // 0x24
    u8 pad28[0x40 - 0x28];
    u8 b40;  // 0x40
};

struct SelfCE9 {
    u8 pad0[8];
    DescCE* f8;  // 0x08
    u8 padC[0x24 - 0xC];
    void* f24;  // 0x24
    u8 pad28[0x70 - 0x28];
    u32 f70;  // 0x70
};

struct VecCE9 {
    f32 x, y, z;
};

extern "C" {

extern char lbl_1_data_11B88[];
extern void* lbl_1_bss_16CB0;
extern const f32 lbl_1_rodata_1552C;

void* fn_1_68E30(void* pool, void* desc, s32 one);
void fn_1_CC46C(void* self, void* handle, s32 idx);
void fn_1_6C33C(void* obj, VecCE9* v);
void fn_1_6C43C(void* obj, s32 v);

void fn_1_CEE98(SelfCE9* self) {
    char* base = lbl_1_data_11B88;
    void* desc = 0;
    s32 kind;
    VecCE9 v;

    if (self->f8->b40 != 0 || self->f24 != 0) {
        return;
    }
    kind = self->f8->f24;
    if (kind >= 2 && kind <= 4) {
        desc = base + 0x1CC;
    } else if (kind >= 5 && kind <= 7) {
        desc = base + 0x1E0;
    } else if (kind >= 8 && kind <= 0xA) {
        desc = base + 0x1F4;
    } else if (kind >= 0xB && kind <= 0xD) {
        desc = base + 0x208;
    }
    self->f24 = fn_1_68E30(*(void**)&lbl_1_bss_16CB0, desc, 1);
    *(u8*)((char*)*(void**)self->f24 + 0x60) = 0;
    fn_1_CC46C(self, self->f24, 0);
    v.x = lbl_1_rodata_1552C;
    v.y = lbl_1_rodata_1552C;
    v.z = lbl_1_rodata_1552C;
    fn_1_6C33C(self->f24, &v);
    fn_1_6C43C(self->f24, 1);
    self->f70 = 0x3E8;
}

}  // extern "C"
