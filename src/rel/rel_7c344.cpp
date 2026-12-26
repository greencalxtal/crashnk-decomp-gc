// REL unit .text 0x7C344..0x7C768: attach/detach of an actor to the AI
// difficulty controller `self` (lists at +0x10/+0x14/+0x18, count at +0x1C).
//
// fn_1_7C344(self, obj)  count++, pushes obj on the list at +0x10 when its
//                        record (+0x7C)->0x15 is 0, then rescales obj fields
//                        +0x1D8/+0x1F4 from the new count and clears +0x158/+0x15C.
// fn_1_7C498(self, obj)  count--, clears the slots at (self+0x44)->0x24/0x28
//                        that hold obj and removes obj from the three lists.
//
// EQUIVALENT (see the equivalents table): offsets, constants and calls read
// from retail (build/GCNE7D/main_rel/asm/auto/tu_07c344.s); names are local.

typedef unsigned char u8;
typedef signed int s32;

struct Node {
    Node* next;  // 0x0
    Node* prev;  // 0x4
    void* val;   // 0x8
};
struct It {
    Node* n;
};
struct List {
    void* owner;  // 0x0
    void* sentinel;  // 0x4
    Node* first;  // 0x8
    Node* freeHead;  // 0xC
    s32 pad;  // 0x10
    s32 size;  // 0x14
};
struct Rec {
    u8 pad[0x15];
    u8 flag;  // 0x15
};
struct Obj {
    u8 pad0[0x158];
    s32 f158;
    u8 f15c;
    u8 pad1[0x1d8 - 0x15d];
    float f1d8;
    u8 pad2[0x1f4 - 0x1dc];
    float f1f4;
    u8 pad3[0x205 - 0x1f8];
    u8 f205;
};
struct Slots {
    u8 pad[0x24];
    Obj* a24;
    Obj* a28;
};
struct Ctl {
    u8 pad0[0x10];
    List* l10;
    List* l14;
    List* l18;
    s32 count;  // 0x1C
    void* f20;
    u8 pad1[0x44 - 0x24];
    Slots* slots;  // 0x44
};

extern "C" {
extern float lbl_1_rodata_149D8;
extern float lbl_1_rodata_149DC;
extern float lbl_1_rodata_149E0;

void fn_1_77854(It* out, List* l);  // begin
void fn_1_77848(It* out, List* l);  // end
void fn_1_64730(Obj* o, void* a);
void fn_1_6554C(Obj* o);

void fn_1_7C344(Ctl* self, Obj* obj);
void fn_1_7C498(Ctl* self, Obj* obj);
}

static inline void listErase(List* l, Node* n) {
    if (n == l->first) l->first = n->next;
    n->next->prev = n->prev;
    n->prev->next = n->next;
    n->next = l->freeHead;
    n->prev = l->freeHead->prev;
    l->freeHead->prev->next = n;
    l->freeHead->prev = n;
    l->freeHead = n;
    l->size--;
}

static inline Node* listBegin(List* l) {
    It it;
    fn_1_77854(&it, l);
    return it.n;
}

static inline Node* listEnd(List* l) {
    It it;
    fn_1_77848(&it, l);
    return it.n;
}

static inline void listRemoveAll(List* l, Obj* obj) {
    Node* it = listBegin(l);
    while (it != listEnd(l)) {
        if (it->val == obj) {
            Node* n = it;
            if (it == listEnd(l)) continue;  // back to the loop test, as retail
            it = it->next;
            listErase(l, n);
        } else {
            it = it->next;
        }
    }
}

void fn_1_7C344(Ctl* self, Obj* obj) {
    self->count++;
    if (!((Rec*)*(void**)((char*)obj + 0x7C))->flag) {
        // take a node from the free chain and push it on the front of the list
        List* l = self->l10;
        Node* n = l->freeHead;
        l->freeHead = n->next;
        l->freeHead->prev = n->prev;
        l->freeHead->prev->next = l->freeHead;
        n->val = obj;
        n->next = l->first;
        n->prev = l->first->prev;
        l->first->prev->next = n;
        l->first->prev = n;
        l->first = n;
        l->size++;
    }
    fn_1_64730(obj, self->f20);
    obj->f1d8 = lbl_1_rodata_149D8 * (float)(4 - self->count);
    if (!obj->f205) fn_1_6554C(obj);
    obj->f1f4 = lbl_1_rodata_149DC - lbl_1_rodata_149E0 * (float)self->count;
    obj->f158 = 0;
    obj->f15c = 0;
}

void fn_1_7C498(Ctl* self, Obj* obj) {
    self->count--;
    Slots* s = self->slots;
    if (obj == s->a24) s->a24 = 0;
    if (obj == s->a28) s->a28 = 0;
    listRemoveAll(self->l10, obj);
    listRemoveAll(self->l14, obj);
    listRemoveAll(self->l18, obj);
    fn_1_64730(obj, 0);
    obj->f158 = 0;
    obj->f15c = 0;
}
