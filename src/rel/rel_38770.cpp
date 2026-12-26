// REL unit .text 0x38770..0x38944 (carved from auto/tu_038700).
//
// fn_1_38770 is a destructor taking (self, s16 freeIt) and returning self:
// it clears lbl_1_bss_B838, tears down the global at lbl_1_bss_28B0 (a
// virtual slot 0x2C call on its +0x44 member with the global as argument),
// runs fn_1_38700 and fn_1_38944, then destroys the intrusive list at
// +0x164 (every node is unlinked and moved to the list at +0xC of its owner
// while the count at +0x14 drops, followed by two virtual slot 0x2C calls),
// the two vtable objects at +0 and +4, and frees self when freeIt is
// positive.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_038700.s); every call's arguments were
// traced in the asm. Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed short s16;
typedef unsigned char u8;

struct Node {
    Node* next; // 0x0
    Node* prev; // 0x4
};

// allocator-like object: slot 0x2C frees a block
struct Heap {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void release(void* p); // 0x2C
};

struct ListOwner {
    Heap* field00; // 0x00
    Node* field04; // 0x04
    Node* field08; // 0x08
    Node* field0C; // 0x0C
    char pad10[0x4];
    int field14; // 0x14
};

struct ListWrap {
    Heap* field00;      // 0x0
    ListOwner* field04; // 0x4
};

struct Obj {
    Heap* field00; // 0x00
    void* field04; // 0x04
    char pad08[0x15C];
    ListWrap* field164; // 0x164
};

extern "C" {
extern void* lbl_1_bss_28B0;
extern u8 lbl_1_bss_B838;

void fn_1_A5B0(void* p, int value);
void fn_1_38700(void);
void fn_1_38944(void* self);
void fn_1_26994(Node** out, ListOwner* list); // begin
void fn_1_269A0(Node** out, ListOwner* list); // end
void fn_80006E00(void* p);

static inline Node* listBegin(ListOwner* l) {
    Node* it;
    fn_1_26994(&it, l);
    return it;
}

static inline Node* listEnd(ListOwner* l) {
    Node* it;
    fn_1_269A0(&it, l);
    return it;
}

// unlink n and put it on the list's free chain (head at field0C)
static inline void listErase(ListOwner* l, Node* n) {
    if (n == l->field08)
        l->field08 = n->next;
    n->next->prev = n->prev;
    n->prev->next = n->next;
    n->next = l->field0C;
    n->prev = l->field0C->prev;
    l->field0C->prev->next = n;
    l->field0C->prev = n;
    l->field0C = n;
    l->field14--;
}

Obj* fn_1_38770(Obj* self, s16 freeIt) {
    if (self != 0) {
        lbl_1_bss_B838 = 0;
        if (lbl_1_bss_28B0 != 0) {
            Heap* inner = *(Heap**)((char*)lbl_1_bss_28B0 + 0x44);
            fn_1_A5B0(lbl_1_bss_28B0, -1);
            inner->release(lbl_1_bss_28B0);
            lbl_1_bss_28B0 = 0;
        }

        fn_1_38700();
        fn_1_38944(self);

        // retail frees wrap and owner even when they are null
        ListWrap* wrap = self->field164;
        if (wrap != 0) {
            ListOwner* owner = wrap->field04;
            if (owner != 0) {
                Node* end;
                Node* it = listBegin(owner);
                while (fn_1_269A0(&end, owner), it != end) {
                    if (it == listEnd(owner))
                        continue; // back to the loop test, as retail
                    Node* n = it;
                    it = it->next;
                    listErase(owner, n);
                }
                owner->field00->release(owner->field04);
            }
            owner->field00->release(owner);
        }
        wrap->field00->release(wrap);

        self->field00->release(self->field04);
        if (freeIt > 0)
            fn_80006E00(self);
    }
    return self;
}
} // extern "C"
