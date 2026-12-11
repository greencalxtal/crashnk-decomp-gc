// REL unit .text 0xD7E7C..0xD8150 (weapons: item proximity/aim refresh and
// flag clear, whole auto unit tu_0d7e7c).
//
// Both functions walk the lbl_1_bss_967C list with the fn_1_2D79C iterator
// and skip entries whose id+0x10000 is 0xFFFF, whose +0x38 mask hits the id,
// or whose +0x8 byte equals the iterator byte (the same filter as
// rel_cb200.cpp).
// fn_1_D7E7C: lazily marks +0x14 and calls fn_1_DB288(self,
// manager+4) once; for every entry it hands the item position vector
// (+0x10..+0x18), the item's +0x78->+0x5C float and the vector again to
// fn_1_13AFBC(self+0x10, &out, &vec, ...), and on a hit dispatches
// out->+0x40 through vtable slot 0x28 with the item.
// fn_1_D8034: sets +0x60 on every entry, then clears +0x14/+0x18/+0x1C/+0x20.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0d7e7c.s. Every call's arguments were
// traced in the asm (fn_1_13AFBC reads r3/r4/r5 and f1 only; retail also
// passes the item vector in f2..f5).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;

struct NodeD7 {
    NodeD7* next;  // 0x00
    u32 pad4;
    void* val;  // 0x08
};

struct ItD7 {
    u32 f0;  // 0x00
    u32 f4;  // 0x04
    u32 f8;  // 0x08
    u8 fC;   // 0x0C
    u8 padD[3];
};

struct ItemD7 {
    u8 pad0[8];
    u8 b8;  // 0x08
    u8 pad9[0x10 - 9];
    f32 x, y, z;  // 0x10
    u8 pad1C[0x38 - 0x1C];
    u32 f38;  // 0x38
    u8 pad3C[0x60 - 0x3C];
    u8 b60;  // 0x60
    u8 pad61[0x78 - 0x61];
    void* f78;  // 0x78
};

struct SelfD7 {
    u8 pad0[0x10];
    void* f10;  // 0x10
    u8 b14;     // 0x14
    u8 pad15[3];
    u32 f18;  // 0x18
    u32 f1C;  // 0x1C
    u32 f20;  // 0x20
};

struct VecD7 {
    f32 x, y, z;
};

extern "C" {

extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_2C318;

void fn_1_2D79C(void* out, void* src, u32 a, u32 b);
void fn_1_2B4A0(u32* out, u32 word);
void fn_1_DB288(void* self, void* arg);
u8 fn_1_13AFBC(void* a, void** out, VecD7* vec, f32 f1, f32 f2, f32 f3,
               f32 f4, f32 f5);

void fn_1_D7E7C(SelfD7* self) {
    ItD7 it;
    ItD7 it2;
    u32 tmp;
    NodeD7* cur;
    u32 id;
    u32 idHi;
    u8 byte;
    void* out[2];
    NodeD7* hit;

    if (self->b14 == 0) {
        void* mgr = *(void**)&lbl_1_bss_2C318;
        void* curItem = *(void**)((u8*)mgr + 4);
        if (curItem != 0) {
            fn_1_DB288(self, curItem);
        }
        self->b14 = 1;
    }
    fn_1_2D79C(&it, lbl_1_bss_967C, 4, 0xFF);
    it2.f0 = it.f0;
    it2.f4 = it.f4;
    it2.f8 = it.f8;
    it2.fC = it.fC;
    cur = (NodeD7*)it2.f4;
    id = it2.f8;
    idHi = id + 0x10000;
    byte = it2.fC;
    for (;;) {
        fn_1_2B4A0(&tmp, it2.f0);
        if (tmp == (u32)cur) {
            break;
        }
        {
            ItemD7* o = (ItemD7*)cur->val;
            VecD7 v;
            v.x = o->x;
            v.y = o->y;
            v.z = o->z;
            out[0] = 0;
            if (fn_1_13AFBC(self->f10, out, &v, *(f32*)((u8*)o->f78 + 0x5C),
                            o->x, o->y, o->z, o->x) != 0) {
                hit = (NodeD7*)out[0];
                void* obj = *(void**)hit;
                void* p = *(void**)((u8*)obj + 0x40);
                (*(void (**)(void*, void*))(*(char**)p + 0x28))(p, o);
            }
        }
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
                ItemD7* o2 = (ItemD7*)cur->val;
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

void fn_1_D8034(SelfD7* self) {
    ItD7 it;
    ItD7 it2;
    u32 tmp;
    NodeD7* cur;
    u32 id;
    u32 idHi;
    u8 byte;

    fn_1_2D79C(&it, lbl_1_bss_967C, 0x20, 0xFF);
    it2.f0 = it.f0;
    it2.f4 = it.f4;
    it2.f8 = it.f8;
    it2.fC = it.fC;
    cur = (NodeD7*)it2.f4;
    id = it2.f8;
    idHi = id + 0x10000;
    byte = it2.fC;
    for (;;) {
        fn_1_2B4A0(&tmp, it2.f0);
        if (tmp == (u32)cur) {
            break;
        }
        ((ItemD7*)cur->val)->b60 = 1;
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
                ItemD7* o2 = (ItemD7*)cur->val;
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
    self->b14 = 0;
    self->f18 = 0;
    self->f1C = 0;
    self->f20 = 0;
}

}  // extern "C"
