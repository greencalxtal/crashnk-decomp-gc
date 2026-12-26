// REL unit .text 0x30368..0x30DB0: the per-entity update (fn_1_30368), its timer
// and state helpers, and the list scans that move the entity between states.
// States live in the timer block (+4 = state, +8 = next state, +0x10 = handle).
//
// Names are local placeholders: only offsets, symbols and callees are verified
// from retail. Behaviour follows the retail asm; the list walks in fn_1_307C4
// and fn_1_30AEC are rewritten as plain loops over the same nodes.
// The sret helpers (fn_1_2D79C, fn_1_2B4A0) write their result through the
// first argument, as the retail calls do.

typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct Item;

struct Node {
    Node* next;             // 0x00
    char pad04[4];
    Item* item;             // 0x08
};

struct Iter {
    Node* first;            // 0x00: list head
    Node* cur;              // 0x04: first position
    u32 key;                // 0x08
    u8 flag;                // 0x0C
};

struct Tim {
    char pad0[4];
    s32 state;              // 0x04
    s32 next;               // 0x08
    char pad0C[4];
    void* handle;           // 0x10
};

struct Clk {
    char pad0[8];
    s32 delta;              // 0x08
    u32 now;                // 0x0C
};

struct Ent {
    void* unk0;             // 0x00: object with a virtual at 0x1C
    char* unk4;             // 0x04
    char pad08[4];
    char* unkC;             // 0x0C
    Tim* unk10;             // 0x10
    Clk* unk14;             // 0x14
    s32 unk18;              // 0x18
    s32 unk1C;              // 0x1C
    char pad20[4];
    s32 unk24;              // 0x24
    s32 unk28;              // 0x28
    s32 unk2C;              // 0x2C
    s32 unk30;              // 0x30
    s32 unk34;              // 0x34
    s32 unk38;              // 0x38
    u8 unk3C;               // 0x3C
    u8 unk3D;               // 0x3D
    char pad3E[2];
    s32 unk40;              // 0x40
};

extern "C" {
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_28B0;
extern s32 lbl_1_bss_2B3D4;
extern void* lbl_1_bss_36DB4;
extern void* lbl_1_bss_48F78;
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_8904;
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_B834;
extern char lbl_1_data_37E8;

void fn_1_13A2DC(void* buf, s32 n, const char* fmt, ...);
void fn_1_1698D0(void* manager, void* object);
s32 fn_1_27508(void* self);
void fn_1_27E48(void* o, s32 a);
s32 fn_1_275A0(void* mgr, s32 n);
void fn_1_2B4A0(void* out, void* list);
void fn_1_2D2D8(void* mgr, void* o);
void fn_1_2D354(void* mgr);
void fn_1_2D79C(void* out, void* mgr, s32 a, s32 b);
s32 fn_1_353B0(s32 var, s32 obj);
void fn_1_391D8(void* self, s32 arg);
s32 fn_1_57474(void* o);
void fn_1_57AD4(void* o, s32 b);
u32 fn_1_6C2FC(void* o, s32 a);
void fn_1_80334(void* a, s32 b, s32 mode, s32 type, void* player);
void fn_1_944E4(void* a, s32 b);
void fn_1_9550(void* handle, void* block);
s32 fn_1_AAAC0(s32 mgr, void* buf);
void* fn_1_AAB3C(s32 mgr, s32 index);
char* fn_1_AE5EC(s32 a);
void fn_1_D9270(void* o);
}

extern "C" void fn_1_30AEC(Ent* self);
extern "C" void fn_1_30640(Ent* self, s32 base);
extern "C" u32 fn_1_30D14(Ent* self);

// Timer update: runs the state machine of one entity.
extern "C" void fn_1_30368(Ent* self) {
    Tim* t = self->unk10;
    Clk* c = self->unk14;
    u32 now = c->now;
    s32 st = t->state;

    if (st == 0) {
        void* P = lbl_1_bss_28B0;
        u8 v4 = 1;
        u8 v0 = 0;
        u8 v5 = 1;
        if (FLD(s32, P, 0x180) == 0 && FLD(s32, P, 0x184) == 0) {
            v0 = 1;
        }
        if (v0 == 0 && FLD(s32, P, 0x180) != 6) {
            v5 = 0;
        }
        if (v5 == 0 && FLD(s32, P, 0x180) != 7) {
            v4 = 0;
        }
        self->unk3D = v4;
        if (FLD(s32, lbl_1_bss_28B0, 0x24C) != 0) {
            return;
        }
        u32 r29 = 0;
        if (self->unk3C != 0) {
            r29 = fn_1_30D14(self);
        }
        if (r29 == 0) {
            self->unk3C = 0;
        }
        s32 v3 = (self->unk3C != 0) ? 1 : 2;
        t->next = v3;
        fn_1_9550(t->handle, t);
        self->unk18 = (s32)c->now;
        fn_1_30640(self, (s32)(now + r29));
        return;
    }
    if (st == 1) {
        if (now > (u32)self->unk1C) {
            self->unk3C = 0;
            t->next = 2;
            fn_1_9550(t->handle, t);
        }
        return;
    }
    if (st == 2) {
        if (fn_1_27508(lbl_1_bss_8904) != 0) {
            t->next = 3;
            fn_1_9550(t->handle, t);
        }
        return;
    }
    if (st == 3) {
        if (now > (u32)self->unk24) {
            t->next = 4;
            fn_1_9550(t->handle, t);
        }
        return;
    }
    if (st == 4) {
        if (now > (u32)self->unk28) {
            t->next = 5;
            fn_1_9550(t->handle, t);
        }
        return;
    }
    if (st == 5) {
        if (now > (u32)self->unk2C) {
            t->next = 6;
            fn_1_9550(t->handle, t);
        }
        return;
    }
    if (st == 6) {
        u32 k = (u32)FLD(s32, lbl_1_bss_27C0, 0x78);
        if (k != 0 && FLD(u32, FLD(void*, lbl_1_bss_84C0, 0x10), 0xC) >= k * 0x3E8) {
            fn_1_30AEC(self);
        }
        if (self->unk40 > 0) {
            self->unk40 = self->unk40 - c->delta;
            if (self->unk40 <= 0) {
                self->unk40 = 0;
                fn_1_30AEC(self);
            }
        }
    }
}

// Resets the entity's timers from its clock block.
extern "C" void fn_1_30618(Ent* self) {
    fn_1_30640(self, (s32)self->unk14->now);
}

// Resets the entity's timers from `base` (or from its clock when the
// entity is flagged or the game is in state 5).
extern "C" void fn_1_30640(Ent* self, s32 base) {
    if (self->unk3D != 0 || FLD(s32, lbl_1_bss_27C0, 0x54) == 5) {
        self->unk3C = 0;
        self->unk1C = (s32)self->unk14->now;
        self->unk24 = self->unk1C + 0x3E8;
        self->unk28 = self->unk24;
        self->unk2C = self->unk28;
        self->unk30 = 0;
        self->unk34 = 0;
        return;
    }
    self->unk1C = base;
    self->unk24 = base + 0xBB8;
    self->unk28 = self->unk24 + 0x3E8;
    self->unk2C = self->unk28 + 0x3E8;
    self->unk30 = 0;
    self->unk34 = 0;
}

// Per-frame check of the object against the game state (state 0xB).
extern "C" void fn_1_306D8(Ent* self, void* ent, u8 flag, s32 limit) {
    void* Q = lbl_1_bss_27C0;
    s32 r31 = FLD(s32, Q, 0x4C);
    if (FLD(s32, Q, 0x58) == 0xB) {
        if (fn_1_57474(ent) == 1) {
            fn_1_D9270(lbl_1_bss_36DB4);
        }
        if (limit > r31 && fn_1_57474(ent) == 1 &&
            (u32)FLD(u32, ent, 0x130) >= (u32)FLD(u32, Q, 0x6C)) {
            fn_1_30AEC(self);
        }
    } else if (flag != 0 && r31 != 0 && limit > r31) {
        fn_1_27E48((char*)ent + 0x10, 0xB);
        fn_1_2D2D8(lbl_1_bss_967C, ent);
    }
}

// Scans the 0x967C list for entities that match the key; sets the count
// timer when it finds at most one.
extern "C" void fn_1_307C4(Ent* self, void* a1, void* a2) {
    if (FLD(s32, lbl_1_bss_27C0, 0x54) != 4) {
        return;
    }
    if (a1 != 0) {
        s32 t74 = FLD(s32, lbl_1_bss_27C0, 0x74);
        if (t74 != 0 && FLD(s32, a1, 0xE8) >= t74) {
            fn_1_57AD4(a1, 1);
            u32 cnt = 0;
            u32 seen = 0;
            Iter it;
            fn_1_2D79C(&it, lbl_1_bss_967C, 4, 0xFF);
            Node* list = it.first;
            Node* cur = it.cur;
            u32 key = it.key;
            u8 flag = it.flag;
            for (;;) {
                void* e;
                fn_1_2B4A0(&e, list);
                if (cur == e) {
                    break;
                }
                Item* item = cur->item;
                if (FLD(u8, item, 0x150) == 0) {
                    s32 kind = FLD(s32, item, 0xDC);
                    if (kind == 0) {
                        cnt += 1;
                    } else if (!(seen & (1u << kind))) {
                        seen |= 1u << kind;
                        cnt += 1;
                    }
                }
                cur = cur->next;
                for (;;) {
                    fn_1_2B4A0(&e, list);
                    if (cur == e) {
                        break;
                    }
                    Item* it2 = cur->item;
                    if (key + 0x10000 == 0xFFFF || (key & FLD(u32, it2, 0x38)) ||
                        flag == FLD(u8, it2, 0x8)) {
                        break;
                    }
                    cur = cur->next;
                }
            }
            if (cnt <= 1) {
                self->unk40 = 0x5DC;
                fn_1_30AEC(self);
            }
        }
    }
    if (a2 != 0) {
        s32 t70 = FLD(s32, lbl_1_bss_27C0, 0x70);
        if (t70 != 0 && FLD(s32, a2, 0xE0) >= t70) {
            self->unk40 = 0;
            fn_1_30AEC(self);
        }
    }
}

// Reacts to the game state for one entity (states 0, 4).
extern "C" void fn_1_309A0(Ent* self, void* a1) {
    s32 st = FLD(s32, lbl_1_bss_27C0, 0x54);
    if (st == 4) {
        if (FLD(s32, lbl_1_bss_27C0, 0x58) == 0x11 &&
            FLD(u32, a1, 0x130) >= (u32)FLD(u32, lbl_1_bss_36DB4, 0x18)) {
            fn_1_30AEC(self);
        }
        return;
    }
    if (st == 0) {
        if (FLD(s32, lbl_1_bss_27C0, 0x58) == 5 &&
            FLD(u32, a1, 0x130) >= (u32)FLD(u32, lbl_1_bss_36DB4, 0x18)) {
            fn_1_80334(lbl_1_bss_1ED2C, FLD(s32, lbl_1_bss_27C0, 0x50), st, FLD(s32, lbl_1_bss_27C0, 0x58), a1);
            fn_1_30AEC(self);
        }
    }
}

extern "C" void fn_1_30A64(Ent* self) {
    self->unk38 += 1;
}

// Drops one reference; leaves the state when the count runs out.
extern "C" void fn_1_30A74(Ent* self) {
    s32 old = self->unk38;
    self->unk38 = old - 1;
    if (fn_1_275A0(lbl_1_bss_8904, old) > 1) {
        if (self->unk38 == 1) {
            fn_1_30AEC(self);
        }
    } else if (self->unk38 == 0) {
        fn_1_30AEC(self);
    }
}

// Moves the entity to state 7 once its scan finds it idle.
extern "C" void fn_1_30AEC(Ent* self) {
    if (self->unk40 > 0 || self->unk3D != 0 || self->unk10->state == 7 ||
        FLD(u8, lbl_1_bss_27C0, 0x85) != 0) {
        return;
    }
    if (FLD(s32, lbl_1_bss_27C0, 0x54) == 4 || FLD(s32, lbl_1_bss_27C0, 0x58) == 5) {
        Iter it;
        fn_1_2D79C(&it, lbl_1_bss_967C, 4, 0xFF);
        Node* list = it.first;
        Node* cur = it.cur;
        u32 key = it.key;
        u8 flag = it.flag;
        for (;;) {
            void* e;
            fn_1_2B4A0(&e, list);
            if (cur == e) {
                break;
            }
            fn_1_944E4(FLD(void*, cur->item, 0x78), 1);
            cur = cur->next;
            for (;;) {
                fn_1_2B4A0(&e, list);
                if (cur == e) {
                    break;
                }
                Item* it2 = cur->item;
                if (key + 0x10000 == 0xFFFF || (key & FLD(u32, it2, 0x38)) ||
                    flag == FLD(u8, it2, 0x8)) {
                    break;
                }
                cur = cur->next;
            }
        }
    }
    void* obj = self->unk0;
    typedef s32 (*VFn)(void*, s32);
    VFn virt = *(VFn*)((char*)*(void**)obj + 0x1C);
    s32 var = virt(obj, 0x14);
    if (var != 0) {
        var = fn_1_353B0(var, (s32)obj);
    }
    fn_1_1698D0(lbl_1_bss_48F78, (void*)var);
    Tim* t = self->unk10;
    t->next = 7;
    fn_1_9550(t->handle, t);
}

// Clears the global object counters at the end of a level.
extern "C" void fn_1_30CAC(void) {
    fn_1_2D354(lbl_1_bss_967C);
    fn_1_391D8(lbl_1_bss_B834, 0);
    FLD(s32, FLD(void*, lbl_1_bss_84C0, 0x10), 0x40) = 0;
    FLD(s32, lbl_1_bss_1ED2C, 0x1AC) = 0;
}

// Formats "<name>-anim-cam" for the current camera and looks it up; returns
// the handle, or 0 when it is not registered.
extern "C" u32 fn_1_30D14(Ent* self) {
    (void)self;
    s32 mgr = lbl_1_bss_2B3D4;
    char buf[0x100];
    fn_1_13A2DC(buf, 0x100, &lbl_1_data_37E8, fn_1_AE5EC(FLD(s32, lbl_1_bss_27C0, 0x50)));
    s32 index = fn_1_AAAC0(mgr, buf);
    if (index == -1) {
        return 0;
    }
    void* o = fn_1_AAB3C(mgr, index);
    if (o != 0) {
        return fn_1_6C2FC(o, 0);
    }
    return 0;
}
