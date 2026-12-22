// REL unit .text 0x73CC..0x7A0C (auto/tu_0073cc, 1600 bytes, three functions):
//
//   fn_1_73CC (0x2DC): per-frame loader pump over the 250-entry table at
//       self+8 (stride 0x60). Starts one pending load, or when the table is
//       drained, runs the post-load pass and re-registers the table through
//       fn_8007B464 with fn_1_6FE4.
//   fn_1_76A8 (0x198): starts a load: attaches the entry's object and the
//       manager to the loader state G (lbl_802329D4) with reference counts,
//       then creates the payload through fn_800650FC.
//   fn_1_7840 (0x1CC): finishes a load: takes the payload from the loader
//       object (fn_1_12BA4) or from fn_800650FC's result, and releases the
//       loader state links.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): the C follows every load,
// store, reference count and call of the retail code, but GC/2.7 does not
// reproduce the retail schedule. The entry table is addressed with raw
// offsets (self+8+i*0x60) because the pump reads one slot past the table
// end (i == 250) on its first check, as retail does.
//
// Names are local placeholders. Offsets and call targets are verified from
// retail (build/GCNE7D/main_rel/asm/auto/tu_0073cc.s).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

// One table entry (0x60 bytes): name first, then the object and state fields.
struct LoadEntry {
    char name[0x44];       // 0x00  compared with strcmp against lbl_1_data_19B4
    void* obj;             // 0x44  refcounted object (count at +4)
    s32 kind;              // 0x48  1 = ready to start, 2..8 = handler index
    s32 state;             // 0x4C  0 free, 1 running, 2 wait, 3 done, 4 failed
    void* payload;         // 0x50
    u8 _54[0xC];
};

// Loader object (lbl_1_bss_E78 points to it): table at +8, 250 entries.
struct LoaderObj {
    u8 _00[8];
    u8 table[250 * 0x60];  // 0x08 .. 0x5DC8 (use entry_at)
    u8 running;            // 0x5DC8
    u8 _5DC9[0x5DCC - 0x5DC9];
    void* _5DCC;           // handle for fn_1_138CE8
    u8 suspended;          // 0x5DD0
    u8 _5DD1[0x5DD4 - 0x5DD1];
    s32 cursor;            // 0x5DD4
};

// Global loader state G (lbl_802329D4, a DOL global).
struct LoadState {
    u8 _00[0x18];
    u8 f18;                // 0x18  flag for fn_80064CCC
    u8 _19[0x30 - 0x19];
    u8 f30;                // 0x30
    u8 _31[0x34 - 0x31];
    void* f34;             // 0x34  manager reference
    void* f38;             // 0x38  object reference
    void* f3C;             // 0x3C  object reference
    u8 _40[4];
    u32 f44;               // 0x44  set to 0x8000 before fn_1_440C
};

extern "C" {
extern void* lbl_1_bss_E78;      // word: pointer to the loader object
extern void* lbl_1_bss_730;      // word: pointer whose +0x80 is the manager
extern void* lbl_1_bss_453FC;    // word: nonzero asks fn_1_10D200 to run
extern void* lbl_802329D4;       // DOL global: loader state G
extern char lbl_1_data_19B4[];   // name constant in .data
extern void fn_1_6FE4();
extern void fn_80064CCC(void*);
extern void fn_1_10D200(void* arg0, u8 arg1);
extern void fn_1_12A3C();
extern void fn_1_12BA4(void** out);
extern void fn_1_440C(u32 level, ...);
extern u8 fn_1_860C(void* self);
extern u8 fn_80065510(void* g, void* payload);
extern void fn_80065520(void* g, void* entry);
extern void* fn_800650FC(void* g, void* entry);
extern void fn_8007B464(void* base, u32 count, u32 size, void (*cb)());
extern int strcmp(const char* a, const char* b);
extern void fn_800590E4(void* obj);
extern void fn_1_7A80(void* self, void* entry);
extern void fn_1_7B6C(void* self, void* entry);
extern void fn_1_7CD8(void* self, void* entry);
extern void fn_1_7F9C(void* self, void* entry);
extern void fn_1_80F0(void* self, void* entry);
extern void fn_1_8204(void* self, void* entry);
extern void fn_1_8324(void* self, void* entry);
extern void fn_1_8404(void* self, void* entry);

void fn_1_7840(LoaderObj* self, LoadEntry* e);
void fn_1_76A8(LoaderObj* self, LoadEntry* e);
void fn_1_73CC(LoaderObj* self);
}

// Manager reached through lbl_1_bss_730; its object pointer sits at +0x80.
struct Manager {
    u8 _00[0x80];
    void* m80;
};

static LoadEntry* entry_at(void* base, s32 index) {
    return (LoadEntry*)((u8*)base + index * 0x60 + 8);
}

static void rc_retain(void* p) {
    if (p != 0) {
        *(u32*)((u8*)p + 4) = *(u32*)((u8*)p + 4) + 1;
    }
}

static void rc_release(void* p) {
    if (p != 0) {
        u32 refs = *(u32*)((u8*)p + 4) - 1;
        *(u32*)((u8*)p + 4) = refs;
        if ((refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

// Retain the new value, release the old one, then store (retail order).
static void rc_set(void** slot, void* value) {
    rc_retain(value);
    void* old = *slot;
    rc_release(old);
    *slot = value;
}

// Per-frame pump of the loader object. Phase 1 starts the next ready entry
// (one per call, through fn_1_76A8). Phase 2, once the cursor is past the
// table, re-registers the table and runs the start pass over lbl_1_bss_E78.
extern "C" void fn_1_73CC(LoaderObj* self) {
    LoadEntry* cur = entry_at(self, self->cursor);
    if (cur->state == 1) {
        if (cur->kind == 1) {
            fn_1_7840(self, cur);
        } else {
            cur->state = 4;
        }
    }

    if (cur->state != 1) {
        if (lbl_1_bss_453FC != 0) {
            fn_1_10D200(lbl_1_bss_453FC, 1);
        }
        while (self->cursor < 250) {
            LoadEntry* e = entry_at(self, self->cursor);
            if (e->state == 0 && e->kind == 1) {
                e->state = 1;
                if (e->kind == 1) {
                    fn_1_76A8(self, e);
                } else {
                    e->state = 4;
                }
                break;
            }
            self->cursor = self->cursor + 1;
        }
    }

    if (self->cursor < 250) {
        return;
    }

    LoadState* g = (LoadState*)lbl_802329D4;
    if (g->f18 != 0) {
        fn_80064CCC(g);
    }

    // Post-load pass: a finished handler entry (kind 2 first runs fn_1_7B6C)
    // moves to state 3. Kind 9 entries are left alone.
    for (s32 i = 0, off = 0; i < 250; i++, off += 0x60) {
        LoadEntry* e = (LoadEntry*)((u8*)self + off + 8);
        if (e->kind != 9 && e->state == 2) {
            if (e->kind == 2) {
                fn_1_7B6C(self, e);
            }
            e->state = 3;
        }
    }

    self->running = 0;
    if ((fn_1_860C(self) & 0xFF) == 0) {
        return;
    }
    if (self->running != 0) {
        return;
    }
    fn_8007B464((u8*)self + 8, 0xFA, 0x60, fn_1_6FE4);

    self->running = 1;
    self->cursor = 0;

    LoaderObj* b = (LoaderObj*)lbl_1_bss_E78;
    for (s32 i = 0, off = 0; i < 250; i++, off += 0x60) {
        LoadEntry* e = (LoadEntry*)((u8*)b + off + 8);
        if (e->state == 0) {
            s32 k = e->kind;
            if (k >= 2 && k < 9) {
                e->state = 1;
                u32 kk = (u32)e->kind;
                if (kk > 8) {
                    e->state = 4;
                } else {
                    switch (kk) {
                    case 2:
                        fn_1_7A80(b, e);
                        break;
                    case 3:
                        fn_1_7CD8(b, e);
                        break;
                    case 4:
                        fn_1_7F9C(b, e);
                        break;
                    case 5:
                        fn_1_80F0(b, e);
                        break;
                    case 6:
                        fn_1_8204(b, e);
                        break;
                    case 7:
                        fn_1_8324(b, e);
                        break;
                    case 8:
                        fn_1_8404(b, e);
                        break;
                    }
                }
            }
        }
    }
    b->suspended = 0;
}

// Start a load on entry e (kind 1): link the entry's object and the manager
// to G, then build the payload. Returns through the name check first: the
// name constant takes the 0x12A3C path.
extern "C" void fn_1_76A8(LoaderObj* self, LoadEntry* e) {
    LoadState* g = (LoadState*)lbl_802329D4;
    void* mgr = ((Manager*)lbl_1_bss_730)->m80;
    (void)self;

    rc_set(&g->f38, e->obj);
    rc_set(&((LoadState*)lbl_802329D4)->f3C, e->obj);
    rc_set(&((LoadState*)lbl_802329D4)->f34, mgr);

    if (strcmp((const char*)e, lbl_1_data_19B4) == 0) {
        fn_1_12A3C();
        return;
    }
    g = (LoadState*)lbl_802329D4;
    g->f44 = 0x8000;
    g->f30 = 0;
    fn_1_440C(0xF, e, g, &lbl_802329D4, 0x8000);
    e->payload = fn_800650FC(lbl_802329D4, e);
    fn_1_440C(0x10, e);
}

// Finish a load on entry e. Name-constant entries take the payload from
// fn_1_12BA4; the others ask fn_80065510 and use the payload's virtual slot
// 0x6C, then drop the G links.
extern "C" void fn_1_7840(LoaderObj* self, LoadEntry* e) {
    if (strcmp((const char*)e, lbl_1_data_19B4) == 0) {
        void* tmp = 0;
        fn_1_12BA4(&tmp);
        void* p = *(void**)((u8*)tmp + 0x1C);
        rc_release(tmp);
        rc_retain(p);
        e->payload = p;
        e->state = 3;
        return;
    }

    void* p = e->payload;
    if (fn_80065510(lbl_802329D4, p) & 0xFF) {
        if (*(u8*)((u8*)p + 0x2D) != 0) {
            u32 sret[2];
            void** vt = *(void***)p;
            ((void (*)(void*, void*))vt[0x6C / 4])(sret, p);
            void* q = *(void**)((u8*)p + 0x1C);
            rc_retain(q);
            e->payload = q;
            e->state = 3;
        } else {
            e->state = 4;
            e->payload = 0;
        }
        fn_80065520(lbl_802329D4, e);

        LoadState* g = (LoadState*)lbl_802329D4;
        rc_set(&g->f38, 0);
        rc_set(&((LoadState*)lbl_802329D4)->f3C, 0);
        rc_set(&((LoadState*)lbl_802329D4)->f34, 0);
    }
}
