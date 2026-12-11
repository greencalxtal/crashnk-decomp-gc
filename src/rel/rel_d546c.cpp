// REL unit .text 0xD546C..0xD5794 (weapons: per-entry item update, hot census
// function; prefix of auto unit tu_0d546c, the rest stays auto).
//
// fn_1_D546C: one-time init (+0x14 through fn_1_D78D0, +0x15 through
// fn_1_D6B20 when the manager has a current item), then walks the
// lbl_1_bss_967C list (skipping entries whose id+0x10000 is 0xFFFF, whose
// +0x38 mask hits the id, or whose +0x8 byte equals the iterator byte). For
// an entry with +0x38 bit 2 it aims fn_1_13AFBC(self+0x10, &out, &pos,
// entry+0x78->+0x5C + the manager +0x50 float, pos) and on a hit dispatches
// out->+0x40 through vtable slot 0x40 with the entry. Otherwise it picks a
// per-kind speed/radius (switch on the +0x8 byte: 0x24, 0x25, 0x26, 0x27,
// 0x28, default), skips it below the rodata limit, adds the manager float and
// aims the same call, dispatching through vtable slot 0x44.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0d546c.s. Every call's arguments were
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

struct NodeD54 {
    NodeD54* next;  // 0x00
    u32 pad4;
    void* val;  // 0x08
};

struct ItD54 {
    u32 f0;  // 0x00
    u32 f4;  // 0x04
    u32 f8;  // 0x08
    u8 fC;   // 0x0C
    u8 padD[3];
};

struct EntD54 {
    u8 pad0[8];
    u8 b8;  // 0x08
    u8 pad9[0x10 - 9];
    f32 x, y, z;  // 0x10
    u8 pad1C[0x38 - 0x1C];
    u32 f38;  // 0x38
    u8 pad3C[0x78 - 0x3C];
    void* f78;  // 0x78
};

struct SelfD54 {
    u8 pad0[0x10];
    void* f10;  // 0x10
    u8 b14;     // 0x14
    u8 b15;     // 0x15
};

struct VecD54 {
    f32 x, y, z;
};

extern "C" {

extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_2C318;
extern void* lbl_1_bss_60E68;
extern void* lbl_1_bss_3ECE4;
extern const f32 lbl_1_rodata_156E8;
extern const f32 lbl_1_rodata_156EC;
extern const f32 lbl_1_rodata_156F0;

void fn_1_D78D0(void* self);
void fn_1_D6B20(void* self, void* item);
void fn_1_2D79C(void* out, void* src, u32 a, u32 b);
void fn_1_2B4A0(u32* out, u32 word);
u8 fn_1_13AFBC(void* a, void** out, VecD54* vec, f32 f1, f32 f2, f32 f3,
               f32 f4, f32 f5);

void fn_1_D546C(SelfD54* self) {
    ItD54 it;
    ItD54 it2;
    u32 tmp;
    NodeD54* cur;
    u32 id;
    u32 idHi;
    u8 byte;
    void* out[2];
    VecD54 v;
    EntD54* o;
    f32 mgr50;

    if (self->b14 == 0) {
        fn_1_D78D0(self);
        self->b14 = 1;
    }
    if (self->b15 == 0) {
        void* mgr = *(void**)&lbl_1_bss_2C318;
        if (*(void**)((char*)mgr + 4) != 0) {
            fn_1_D6B20(self, *(void**)((char*)mgr + 4));
        }
        self->b15 = 1;
    }
    mgr50 = *(f32*)((char*)*(void**)&lbl_1_bss_60E68 + 0x50);
    fn_1_2D79C(&it, lbl_1_bss_967C, 0xC, 0xFF);
    it2.f0 = it.f0;
    it2.f4 = it.f4;
    it2.f8 = it.f8;
    it2.fC = it.fC;
    cur = (NodeD54*)it2.f4;
    id = it2.f8;
    idHi = id + 0x10000;
    byte = it2.fC;
    for (;;) {
        fn_1_2B4A0(&tmp, it2.f0);
        if (tmp == (u32)cur) {
            break;
        }
        o = (EntD54*)cur->val;
        if ((o->f38 & 4) != 0) {
            v.x = o->x;
            v.y = o->y;
            v.z = o->z;
            out[0] = 0;
            if (fn_1_13AFBC(self->f10, out, &v,
                            *(f32*)((char*)o->f78 + 0x5C) + mgr50,
                            o->x, o->y, o->z, o->x) != 0) {
                void* obj = *(void**)out[0];
                void* p = *(void**)((char*)obj + 0x40);
                (*(void (**)(void*, void*))(*(char**)p + 0x40))(p, o);
            }
        } else {
            f32 lim;
            switch (o->b8) {
            case 0x24: lim = *(f32*)((char*)*(void**)&lbl_1_bss_3ECE4 + 0x38); break;
            case 0x25: lim = lbl_1_rodata_156E8; break;
            case 0x26: lim = *(f32*)((char*)*(void**)&lbl_1_bss_3ECE4 + 0x94); break;
            case 0x27: lim = *(f32*)((char*)*(void**)&lbl_1_bss_3ECE4 + 0x274); break;
            case 0x28: lim = *(f32*)((char*)*(void**)&lbl_1_bss_3ECE4 + 0x184); break;
            default: lim = lbl_1_rodata_156EC; break;
            }
            if (lim < lbl_1_rodata_156F0) {
                goto advance;
            }
            lim += mgr50;
            v.x = o->x;
            v.y = o->y;
            v.z = o->z;
            out[0] = 0;
            if (fn_1_13AFBC(self->f10, out, &v, lim, o->x, o->y, o->z,
                            o->x) != 0) {
                void* obj = *(void**)out[0];
                void* p = *(void**)((char*)obj + 0x40);
                (*(void (**)(void*, void*))(*(char**)p + 0x44))(p, o);
            }
        }
    advance:
        cur = cur->next;
        for (;;) {
            fn_1_2B4A0(&tmp, it2.f0);
            if (tmp == (u32)cur) {
                break;
            }
            if (idHi == 0xFFFF) {
                break;
            }
            {
                EntD54* o2 = (EntD54*)cur->val;
                if ((id & o2->f38) != 0) {
                    break;
                }
                if (byte == o2->b8) {
                    break;
                }
            }
            cur = cur->next;
        }
    }
}

}  // extern "C"
