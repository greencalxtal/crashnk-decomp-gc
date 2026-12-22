// REL unit .text 0xC9AD0..0xC9D6C (weapons: item list rescan).
//
// fn_1_C9AD0 reacts to a change of the target id at +0xDC: it walks the
// lbl_1_bss_967C iterator twice. The first pass counts the 0x2C-kind entries
// and how many carry the new id; the second pass (only when the +0x10 flag of
// the lbl_1_bss_1ED2C sub-object is set) clears the id and sets the +0xC
// changed flag on every other 0x2C entry. When the two counts differ,
// fn_1_57228 is told the id is invalid (1), otherwise it gets the +0xC field
// of the sub-object. +0xC of the item is set in every case.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c9ad0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Obj {
    u8 pad0[0xC];
    u8 unkC;       // 0x0C
    u8 padD[0x70 - 0xD];
    s32 unk70;     // 0x70
};

struct Entry {
    u8 pad0[8];
    u8 kind;       // 0x08
    u8 pad9[3];
    u8 unkC;       // 0x0C
    u8 padD[0x38 - 0xD];
    u32 mask38;    // 0x38
    u8 pad3C[0x70 - 0x3C];
    s32 unk70;     // 0x70
};

struct Node {
    Node* next;    // 0x00
    u8 pad4[4];
    Entry* e8;     // 0x08
};

struct List;

struct NodeRef {
    Node* node;
    NodeRef() {}
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_2B4A0(List* list);   // end of list

// Same iterator source as the matched fn_1_57228 (rel_564b4.cpp): the u8 layer
// around the comparisons and the base class are what mwcc needs.
static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* volatile list;
    NodeRef cur;
    ListIt() {}
};

struct Iterator : ListIt {
    u32 mask;      // 0x08
    u8 type;       // 0x0C

    Iterator() {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_2B4A0(list))) {
            Entry* object = (Entry*)cur.node->e8;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->mask38) ||
                filterType == object->kind) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

struct Sub2C;

struct Sub1ED2C {
    u8 pad0[0x2C];
    Sub2C* p2C;    // 0x2C
};

struct Sub2C {
    u8 pad0[0xC];
    s32 unkC;      // 0x0C
    u8 b10;        // 0x10
};

struct Arg1 {
    u8 pad0[0xDC];
    s32 unkDC;     // 0xDC
};

extern "C" {
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_967C;

Iterator fn_1_2D79C(void* list, s32 mask, s32 id);
void fn_1_57228(void* self, s32 v);

void fn_1_C9AD0(Obj* self, Arg1* arg1, void* unused) {
    s32 v = arg1->unkDC;
    if (self->unk70 != v) {
        self->unk70 = v;
        s32 same = 0;
        s32 total = 0;
        {
            Iterator it;
            it = fn_1_2D79C(lbl_1_bss_967C, 0x20, 0xFF);
            u8 type = it.type;
            u32 mask = it.mask;
            while (!Test(it.cur == fn_1_2B4A0(it.list))) {
                Entry* e = it.cur.node->e8;
                if (e->kind == 0x2C) {
                    total++;
                    if (self->unk70 == e->unk70)
                        same++;
                }
                it.next(mask, type);
            }
        }
        if (total == same) {
            Sub2C* sub = ((Sub1ED2C*)lbl_1_bss_1ED2C)->p2C;
            fn_1_57228(arg1, sub->unkC);
            if (sub->b10 != 0) {
                Iterator it;
                it = fn_1_2D79C(lbl_1_bss_967C, 0x20, 0xFF);
                u8 type = it.type;
                u32 mask = it.mask;
                while (!Test(it.cur == fn_1_2B4A0(it.list))) {
                    Entry* e = it.cur.node->e8;
                    if (e->kind == 0x2C && e != (Entry*)self) {
                        e->unk70 = 0;
                        e->unkC = 1;
                    }
                    it.next(mask, type);
                }
            }
        } else {
            fn_1_57228(arg1, 1);
        }
        self->unkC = 1;
    }
}
}
