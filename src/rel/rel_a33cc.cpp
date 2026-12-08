// REL unit .text 0xA33CC..0xA3E2C (20 functions + the TU's static
// initializer __sinit_rel_a33cc_cpp at 0xA3DFC, from rel/float_statics.h),
// .ctors 0x274..0x278, .bss 0x23F48..0x23F54.
//
// A container owning two arrays of polymorphic objects, both filled from a
// parsed text source through name -> factory tables. All type, member and
// virtual names are local placeholders: only offsets and vtable slots are
// verified from the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// Definition order matters: fn_1_A38D0 is auto-inlined into fn_1_A39D8 but
// called (not inlined) by fn_1_A38A4, which precedes it.

#include "rel/float_statics.h"

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);   // vtable +0x1C
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void free(void* ptr);    // vtable +0x2C
};

struct Source;   // parsed text object, opaque here
struct Group;

// elements of the first array: vtable pointer at +0
struct ItemA {
    virtual void v0();               // +0x08
    virtual void v1();               // +0x0C
    virtual void v2();               // +0x10
    virtual u8 v3(void* arg);        // +0x14
    virtual void v4();               // +0x18
    virtual void v5(void* arg);      // +0x1C
};

// elements of the second array: one word of data, vtable pointer at +4
struct ItemB {
    s32 unk0;
    virtual void v0();               // +0x08
    virtual void v1();               // +0x0C
    virtual void v2();               // +0x10
    virtual void v3(u8 flag);        // +0x14
    virtual void v4();               // +0x18
    virtual void v5(void* arg);      // +0x1C
};

struct Group {
    Allocator* allocator;   // 0x00
    s32 countA;             // 0x04
    ItemA** itemsA;         // 0x08
    s32 countB;             // 0x0C
    ItemB** itemsB;         // 0x10
    char name[64];          // 0x14
    u8 unk54;               // 0x54
    u8 unk55;               // 0x55
    u8 unk56;               // 0x56
    u8 unk57;               // 0x57
};

struct ArgSub {
    u8 pad0[0x38];
    void* unk38;
};

struct Arg {
    u8 unk0;
    ArgSub* unk4;
};

struct Global27C0 {
    u8 pad0[0x54];
    s32 unk54;
};

typedef ItemA* (*FactoryA)(Allocator*, Group*, Source*, u32, s32);
typedef ItemB* (*FactoryB)(Allocator*, Group*, Source*, u32);

struct EntryA {
    const char* name;
    FactoryA create;
};

struct EntryB {
    const char* name;
    FactoryB create;
};

struct NameValue { const char* name; int value; };

extern "C" int strcmp(const char*, const char*);
extern "C" u32 fn_1_1796E8(Source* src);
extern "C" u8 fn_1_179E94(Source* src, u32 index, s32 arg);
extern "C" void fn_1_179B38(Source* src, u32 index, s32 field, char* out, s32 size);
extern "C" u8 fn_1_A4794(ItemB* item, void* arg);

// .data tables of {name, handler}: per their retail relocations, 102EC holds
// evt_spinout..evt_sound and 103E4 holds evt_static/evt_animated/evt_sfx
// (evt_handlers_a.cpp). Not defined here.
extern "C" NameValue lbl_1_data_102EC[28];
extern "C" EntryB lbl_1_data_103E4[3];
extern "C" Global27C0* lbl_1_bss_27C0;

extern "C" u32 fn_1_A3B18(Group* self, Allocator* allocator, Source* src, u32 start,
                          EntryB* table, s32 tableCount, s32* count, ItemB*** items);
extern "C" u32 fn_1_A3C88(Group* self, Allocator* allocator, Source* src, u32 start,
                          EntryA* table, s32 tableCount, s32* count, ItemA*** items);
extern "C" void fn_1_A38D0(Group* self, u8 flag);

extern "C" int fn_1_A33CC(const char* name) {
    for (unsigned int i = 0; i < 28; i++) {
        if (strcmp(name, lbl_1_data_102EC[i].name) == 0)
            return lbl_1_data_102EC[i].value;
    }
    return 0;
}

extern "C" void fn_1_A3448(Group* self, Source* src, u32 index) {
    self->allocator = 0;
    self->countA = 0;
    self->itemsA = 0;
    self->countB = 0;
    self->itemsB = 0;
    if (src != 0) {
        fn_1_179B38(src, index, 0, self->name, 64);
    } else {
        self->name[0] = 0;
    }
    self->unk54 = 1;
    self->unk55 = 1;
    self->unk56 = 1;
    self->unk57 = 1;
}

extern "C" void fn_1_A34C4(Group* self) {
    if (self->itemsA != 0) {
        for (s32 i = 0; i < self->countA; i++) {
            if (self->itemsA[i] != 0) {
                self->itemsA[i]->v0();
            }
        }
        self->allocator->free(self->itemsA);
    }
    if (self->itemsB != 0) {
        for (s32 i = 0; i < self->countB; i++) {
            if (self->itemsB[i] != 0) {
                self->itemsB[i]->v0();
            }
        }
        self->allocator->free(self->itemsB);
    }
}

extern "C" u32 fn_1_A35BC(Group* self, Source* src, u32 start) {
    return fn_1_A3C88(self, self->allocator, src, start, (EntryA*)lbl_1_data_102EC, 28,
                      &self->countA, &self->itemsA);
}

extern "C" u32 fn_1_A3600(Group* self, Source* src, u32 start) {
    return fn_1_A3B18(self, self->allocator, src, start, lbl_1_data_103E4, 3,
                      &self->countB, &self->itemsB);
}

extern "C" void fn_1_A3644(Group* self) {
    for (s32 i = 0; i < self->countA; i++) {
        if (self->itemsA[i] != 0) {
            self->itemsA[i]->v4();
        }
    }
    for (s32 i = 0; i < self->countB; i++) {
        if (self->itemsB[i] != 0) {
            self->itemsB[i]->v4();
        }
    }
}

extern "C" void fn_1_A36F4() {}

extern "C" void fn_1_A36F8() {}

extern "C" void fn_1_A36FC(Group* self, void* arg) {
    for (s32 i = 0; i < self->countA; i++) {
        if (self->itemsA[i] != 0) {
            self->itemsA[i]->v5(arg);
        }
    }
}

extern "C" void fn_1_A3774() {}

extern "C" void fn_1_A3778(Group* self, Arg* arg, u8 force) {
    if (self->countB > 1) {
        ArgSub* sub = arg->unk4;
        s32 hits = 0;
        for (s32 i = 0; i < self->countB; i++) {
            if (self->itemsB[i] != 0 && fn_1_A4794(self->itemsB[i], sub->unk38)) {
                hits++;
            }
        }
        if (arg->unk0 && hits >= 1) {
            return;
        }
        if (!arg->unk0 && hits >= 2) {
            return;
        }
    }
    if (self->unk54) {
        if (lbl_1_bss_27C0->unk54 != 6 || force) {
            for (s32 i = 0; i < self->countA; i++) {
                if (self->itemsA[i] != 0 && !self->itemsA[i]->v3(arg)) {
                    break;
                }
            }
        }
    }
}

extern "C" void fn_1_A38A4(Group* self, u8 flag) {
    if (self->unk56) {
        fn_1_A38D0(self, flag);
    }
}

extern "C" void fn_1_A38D0(Group* self, u8 flag) {
    if (self->unk54 != flag) {
        self->unk54 = flag;
        self->unk55 = self->unk54;
        for (s32 i = 0; i < self->countB; i++) {
            if (self->itemsB[i] != 0) {
                self->itemsB[i]->v3(self->unk54);
            }
        }
    }
}

extern "C" void fn_1_A3960(Group* self, u8 flag) {
    self->unk55 = flag;
}

extern "C" void fn_1_A3968(Group* self, void* arg) {
    for (s32 i = 0; i < self->countB; i++) {
        self->itemsB[i]->v5(arg);
    }
}

extern "C" void fn_1_A39D8(Group* self) {
    u8 first = self->unk57;
    self->unk57 = 0;
    s32 i;   // one variable for both loops: required for allocation
    for (i = 0; i < self->countA; i++) {
        if (self->itemsA[i] != 0) {
            if (first) {
                self->itemsA[i]->v1();
            }
            self->itemsA[i]->v2();
        }
    }
    for (i = 0; i < self->countB; i++) {
        self->itemsB[i]->v2();
    }
    if (self->unk55 != self->unk54) {
        fn_1_A38D0(self, self->unk55);
    }
}

extern "C" void fn_1_A3B10() {}

extern "C" void fn_1_A3B14() {}

extern "C" u32 fn_1_A3B18(Group* self, Allocator* allocator, Source* src, u32 start,
                          EntryB* table, s32 tableCount, s32* count, ItemB*** items) {
    // declaration order (line, index, end, i, j) drives register allocation
    u32 line;
    u32 index;
    u32 end;
    s32 i;
    s32 j;
    end = fn_1_1796E8(src);
    *count = 1;
    for (line = start + 1; line < fn_1_1796E8(src); line++) {
        if (fn_1_179E94(src, line, 0)) {
            (*count)++;
        } else {
            end = line;
            break;
        }
    }
    *items = (ItemB**)allocator->alloc(*count * sizeof(ItemB*));
    for (i = 0; i < *count; i++) {
        char buf[256];
        index = start + i;
        fn_1_179B38(src, index, 1, buf, 256);
        (*items)[i] = 0;
        for (j = 0; j < tableCount; j++) {
            if (strcmp(buf, table[j].name) == 0) {
                (*items)[i] = table[j].create(allocator, self, src, index);
                break;
            }
        }
    }
    return end;
}

extern "C" u32 fn_1_A3C88(Group* self, Allocator* allocator, Source* src, u32 start,
                          EntryA* table, s32 tableCount, s32* count, ItemA*** items) {
    // declaration order (line, index, end, i, j) drives register allocation
    u32 line;
    u32 index;
    u32 end;
    s32 i;
    s32 j;
    end = fn_1_1796E8(src);
    *count = 1;
    for (line = start + 1; line < fn_1_1796E8(src); line++) {
        if (fn_1_179E94(src, line, 0)) {
            (*count)++;
        } else {
            end = line;
            break;
        }
    }
    *items = (ItemA**)allocator->alloc(*count * sizeof(ItemA*));
    for (i = 0; i < *count; i++) {
        char buf[256];
        index = start + i;
        fn_1_179B38(src, index, 1, buf, 256);
        (*items)[i] = 0;
        for (j = 0; j < tableCount; j++) {
            if (strcmp(buf, table[j].name) == 0) {
                (*items)[i] = table[j].create(allocator, self, src, index, 2);
                break;
            }
        }
    }
    return end;
}
