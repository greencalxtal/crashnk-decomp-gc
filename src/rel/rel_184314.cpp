// REL unit .text 0x184314..0x184708.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// 64-bit accumulator update for one entry of a list. The entry (arg2) keeps a
// 64-bit timestamp pair at +0x28/+0x30 and a cached delta at +0x38: when the
// low bit of +0x24 is clear, the delta between a fresh virtual call (slot
// 0x5C, 64-bit) and the stored timestamp is scaled by +0x50 (percent, or left
// raw at 100) through the MSL 64-bit divide, optionally replaced by the
// negated 64-bit field at +0x40 of the object found through the +0x50 owner's
// lists, and added to the accumulator. Then, when the +0x5C factor is zero,
// the last virtual-call value (slot 0xF8) of the +0x48 list entries matching
// the +0x20 index is converted to float, scaled by the factor, converted back
// and added, and the factor is reset to -1.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef signed long long s64;
typedef float f32;

// Object whose vtable has a 64-bit getter at +0x5C and another at +0xF8.
// The leading slots are placeholders so the two land at those offsets.
struct VObj {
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
    virtual u64 get5C();  // +0x5C
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual u64 getF8();  // +0xF8
};

struct Vec {
    u8 pad00[0x8];
    s32 count;   // 0x8
    u8 pad0C[0x4];
    void** items;  // 0x10
};

struct Node {
    u8 pad00[0x8];
    Vec* vec;  // 0x8
};

struct Obj50 {
    u8 pad00[0x18];
    void* f18;  // 0x18
    Vec* f1C;   // 0x1C
    void* f20;  // 0x20
    u8 pad24[0xC];
    u32 f30;  // 0x30
    u32 f34;  // 0x34
};

struct ObjA {
    u8 pad00[0x20];
    void* f20;  // 0x20
};

struct ObjB {
    u8 pad00[0x10];
    void** f10;  // 0x10
};

struct ObjC {
    u8 pad00[0x20];
    void* f20;  // 0x20
};

struct ObjD {
    u8 pad00[0x18];
    Vec* f18;  // 0x18
};

struct Self {
    u8 pad00[0x48];
    Vec* f48;    // 0x48
    u8 pad4C[0x4];
    Obj50* f50;  // 0x50
    u8 pad54[0x4];
    Vec* f58;    // 0x58
};

struct Entry {
    u8 pad00[0x8];
    u32 id;  // 0x8
    u8 pad0C[0x34];
    u32 f40;  // 0x40
    u32 f44;  // 0x44
};

struct Arg2 {
    u8 pad00[0x20];
    s32 f20;  // 0x20
    u32 f24;  // 0x24
    u64 f28;  // 0x28
    u64 f30;  // 0x30
    u64 f38;  // 0x38
    u8 pad40[0x10];
    s32 f50;  // 0x50
    s32 f54;  // 0x54
    u8 pad58[0x4];
    f32 f5C;  // 0x5C
    u8 pad60[0x100];
    s32 f160;  // 0x160
    u8 pad164[0x14];
    s32 f178;  // 0x178
};

extern "C" {
u8 fn_8005A5AC(void* obj, u32 id);
f32 __cvt_sll_flt(s64 v);
u64 __cvt_dbl_usll(f32 v);
s64 __div2i(s64 a, s64 b);
extern u32 lbl_80242298;

void fn_1_184314(Self* self, VObj* arg1, Arg2* arg2) {
    if (arg2->f30 == 0) {
        arg2->f30 = arg1->get5C();
        arg2->f28 = arg1->get5C();
    }
    if (!(arg2->f24 & 1)) {
        s64 diff;
        if (arg2->f50 != 100) {
            u64 now = arg1->get5C();
            diff = (s64)(now - arg2->f30) * (s64)arg2->f50 / 100;
        } else {
            u64 now = arg1->get5C();
            diff = (s64)(now - arg2->f30);
        }
        if (self->f50 != 0 && arg2->f160 == 1) {
            s32 key = arg2->f178;
            if (key < self->f58->count) {
                key = (s32)self->f58->items[key];
            }
            u64 neg = 0;
            Vec* objs = self->f50->f1C;
            if (key < objs->count) {
                void* o = objs->items[key];
                if (o != 0) {
                    Vec* list = ((ObjD*)((ObjC*)((ObjB*)((ObjA*)self->f50->f18)
                                                     ->f20)
                                             ->f10[arg2->f54])
                                     ->f20)
                                    ->f18;
                    void* found = 0;
                    for (s32 i = 0; i < list->count; i++) {
                        Entry* e = (Entry*)list->items[i];
                        if (e->id == (u32)o) {
                            found = e;
                            break;
                        }
                    }
                    if (found != 0) {
                        neg = 0 - *(u64*)((u8*)found + 0x40);
                    }
                }
            }
            if (neg != 0) {
                arg2->f38 = neg;
            }
        }
        arg2->f28 += (u64)diff;
    }
    arg2->f30 = arg1->get5C();
    f32 f = arg2->f5C;
    if (f == 0.0f) {
        u64 acc = 0;
        s32 key = arg2->f20;
        u64 base = arg2->f38;
        if (key < self->f58->count) {
            key = (s32)self->f58->items[key];
        }
        if (self->f50 != 0) {
            Vec* objs = self->f50->f1C;
            if (key < objs->count) {
                Obj50* o = (Obj50*)objs->items[key];
                if (o != 0) {
                    acc = ((u64)o->f30 << 32) | o->f34;
                }
            }
        }
        for (s32 i = 0; i < self->f48->count; i++) {
            Node* n = (Node*)self->f48->items[i];
            Vec* v = n->vec;
            void* e = 0;
            if (key < v->count) {
                e = v->items[key];
            }
            if (e != 0 && fn_8005A5AC(e, lbl_80242298) != 0) {
                u64 t = ((VObj*)e)->getF8();
                if (t != acc) {
                    acc = t;
                }
            }
        }
        u64 scaled = __cvt_dbl_usll(__cvt_sll_flt((s64)acc) * f);
        arg2->f28 = base + scaled;
        arg2->f5C = -1.0f;
    }
}
}
