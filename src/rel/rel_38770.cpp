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

struct Obj {
    void* field00; // 0x00
    void* field04; // 0x04
    char pad08[0x15C];
    Node* field164; // 0x164
};

struct ListOwner {
    Node* field00; // 0x00
    Node* field04; // 0x04
    Node* field08; // 0x08
    Node* field0C; // 0x0C
    char pad10[0x4];
    int field14; // 0x14
};

extern "C" {
extern void* lbl_1_bss_28B0;
extern u8 lbl_1_bss_B838;

void fn_1_A5B0(void* p, int value);
void fn_1_38700(void);
void fn_1_38944(void* self);
void fn_1_26994(Node** out, ListOwner* list);
void fn_1_269A0(Node** out, ListOwner* list);
void fn_80006E00(void* p);

static void virtual2C(void* obj, void* arg) {
    void** vt = *(void***)obj;
    ((void (*)(void*, void*))vt[0x2C / 4])(obj, arg);
}

Obj* fn_1_38770(Obj* self, s16 freeIt) {
    if (self == 0)
        return self;

    lbl_1_bss_B838 = 0;
    if (lbl_1_bss_28B0 != 0) {
        void* inner = *(void**)((char*)lbl_1_bss_28B0 + 0x44);
        fn_1_A5B0(lbl_1_bss_28B0, -1);
        virtual2C(inner, lbl_1_bss_28B0);
        lbl_1_bss_28B0 = 0;
    }

    fn_1_38700();
    fn_1_38944(self);

    {
        // retail frees wrap and owner even when they are null
        ListOwner* wrap = (ListOwner*)self->field164;
        if (wrap != 0) {
            ListOwner* owner = (ListOwner*)wrap->field04;
            if (owner != 0) {
                Node* it;
                Node* end;
                Node* last;

                fn_1_26994(&it, owner);
                for (;;) {
                    fn_1_269A0(&end, owner);
                    if (it == end)
                        break;
                    // retail asks for end() a second time before unlinking
                    fn_1_269A0(&last, owner);
                    if (it != last) {
                        Node* next = it->next;
                        if (it == owner->field08)
                            owner->field08 = next;
                        it->next->prev = it->prev;
                        it->prev->next = it->next;
                        it->next = owner->field0C;
                        it->prev = owner->field0C->prev;
                        owner->field0C->prev->next = it;
                        owner->field0C->prev = it;
                        owner->field0C = it;
                        owner->field14--;
                        it = next;
                    }
                }
                virtual2C(owner->field00, owner->field04);
            }
            virtual2C(owner->field00, owner);
        }
        virtual2C(wrap->field00, wrap);
    }

    virtual2C(self->field00, self->field04);
    if (freeIt > 0)
        fn_80006E00(self);
    return self;
}
} // extern "C"
