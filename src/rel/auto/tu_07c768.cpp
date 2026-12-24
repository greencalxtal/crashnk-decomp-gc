// main_rel unit .text 0x7C768..0x7CF50: AI difficulty controller (lists at
// +0x10/+0x14/+0x18, count at +0x1C, slot objects at +0x40/+0x4C).
//
// fn_1_7C768 / fn_1_7C78C  one-line accessors (r4 of 7C78C is passed through).
// fn_1_7C7B0(self, obj)    removes obj from the list at +0x10 via fn_1_7C498.
// fn_1_7C844(self)         walks the range from fn_1_2D79C, attaches the entries
//                          that are not flagged (fn_1_7C344), unless +0x54 is set.
// fn_1_7CA80(self)         same walk detaching (fn_1_7C498), then empties the
//                          three lists and resets count.
// fn_1_7CDBC(self)         assigns the slot objects of the manager to the
//                          entries of the list at +0x10.
// fn_1_7CF14(self)         fn_1_7CA80, fn_1_7C844, sets +0x55.
//
// EQUIVALENT (see the equivalents table): offsets, constants and calls read
// from retail (build/GCNE7D/main_rel/asm/auto/tu_07c768.s); names are local.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct Node {
    Node* next;  // 0x0
    Node* prev;  // 0x4
    void* val;   // 0x8
};
struct List {
    void* owner;     // 0x0
    void* sentinel;  // 0x4
    Node* first;     // 0x8
    Node* freeHead;  // 0xC
    s32 pad;         // 0x10
    s32 size;        // 0x14
};
struct Range {  // output of fn_1_2D79C
    void* list;  // 0x0
    Node* cur;   // 0x4
    u32 mask;    // 0x8
    u8 kind;     // 0xC
};
struct Obj {
    u8 pad0[0x8];
    u8 f8;  // 0x8
    u8 pad1[0x38 - 0x9];
    u32 f38;  // 0x38
    u8 pad2[0x7C - 0x3C];
    void* f7c;  // 0x7C
    u8 pad3[0xDC - 0x80];
    s32 fdc;  // 0xDC
    u8 pad4[0x158 - 0xE0];
    Obj* f158;  // 0x158
    u8 f15c;    // 0x15C
    u8 pad5[0x21C - 0x15D];
    float f21c;  // 0x21C
};
struct Ctl {
    u8 pad0[0x10];
    List* l10;  // 0x10
    List* l14;  // 0x14
    List* l18;  // 0x18
    s32 count;  // 0x1C
    u8 pad1[0x40 - 0x20];
    void* f40;  // 0x40
    u8 pad2[0x4C - 0x44];
    void* f4c;  // 0x4C
    u8 pad3[0x54 - 0x50];
    u8 f54;  // 0x54
    u8 f55;  // 0x55
};

extern "C" {
extern void* lbl_1_bss_967C;
extern float lbl_1_rodata_149F0;

void fn_1_2D79C(Range* out, void* mgr, s32 a, s32 b);
void* fn_1_2D83C(void* list, s32 index);
void fn_1_2B4A0(Node** out, void* list);  // end of a range list
void fn_1_77854(void* out, List* l);      // begin
void fn_1_77848(void* out, List* l);      // end
s32 fn_1_59B08(s32 id);
void fn_1_7C344(Ctl* self, Obj* obj);
void fn_1_7C498(Ctl* self, Obj* obj);
float fn_1_790FC(void* p);
s32 fn_1_7AA28(void* self, void* obj);

float fn_1_7C768(Ctl* self);
s32 fn_1_7C78C(Ctl* self, void* obj);
void fn_1_7C7B0(Ctl* self, Obj* obj);
void fn_1_7C844(Ctl* self);
void fn_1_7CA80(Ctl* self);
void fn_1_7CDBC(Ctl* self);
void fn_1_7CF14(Ctl* self);
}

static Node* beginOf(List* l) {
    Node* n;
    fn_1_77854(&n, l);
    return n;
}

static Node* endOf(List* l) {
    Node* n;
    fn_1_77848(&n, l);
    return n;
}

static Node* rangeEnd(void* list) {
    Node* n;
    fn_1_2B4A0(&n, list);
    return n;
}

static void listErase(List* l, Node* n) {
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

// Inner run of the range scans: advance cur over entries that pass the
// mask/kind test, stop at the first one that fails it or at the range end.
static Node* scanRun(void* list, Node* cur, u32 mask, u8 kind) {
    while (rangeEnd(list) != cur) {
        Obj* e = (Obj*)cur->val;
        if (mask == 0xFFFFFFFF || (e->f38 & mask) || e->f8 == kind) break;
        cur = cur->next;
    }
    return cur;
}

static void clearList(List* l) {
    Node* cur = beginOf(l);
    while (cur != endOf(l)) {
        Node* n = cur;
        cur = cur->next;
        listErase(l, n);
    }
}

float fn_1_7C768(Ctl* self) {
    return fn_1_790FC(self->f40);
}

s32 fn_1_7C78C(Ctl* self, void* obj) {
    return fn_1_7AA28(self->f4c, obj);
}

void fn_1_7C7B0(Ctl* self, Obj* obj) {
    Node* cur = beginOf(self->l10);
    while (cur != endOf(self->l10)) {
        if (cur->val == obj) {
            fn_1_7C498(self, obj);
            break;
        }
        cur = cur->next;
    }
}

void fn_1_7C844(Ctl* self) {
    if (self->f54) return;
    Range rg;
    fn_1_2D79C(&rg, lbl_1_bss_967C, 4, 0xFF);
    Node* cur = rg.cur;
    while (rangeEnd(rg.list) != cur) {
        Obj* e = (Obj*)cur->val;
        if (!(e->f38 & 2)) fn_1_7C344(self, e);
        cur = scanRun(rg.list, cur->next, rg.mask, rg.kind);
    }
}

void fn_1_7CA80(Ctl* self) {
    if (!self->f54) {
        Range rg;
        fn_1_2D79C(&rg, lbl_1_bss_967C, 4, 0xFF);
        Node* cur = rg.cur;
        while (rangeEnd(rg.list) != cur) {
            Obj* e = (Obj*)cur->val;
            if (!(e->f38 & 2)) fn_1_7C498(self, e);
            cur = scanRun(rg.list, cur->next, rg.mask, rg.kind);
        }
    }
    self->count = 0;
    clearList(self->l10);
    clearList(self->l14);
    clearList(self->l18);
}

void fn_1_7CDBC(Ctl* self) {
    void* mgr = lbl_1_bss_967C;
    for (s32 i = 0; i < 8; i++) {
        Obj* o = (Obj*)fn_1_2D83C(mgr, i);
        if (!o) continue;
        // skipped when another slot object shares o's non-zero fdc
        bool blocked = false;
        for (s32 j = 0; j < 8; j++) {
            Obj* p = (Obj*)fn_1_2D83C(lbl_1_bss_967C, j);
            if (p && p != o && p->fdc && p->fdc == o->fdc) {
                blocked = true;
                break;
            }
        }
        Obj* found = 0;
        if (!blocked) {
            s32 id = fn_1_59B08(o->f8);
            List* l = self->l10;
            for (Node* cur = beginOf(l); cur != endOf(l); cur = cur->next) {
                Obj* v = (Obj*)cur->val;
                if (fn_1_59B08(v->f8) == id) {
                    found = v;
                    break;
                }
            }
        }
        o->f158 = found;
        o->f15c = 0;
        if (found) {
            found->f158 = o;
            found->f15c = 1;
            found->f21c = lbl_1_rodata_149F0;
        }
    }
}

void fn_1_7CF14(Ctl* self) {
    fn_1_7CA80(self);
    fn_1_7C844(self);
    self->f55 = 1;
}
