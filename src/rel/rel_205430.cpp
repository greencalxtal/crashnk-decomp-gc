// REL unit .text 0x205430..0x205744.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Per-frame VV effect update. A frame index (arg2, or the stored one plus one
// at -1) gates the work: when it differs from the stored +0x10C and the
// +0x100 flag bit 1 is clear, the +0x8C enabled byte is set and arg1 is
// present, an element is fetched through the global at lbl_80239590, arg1's
// +0x34 owner and its +0x44 table, its index (+0x18, negative means the last
// entry, else the +0x14 fallback) selects a sub-object whose +0xC vector is
// differenced against self's +0x58 by fn_800AD8E4. The squared length picks a
// three-step hysteresis on self's +0x108 counter against the
// lbl_1_data_2DBD8 thresholds (22500/2500/400). Then the +0x38 list is walked
// (fn_1_205E50 when +0x7C or +0x8C is set, fn_1_205744 otherwise) and, when
// +0x4D is set, the +0x50 accumulator passes +0x48 and drains up to four
// fn_1_2058D0 steps. Always returns 1.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct Elem {
    u8 pad00[0x8];
    s32 count;     // 0x8
    u8 pad0C[0x4];
    void** items;  // 0x10
    void* f14;     // 0x14
    s32 index;     // 0x18
};

struct C10 {
    u8 pad00[0x10];
    void** items;  // 0x10
};

struct B34 {
    u8 pad00[0x10];
    C10* f10;      // 0x10
    u8 pad14[0x30];
    u32* f44;      // 0x44
};

struct A8 {
    u8 pad00[0x8];
    s32 f8;  // 0x8
};

struct Arg1 {
    u8 pad00[0x34];
    B34* f34;  // 0x34
};

struct Node {
    Node* next;  // 0x0
};

struct Self {
    u8 pad00[0x38];
    Node* f38;  // 0x38, list sentinel
    u8 pad3C[0xC];
    f32 f48;  // 0x48
    u8 pad4C[0x1];
    u8 f4D;  // 0x4D
    u8 pad4E[0x2];
    f32 f50;  // 0x50
    f32 f54;  // 0x54
    f32* f58;  // 0x58
    u8 pad5C[0x20];
    void* f7C;  // 0x7C
    u8 pad80[0xC];
    u8 f8C;  // 0x8C
    u8 pad8D[0x73];
    u32 f100;  // 0x100
    u8 pad104[0x4];
    s32 f108;  // 0x108
    s32 f10C;  // 0x10C
};

extern "C" {
void fn_800AD8E4(f32* out, f32* a, f32* b);
void fn_1_205E50(Self* self, void* a, f32 dt);
void fn_1_205744(Self* self, void* a, f32 dt);
void fn_1_2058D0(Self* self);
extern A8* lbl_80239590;
extern f32 lbl_1_data_2DBD8[];
extern f32 lbl_1_rodata_17618;

s32 fn_1_205430(Self* self, Arg1* arg1, s32 arg2, f32 dt) {
    s32 v = arg2;
    if (v == -1) {
        v = self->f10C + 1;
    }
    if (self->f10C == v) {
        return 1;
    }
    if (!(self->f100 & 2) && self->f8C != 0 && arg1 != 0) {
        A8* a = lbl_80239590;
        B34* b = arg1->f34;
        C10* c = b->f10;
        Elem* e = (Elem*)c->items[b->f44[a->f8]];
        s32 i = e->index;
        void* sub;
        if (i >= 0) {
            sub = e->items[i];
        } else if (e->count != 0) {
            sub = e->items[e->count - 1];
        } else {
            sub = e->f14;
        }
        f32 vec[3];
        fn_800AD8E4(vec, self->f58, (f32*)sub + 3);
        f32 len2 = vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2];
        if (len2 > lbl_1_data_2DBD8[0]) {
            return 1;
        }
        if (len2 > lbl_1_data_2DBD8[1]) {
            s32 n = ++self->f108;
            if (n > 2) {
                self->f108 = 0;
            } else {
                return 1;
            }
        } else if (len2 > lbl_1_data_2DBD8[2]) {
            s32 n = ++self->f108;
            if (n > 1) {
                self->f108 = 0;
            } else {
                return 1;
            }
        }
    }
    self->f10C = v;
    self->f54 += dt;
    if (self->f7C != 0 || self->f8C != 0) {
        Node* head = (Node*)&self->f38;
        for (Node* n = self->f38; n != head; n = n->next) {
            fn_1_205E50(self, *(void**)((char*)self + 0x38), dt);
        }
        if (self->f4D != 0) {
            self->f50 += dt;
            if (self->f50 > self->f48) {
                s32 n = (s32)(self->f50 / self->f48);
                if (n > 4) {
                    n = 4;
                }
                self->f50 = lbl_1_rodata_17618;
                while (n != 0) {
                    n--;
                    fn_1_2058D0(self);
                }
            }
        }
    } else {
        Node* head = (Node*)&self->f38;
        for (Node* n = self->f38; n != head; n = n->next) {
            fn_1_205744(self, *(void**)((char*)self + 0x38), dt);
        }
        if (self->f4D != 0) {
            self->f50 += dt;
            if (self->f50 > self->f48) {
                s32 n = (s32)(self->f50 / self->f48);
                if (n > 4) {
                    n = 4;
                }
                self->f50 = lbl_1_rodata_17618;
                while (n != 0) {
                    n--;
                    fn_1_2058D0(self);
                }
            }
        }
    }
    return 1;
}
}
