// REL unit .text 0x184068..0x184314 (was inside auto/tu_184068).
//
// Two functions of the same scene-object class as rel_184314.cpp (same
// Self/Vec/Obj50 layouts; names are local placeholders, offsets and call
// targets are verified from retail). fn_1_184068 matches retail byte for byte;
// fn_1_18419C is EQUIVALENT (docs/EQUIVALENT.md).
//
//   fn_1_184068: (re)binds the entry at index arg2 of the int table at +0x58.
//                Grows the count to arg2+1 when needed, then scans the
//                +0x54 entries for one whose id (+0x8, 0 means lbl_801FC674)
//                accepts arg1 through fn_8003D81C. The hit's index is stored
//                at table[arg2] and 1 is returned; otherwise the static value
//                lbl_1_data_1FFB0 is stored and 0 is returned.
//   fn_1_18419C: returns a 64-bit value (r3:r4). Starts from the +0x1C entry
//                of the +0x50 object (its +0x30/+0x34 timestamp pair), then for
//                every group of the +0x48 list takes the list entry at the
//                resolved index when fn_8005A5AC accepts it, and keeps the
//                larger 0xF8 virtual value: `if (acc < f()) acc = f();` (the
//                virtual is called twice on the update path, as retail does).
//
// Register notes:
//   - fn_1_18419C's cmp/neg sequence (subfc/subfe/subfe r24,r24/neg.) reads
//     r24 without writing it in this function. The subfe r24,r24 pair cancels,
//     so the result does not depend on r24's value.
//   - The import calls (bl 0x135cc8 in the split) are the REL's relocated
//     DOL helpers: fn_800282F4, fn_8003D81C, fn_8005A5AC.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;

// Object with a 64-bit getter in the 0xF8 vtable slot.
// The 60 leading slots are placeholders so getF8 lands at 8 + 4*60 = 0xF8.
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
    virtual void v21();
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

// Array header: count at +0x8, capacity at +0xC, element pointers at +0x10.
// The +0x58 table holds s32 indices, the others hold pointers.
struct Vec {
    u8 pad00[0x8];
    s32 count;      // 0x8
    s32 capacity;   // 0xC
    void** items;   // 0x10
};

struct Node {
    u8 pad00[0x8];
    Vec* vec;  // 0x8
};

struct Obj50 {
    u8 pad00[0x1C];
    Vec* f1C;  // 0x1C
    u8 pad20[0x10];
    u32 f30;  // 0x30 (high word of the timestamp)
    u32 f34;  // 0x34 (low word)
};

struct Self {
    u8 pad00[0x48];
    Vec* f48;    // 0x48
    u8 pad4C[0x4];
    Obj50* f50;  // 0x50
    Vec* f54;    // 0x54 (entries with id at +0x8)
    Vec* f58;    // 0x58 (int index table)
};

struct Entry {
    u8 pad00[0x8];
    u32 id;  // 0x8
};

extern "C" {
void fn_800282F4(Vec* v, s32 n, s32 elemSize);
s32 fn_8003D81C(u32 id, s32 arg);
u8 fn_8005A5AC(void* obj, u32 id);
extern u32 lbl_801FC674;
extern u32 lbl_80242298;
extern s32 lbl_1_data_1FFB0;

s32 fn_1_184068(Self* self, s32 arg1, s32 arg2) {
    Vec* table = self->f58;
    if (arg2 >= table->count && arg2 + 1 >= 0) {
        s32 n = arg2 + 1;
        if (n <= table->capacity) {
            table->count = n;
        } else {
            fn_800282F4(table, n, 4);
        }
    }
    for (s32 i = 0; i < self->f54->count; i++) {
        Entry* e = (Entry*)self->f54->items[i];
        u32 id = e->id;
        if (id == 0) {
            id = lbl_801FC674;
        }
        if (fn_8003D81C(id, arg1) == 0) {
            table = self->f58;
            if (table->count != 0 && arg2 >= 0 && arg2 < table->count) {
                ((s32*)table->items)[arg2] = i;
            }
            return 1;
        }
    }
    table = self->f58;
    if (table->count != 0 && arg2 >= 0 && arg2 < table->count) {
        ((s32*)table->items)[arg2] = lbl_1_data_1FFB0;
    }
    return 0;
}

u64 fn_1_18419C(Self* self, s32 arg1) {
    u64 acc = 0;
    Vec* table = self->f58;
    s32 key;
    if (arg1 >= table->count) {
        key = arg1;
    } else {
        key = (s32)table->items[arg1];
    }

    if (self->f50 != 0) {
        Vec* objs = self->f50->f1C;
        Obj50* o = 0;
        if (key < objs->count) {
            o = (Obj50*)objs->items[key];
        }
        u32 hi;
        u32 lo;
        if (o != 0) {
            hi = o->f30;
            lo = o->f34;
        } else {
            hi = 0;
            lo = 0;
        }
        acc = ((u64)hi << 32) | lo;
    }

    for (s32 i = 0; i < self->f48->count; i++) {
        Node* n = (Node*)self->f48->items[i];
        Vec* v = n->vec;
        VObj* e;
        if (key >= v->count) {
            e = 0;
        } else {
            e = (VObj*)v->items[key];
        }
        if (e != 0 && fn_8005A5AC(e, lbl_80242298) != 0) {
        } else {
            e = 0;
        }
        if (e != 0) {
            if (acc < e->getF8()) {
                acc = e->getF8();
            }
        }
    }
    return acc;
}
}
