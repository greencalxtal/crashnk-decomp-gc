// REL unit .text 0x22D2FC..0x22D8D0 (VV effects/sound slot table): six
// functions that refresh the slot array of a holder object from the manager
// at lbl_1_bss_60990, dispatch between that refresh and fn_800FFAA4, register
// callbacks at startup, drain a holder's slot list, and release objects.
//
//   fn_1_22D2FC     (464 B) manager list -> holder slot array (refcounted)
//   fn_1_22D4CC     (104 B) manager flag 1 -> fn_801362B8, else refresh + fn_800FFAA4
//   fn_1_22D534     (172 B) startup: two fn_801361E0 registrations
//   fn_1_22D5E0     (204 B) filter the object with fn_8005A5AC, then drain its list
//   fn_1_X0022D6AC  (476 B) per-object dispatch with refcounts (retail symbol name)
//   fn_1_22D888      (72 B) fn_1_1826C0, then release the object
//
// Addresses are the symbols_rel.txt ones (the task card's column is shifted
// by 0xFC). Offsets, calls and arguments come from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_22d2fc.s). A refcount object keeps its
// count at +4; a release calls fn_800590E4 once the low 23 bits reach zero.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

typedef void (*RegFn)(void*, void*);

struct Ref {                       // refcounted object: count at +4
    u8 _00[4];
    s32 rc;
};

struct Slot {                      // holder->items[] element
    void** vtbl;                   // +0; virtual at +0x74 takes (self, flag)
    u8 _04[0xC];
    Ref* f10;                      // +0x10: currently assigned ref
};

struct Arr {                       // list with count at +8 and items at +0x10
    u8 _00[8];
    s32 count;
    u8 _0C[4];
    Slot** items;
};

struct Item {                      // list payload; id word at +0x40
    u8 _00[0x40];
    u32 f40;
};

struct Self {                      // holder / object passed around
    void** vtbl;                   // +0
    s32 rc;                        // +4 (refcount when used as a Ref)
    u8 _08[0x14];
    Arr* f1C;                      // +0x1C
    Arr* f20;                      // +0x20: slot array holder
    s32 f24;                       // +0x24: slot count limit
    u8 _28[0xC];
    s32 f34;                       // +0x34
};

struct Table {                     // mgr->f10
    u8 _00[0x10];
    Ref** f10;                     // +0x10: ref table indexed by id
};

struct Node {                      // list node
    Item* obj;                     // +0
    Node* next;                    // +4
};

struct Mgr {                       // *lbl_1_bss_60990
    u8 _00[0x10];
    Table* f10;                    // +0x10
    u8 _14[4];
    Node* f18;                     // +0x18: list header (first node at header->next)
    u8 f1C;                        // +0x1C: mode byte
};

extern "C" {
extern void* lbl_1_bss_60990;
extern float lbl_1_bss_49DB8[];
extern void* lbl_1_bss_60954;
extern void* lbl_1_bss_60948;
extern void* lbl_8023F720;
extern char lbl_1_data_33750[];
extern void* lbl_802420A0;
extern void* lbl_802408D8;

void fn_800590E4(void* obj);
u8 fn_8005A5AC(void* a, void* b);
void* fn_8005A8B4(void* a);
void* fn_80091E38(void* a);
void fn_8005B9F8(void* a, void* b);
s32 fn_8003D81C(s32 key, void* table);
void fn_8012DD04(void* a, void* b);
void fn_80112E94(void* a, void* b);
int fn_1_13AD88(void* self, float* vector);
void fn_1_1826C0(void* a, void* b);
void fn_1_22BFC0();
void fn_1_22BAE0();
void fn_1_17D00C(void* a, void* b);
void fn_801362B8(void* a, void* b);
void fn_800FFAA4(void* a, void* b);
void fn_801361E0(void* a, void* b, RegFn fn);
}

static void addref(void* p) {
    ((Ref*)p)->rc += 1;
}

// lwz/subi/stw; clrlwi. 9; bne; bl fn_800590E4
static void release(void* p) {
    Ref* r = (Ref*)p;
    r->rc -= 1;
    if (((u32)r->rc & 0x007FFFFFu) == 0) {
        fn_800590E4(p);
    }
}

// Virtual slot 0x74 of an object: (self, flag).
static void slotCall74(void* o, s32 flag) {
    void** vt = *(void***)o;
    ((void (*)(void*, s32))vt[0x74 / 4])(o, flag);
}

static s32 arrCount(Arr* a) {
    return a ? a->count : 0;
}

// Rebuilds the holder's slot array from the manager's list: every node
// whose object passes fn_1_13AD88 contributes its id (once) into the
// holder's items[count], taking a reference on the manager's ref for that
// id. The remaining slots up to self->f24 are cleared.
extern "C" void fn_1_22D2FC(Self* self) {
    Mgr* mgr = (Mgr*)lbl_1_bss_60990;
    float v[3];
    u32 ids[10];                   // retail frame: sp+0x14..0x3B
    s32 count = 0;

    for (Node* n = mgr->f18->next; n != 0 && count < self->f24; n = n->next) {
        Item* o = n->obj;
        v[0] = lbl_1_bss_49DB8[0];
        v[1] = lbl_1_bss_49DB8[1];
        v[2] = lbl_1_bss_49DB8[2];
        if (!(u8)fn_1_13AD88(o, v)) {
            continue;
        }

        u32 id = o->f40;
        s32 i = 0;
        while (i < count && ids[i] != id) {
            i++;
        }
        if (i != count) {          // already listed
            continue;
        }

        Ref* r = mgr->f10->f10[id];
        Slot* t = self->f20->items[count];
        if (r != 0) {
            addref(r);
        }
        if (t->f10 != 0) {
            release(t->f10);
        }
        t->f10 = r;
        slotCall74(t, 1);
        ids[count] = id;
        count++;
    }

    for (s32 idx = count; idx < self->f24; idx++) {
        slotCall74(self->f20->items[idx], 0);
        Slot* t = self->f20->items[idx];
        if (t->f10 != 0) {
            release(t->f10);
        }
        t->f10 = 0;
    }
}

extern "C" void fn_1_22D4CC(Self* self, Self* obj) {
    Mgr* mgr = (Mgr*)lbl_1_bss_60990;
    if (mgr->f1C == 1) {
        fn_801362B8(self, obj);
    } else {
        fn_1_22D2FC(obj);
        fn_800FFAA4(self, obj);
    }
}

// Startup: registers fn_1_22D4CC and fn_1_17D00C with fn_801361E0 for the
// two DOL-side objects. Each object's flag bit (+0x24, mask 4) gates a call
// to fn_1_22BFC0 / fn_1_22BAE0; the registration re-reads the object word.
extern "C" void fn_1_22D534() {
    void* a = lbl_1_bss_60954;
    void* b = lbl_8023F720;
    if (a == 0 || !(((Self*)a)->f24 & 4)) {
        fn_1_22BFC0();
    }
    fn_801361E0(b, lbl_1_bss_60954, (RegFn)fn_1_22D4CC);

    void* c = lbl_1_bss_60948;
    void* b2 = lbl_8023F720;
    if (c == 0 || !(((Self*)c)->f24 & 4)) {
        fn_1_22BAE0();
    }
    fn_801361E0(b2, lbl_1_bss_60948, fn_1_17D00C);
}

// obj is kept only when fn_8005A5AC(obj, *lbl_1_bss_60954) passes; then the
// holder's slot count is copied from self->f34 and each slot is drained:
// fn_8005A8B4 -> fn_80091E38 -> fn_8005B9F8(holder, res), res released.
extern "C" void fn_1_22D5E0(Self* self, Self* obj) {
    Self* sel = 0;
    if (obj != 0 && (fn_8005A5AC(obj, lbl_1_bss_60954) & 0xFF)) {
        sel = obj;
    }
    if (sel == 0) {
        return;
    }

    sel->f24 = self->f34;
    for (s32 i = 0; i < sel->f24; i++) {
        void* p = fn_8005A8B4(sel);
        void* res = fn_80091E38(p);
        fn_8005B9F8(sel->f20, res);
        if (res != 0) {
            release(res);
        }
    }
}

// Per-object dispatch. obj (if it passes fn_8005A5AC with *lbl_802408D8) is
// the working reference p8. If fn_8003D81C(self->f24, lbl_1_data_33750)
// is nonzero, fn_80112E94(p8, item) runs over self->f1C; otherwise p28 (p8
// again when fn_8005A5AC(p8, *lbl_802420A0) passes) receives
// fn_8012DD04(p28, item) over self->f1C. Finally p8 is released and obj is
// passed to fn_8005A5AC with *lbl_1_bss_60954.
extern "C" void fn_1_X0022D6AC(Self* self, Self* obj) {
    Ref* p8 = 0;
    if (obj != 0 && (fn_8005A5AC(obj, lbl_802408D8) & 0xFF)) {
        p8 = (Ref*)obj;
    }
    if (p8 != 0) {
        addref(p8);
    }

    if (p8 != 0) {
        if (fn_8003D81C(self->f24, lbl_1_data_33750) != 0) {
            for (s32 i = 0; i < arrCount(self->f1C); i++) {
                fn_80112E94(p8, self->f1C->items[i]);
            }
        } else {
            Ref* p28 = p8;
            if (!(fn_8005A5AC(p8, lbl_802420A0) & 0xFF)) {
                p28 = 0;
            }
            if (p28 != 0) {
                addref(p28);
            }
            for (s32 i = 0; i < arrCount(self->f1C); i++) {
                fn_8012DD04(p28, self->f1C->items[i]);
            }
            if (p28 != 0) {
                release(p28);
            }
        }
    }

    if (p8 != 0) {
        release(p8);
    }
    if (obj != 0) {
        fn_8005A5AC(obj, lbl_1_bss_60954);
    }
}

extern "C" void fn_1_22D888(void* a, Self* obj) {
    fn_1_1826C0(a, obj);
    if (obj != 0) {
        fn_8005A5AC(obj, lbl_1_bss_60954);
    }
}
