// REL unit .text 0xA451C..0xA48A0 (9 functions + the TU's static
// initializer __sinit_rel_a451c_cpp at 0xA4870, from rel/float_statics.h),
// .ctors 0x27C..0x280, .bss 0x24338..0x24344.
//
// Base class of an element of the second array of rel_a33cc.cpp's Group (one
// word of data, vtable pointer at +4). It keeps a bit per object index and
// notifies its group when a bit changes. Type, member and helper names are
// local placeholders: only offsets and vtable slots are verified from the
// retail code.
//
// vtable lbl_1_data_10400 (0x28 bytes of retail .data, not defined here):
//     +08 fn_1_A451C  +0C fn_1_A45C0  +10 fn_1_A45E8  +14 fn_1_A45EC
//     +18 fn_1_A36F4  +1C fn_1_A4724  +20 0           +24 fn_1_A4578
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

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

struct Group;

struct Object {
    u8 pad0[8];
    u8 type;                // 0x08
    u8 pad9[0x2F];
    u32 flags;              // 0x38
    u8 pad3C[0x3C];
    void* unk78;            // 0x78
    u8 pad7C[0x58];
    s32 index;              // 0xD4
};

struct Item {
    Allocator* allocator;   // 0x00
    void* vtable;           // 0x04
    Group* group;           // 0x08
    u8 unkC;                // 0x0C
    u32 mask;               // 0x10
};

// argument block of fn_1_A3778
struct Arg {
    u8 unk0;
    void* unk4;
    s32 unk8;
    Arg(u8 a, void* b, s32 c) : unk0(a), unk4(b), unk8(c) {}
};

struct Node {
    Node* next;             // 0x00
    s32 unk4;
    Object* object;         // 0x08
};

struct List;

struct NodeRef {
    Node* node;
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_2B4A0(List* list);   // end of list

// the extra u8 layer around the comparisons is required: it is what makes
// mwcc materialise the boolean (subf/addic/subfe, cntlzw) before branching
static inline u8 Test(u8 value) { return value; }

// list and cur live in a base class, and the copy assignment is explicit: an
// implicit one makes mwcc defer fn_1_A45EC to the end of .text
struct ListIt {
    List* list;
    NodeRef cur;
    ListIt() : list(0), cur(0) {}
};

struct Iterator : ListIt {
    u32 mask;               // 0x08
    u8 type;                // 0x0C

    Iterator() : mask(0xFFFFFFFF), type(0xFF) {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    // filter values are parameters: retail keeps them in registers
    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_2B4A0(list))) {
            Object* object = cur.node->object;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->flags) ||
                filterType == object->type) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

extern "C" void* lbl_1_data_10400[10];
extern "C" void* lbl_1_bss_967C;

extern "C" void fn_80006E00(void* ptr);
extern "C" void fn_1_A3778(Group* self, Arg* arg, u8 force);
extern "C" Iterator fn_1_2D79C(void* manager, s32 a, s32 b);
extern "C" void fn_1_A47C8(Item* self, Object* object, u8 flag);

extern "C" void fn_1_A451C(Item* self) {
    self->allocator->free(self);
}

extern "C" void fn_1_A4550(Item* self, Allocator* allocator, Group* group) {
    // two aliases of self are required: retail puts the vtable address in r6
    Item* item;
    Item* base;
    item = (base = self);
    base->allocator = allocator;
    base->vtable = lbl_1_data_10400;
    base->group = group;
    base->unkC = 1;
    item->mask = 0;
}

extern "C" Item* fn_1_A4578(Item* self, short flags) {
    if (self != 0) {
        self->vtable = lbl_1_data_10400;
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_A45C0(Item* self, Arg* arg) {
    fn_1_A3778(self->group, arg, 0);
}

extern "C" void fn_1_A45E8() {}

extern "C" void fn_1_A45EC(Item* self, u8 flag) {
    u8 type;
    u32 mask;
    if (!flag) {
        Iterator it;
        it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
        type = it.type;
        mask = it.mask;
        while (!Test(it.cur == fn_1_2B4A0(it.list))) {
            fn_1_A47C8(self, it.cur.node->object, 0);
            it.next(mask, type);
        }
    }
    self->unkC = flag;
}

extern "C" void fn_1_A4724(Item* self, Object* object) {
    if (self->unkC && (self->mask & (1 << object->index))) {
        fn_1_A47C8(self, object, 0);
        fn_1_A47C8(self, object, 1);
    }
}

extern "C" u8 fn_1_A4794(Item* self, Object* object) {
    if (object != 0) {
        return (self->mask & (1 << object->index)) != 0;
    }
    return 0;
}

extern "C" void fn_1_A47C8(Item* self, Object* object, u8 flag) {
    // the shift is written twice on purpose (register allocation)
    u8 inside = (self->mask & (1 << object->index)) != 0;
    if (flag != inside) {
        u32 bit = 1 << object->index;
        Arg arg(flag, object->unk78, 0);
        fn_1_A3778(self->group, &arg, 0);
        if (flag) {
            self->mask |= bit;
        } else {
            self->mask &= ~bit;
        }
    }
}
