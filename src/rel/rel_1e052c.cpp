// REL unit .text 0x1E052C..0x1E08D0: per-frame curve update and a cached
// pair accessor.
// fn_1_1E052C(self, arg1): when self+0x2C is set, evaluates the curve
// fn_1_1E1A90 at lbl_1_rodata_17338 * (float)arg1->stamp (vtable +0x5C),
// stores the dirty flag at +0x34 (result != old +0x20) and the result at
// +0x20. While dirty, it writes +0x20 into the three destination blocks
// selected by the +0x30 mask bits (offsets from lbl_8023955C/58/60 -> +8)
// for every entry of the list at +0x24, then clears +0x34. It then pushes
// lbl_1_bss_551A4 onto arg1+0x34's vector (growing with fn_800282F4),
// notifies fn_800F7BCC, calls fn_801362B8(arg1, self), invokes the vector
// tail's +0x1C callback with its last item and arg1+0x34+0x30, pops the
// vector and notifies again.
// fn_1_1E081C(self) returns the cached pair at +0x28/+0x2C, filling it
// from +0x10/+0x14 or the lbl_80233CF8 stamp when the +0xF0 list is empty.
// Type and member names are local placeholders.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef unsigned long long u64;
typedef signed long long s64;
typedef float f32;

struct Pair {
    u32 a;
    u32 b;
};

struct List {
    u8 pad00[8];
    s32 count;        // +0x08
    u8 pad0C[4];
    void** items;     // +0x10
};

struct Self {
    u8 pad00[0x20];
    f32 field20;      // +0x20
    List* list24;     // +0x24
    u8 pad28[4];
    void* field2C;    // +0x2C
    u32 field30;      // +0x30
    u8 byte34;        // +0x34
};

struct StampVt {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual u64 slot5C();  // +0x5C
};

struct OffHolder {
    u8 pad00[8];
    s32 off8;         // +0x08
};

struct HolderTable {
    u8 pad00[0x10];
    void** items;     // +0x10
};

struct Vec {
    u8 pad00[8];
    s32 count;        // +0x08
    s32 cap;          // +0x0C
    void** items;     // +0x10
    u8 pad14[8];
    u32 (*cb1C)(void* a, void* b);  // +0x1C
};

struct Holder {
    u8 pad00[0x10];
    HolderTable* table10;  // +0x10
    u8 pad14[0x30 - 0x14];
    void* field30;    // +0x30
    u8 pad34[0x44 - 0x34];
    s32* array44;     // +0x44
};

struct Arg1 : StampVt {
    u8 pad04[0x30];
    Holder* holder34;  // +0x34
};

typedef StampVt StampObj;

struct Global551A4 {
    u8 pad00[8];
    s16 f8;           // +0x08
    s16 fA;           // +0x0A
};

struct Self81C {
    u8 pad00[0x10];
    u32 field10;      // +0x10
    u32 field14;      // +0x14
    u8 byte18;        // +0x18
    u8 pad19[0x28 - 0x19];
    u32 field28;      // +0x28
    u32 field2C;      // +0x2C
    u8 byte30;        // +0x30
    u8 pad31[0xF0 - 0x31];
    List* listF0;     // +0xF0 (count at +8, 8-byte entries at +0x10)
};

extern "C" {
f32 __cvt_sll_flt(s64 v);
f32 fn_1_1E1A90(void* curve, f32 t);
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_800F7BCC(void* holder, void* vec, s32 idx);
void fn_801362B8(void* a, void* b);
extern Global551A4* lbl_1_bss_551A4;
extern StampObj* lbl_80233CF8;
extern OffHolder* lbl_80239558;
extern OffHolder* lbl_8023955C;
extern OffHolder* lbl_80239560;
extern f32 lbl_1_rodata_17338;
}

extern "C" void fn_1_1E052C(Self* self, Arg1* arg1) {
    if (self->field2C != 0) {
        u64 stamp = arg1->slot5C();
        f32 t = lbl_1_rodata_17338 * __cvt_sll_flt((s64)stamp);
        f32 res = fn_1_1E1A90(self->field2C, t);
        self->byte34 = (u8)(res != self->field20);
        self->field20 = res;
    }
    if (self->byte34 != 0) {
        int n = self->list24->count;
        for (int i = 0; i < n; i++) {
            void* entry = self->list24->items[i];
            if (self->field30 & 0xE) {
                char* dst = (char*)entry + lbl_8023955C->off8;
                if (self->field30 & 2)
                    *(f32*)dst = self->field20;
                if (self->field30 & 4)
                    *(f32*)(dst + 4) = self->field20;
                if (self->field30 & 8)
                    *(f32*)(dst + 8) = self->field20;
            }
            if (self->field30 & 0x71) {
                char* dst = (char*)entry + lbl_80239558->off8;
                if (self->field30 & 0x10)
                    *(f32*)dst = self->field20;
                if (self->field30 & 0x20)
                    *(f32*)(dst + 4) = self->field20;
                if (self->field30 & 0x40)
                    *(f32*)(dst + 8) = self->field20;
                if (self->field30 & 1)
                    *(f32*)(dst + 0xC) = self->field20;
            }
            if (self->field30 & 0x380) {
                char* dst = (char*)entry + lbl_80239560->off8;
                if (self->field30 & 0x80)
                    *(f32*)dst = self->field20;
                if (self->field30 & 0x100)
                    *(f32*)(dst + 4) = self->field20;
                if (self->field30 & 0x200)
                    *(f32*)(dst + 8) = self->field20;
            }
        }
        self->byte34 = 0;
    }

    Holder* holder = arg1->holder34;
    s32 idx = lbl_1_bss_551A4->fA + holder->array44[lbl_1_bss_551A4->f8];
    Global551A4* g = lbl_1_bss_551A4;
    Vec* vec = (Vec*)holder->table10->items[idx];
    s32 count = vec->count;
    if (count < vec->cap) {
        vec->count = count + 1;
    } else {
        fn_800282F4(vec, count + 1, 4);
    }
    vec->items[count] = g;
    fn_800F7BCC(holder, vec, idx);
    fn_801362B8(arg1, self);

    s32 idx2 = lbl_1_bss_551A4->fA + holder->array44[lbl_1_bss_551A4->f8];
    Vec* vec2 = (Vec*)holder->table10->items[idx2];
    if (vec2->cb1C != 0)
        vec2->cb1C(vec2->items[vec2->count - 1], holder->field30);
    vec2->count = vec2->count - 1;
    fn_800F7BCC(holder, vec2, idx2);
}

extern "C" u64 fn_1_1E081C(Self81C* self) {
    List* list = self->listF0;
    s32 count = list->count;
    u64 result;
    if (count == 0) {
        if (self->byte30 == 0) {
            if (self->byte18 != 0) {
                self->field2C = self->field14;
                self->field28 = self->field10;
            } else {
                u64 v = lbl_80233CF8->slot5C();
                self->field28 = (u32)(v >> 32);
                self->field2C = (u32)v;
            }
            self->byte30 = 1;
        }
        result = ((u64)self->field28 << 32) | self->field2C;
        return result;
    }
    u8* entry = (u8*)list->items + (count - 1) * 8;
    result = ((u64)*(u32*)entry << 32) | *(u32*)(entry + 4);
    return result;
}

