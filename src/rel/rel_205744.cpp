// REL unit .text 0x205744..0x2063D0 (VV particle emitter).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Particles are nodes of two intrusive lists on the emitter: +0x38 (active)
// and +0x40 (free); each head is a {next, prev} pair. fn_1_2058D0 spawns one
// particle (recycling the oldest active one when the free list is empty and
// +0x4C is clear) through fn_1_2059D4, which randomises position, velocity
// and colour from the emitter ranges using the random source at
// lbl_1_bss_5BE0C (vtable 0x2C). fn_1_205744 / fn_1_205E50 age one particle
// (identical bodies), fn_1_205FD8 collects particle objects into the render
// batch, fn_1_2061F8 is the timed update entry.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail. fn_1_205744/205E50 read r5 as dt in f1 (the node is
// r4, the emitter r3).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef long long s64;
typedef float f32;

struct Node {
    Node* next;  // 0x0
    Node* prev;  // 0x4
};

struct PObj {
    u8 pad00[0x8];
    s32 f08;
    f32 pos[3];  // 0xC
    f32 f18, f1C, f20, f24;
    u8 pad28[0x8];
    u32 f30;
};

struct Particle {
    Node link;   // 0x0
    u8 active;   // 0x8
    f32 pos[3];  // 0xC
    f32 vel[3];  // 0x18
    f32 f24, f28, f2C, f30, f34, f38;
    PObj* obj;   // 0x3C
    f32 f40, f44, f48;
};

struct Emitter {
    u8 pad00[0x1C];
    u32 f1C;
    u8 pad20[0x18];
    Node active;  // 0x38
    Node freel;   // 0x40
    u8 pad48[0x4];
    u8 noRecycle;  // 0x4C
    u8 pad4D[0x7];
    f32 f54;
    f32* f58;
    u8 pad5C[0xC];
    s32 f68;
    f32 f6C, f70, f74, f78;
    f32* f7C;
    f32 f80, f84, f88;
    u8 f8C;
    u8 pad8D[0x3];
    f32* f90;
    u8 pad94[0xC];
    f32 fA0, fA4, fA8, fAC, fB0, fB4, fB8, fBC, fC0;
    u8 padC4[0xC];
    f32* fD0;
    f32 fD4, fD8, fDC, fE0, fE4, fE8, fEC, fF0, fF4, fF8, fFC;
    u32 f100;
    u8 pad104[0xC];
    s32 f110;
    f32 f114;
};

struct Elem {
    u8 pad00[0x8];
    s32 count;
    u8 pad0C[0x4];
    void** items;
    void* f14;
    s32 index;
};
struct C10 { u8 pad00[0x10]; void** items; };
struct Batch {
    u8 pad00[0x4C];
    s32 count;  // 0x4C
    u8* ents;   // 0x50, 16-byte entries, object at +0xC
};
struct B34 {
    u8 pad00[0x10];
    C10* f10;
    u8 pad14[0x30];
    u32* f44;
};
struct A8 { u8 pad00[0x8]; s32 f8; };
// arg1 of fn_1_205FD8: +0x34 is read both as the render batch and (when the
// +0x8C flag is set) as the B34 element table owner, as retail does.
struct Arg1 {
    u8 pad00[0x34];
    Batch* f34;
};
struct Arg1B {
    u8 pad00[0x34];
    B34* f34;
};
struct VObj { void** vt; };

extern "C" {
void fn_800AD8E4(f32* out, f32* a, f32* b);
f32 fn_1_13A4BC(f32);
void fn_1_2059D4(Emitter* self, Particle* p);
extern A8* lbl_80239590;
extern VObj lbl_1_bss_5BE0C;
extern s32 lbl_1_bss_5BE20;
extern s32 lbl_1_bss_5BE24;
extern VObj* lbl_1_bss_56B98;
extern s64 lbl_1_data_2DBE8;
extern f32 lbl_1_rodata_17618, lbl_1_rodata_17620, lbl_1_rodata_17624;
extern f32 lbl_1_rodata_17628, lbl_1_rodata_1762C, lbl_1_rodata_17630;
extern f32 lbl_1_rodata_17634, lbl_1_rodata_17638, lbl_1_rodata_1763C;
extern f32 lbl_1_rodata_17648, lbl_1_rodata_1764C, lbl_1_rodata_17650;

static inline void unlink(Node* n) {
    n->prev->next = n->next;
    n->next->prev = n->prev;
    n->next = 0;
    n->prev = 0;
}

static inline void push_head(Node* head, Node* n) {
    n->next = head->next;
    n->prev = head;
    head->next->prev = n;
    head->next = n;
}

static inline void age(Emitter* self, Particle* p, f32 dt) {
    if (p->active != 0) {
        p->obj->f24 += p->f30 * dt;
        if (p->obj->f24 >= p->f34) {
            p->active = 0;
            p->obj->f24 = p->f34;
        }
    } else {
        p->obj->f24 -= p->f38 * dt;
        if (p->obj->f24 < 0.0f) {
            unlink(&p->link);
            push_head(&self->freel, &p->link);
            return;
        }
    }
    f32 ax = p->f28 * dt;
    f32 ay = p->f2C * dt;
    f32 az = p->f24 * dt;
    p->obj->f18 = p->obj->f18 + ax;
    p->obj->f1C = p->obj->f1C + ay;
    p->obj->f20 = p->obj->f20 + az;
    f32 half = dt * 0.5f;
    f32 dx = p->vel[0] * dt;
    f32 dy = p->vel[1] * dt;
    f32 dz = p->vel[2] * dt;
    p->pos[0] = p->pos[0] + dx;
    p->pos[1] = p->pos[1] + dy;
    p->pos[2] = p->pos[2] + dz;
    f32 gx = p->f40 * half;
    f32 gy = p->f44 * half;
    f32 gz = p->f48 * half;
    p->vel[0] = p->vel[0] + gx;
    p->vel[1] = p->vel[1] + gy;
    p->vel[2] = p->vel[2] + gz;
}

void fn_1_205744(Emitter* self, Particle* p, f32 dt) { age(self, p, dt); }

void fn_1_2058D0(Emitter* self) {
    bool freeEmpty = (self->freel.prev == &self->freel && self->freel.next == &self->freel);
    if (freeEmpty) {
        if (self->noRecycle != 0) {
            return;
        }
        Node* oldest = self->active.prev;
        unlink(oldest);
        push_head(&self->freel, oldest);
    }
    Particle* p = (Particle*)self->freel.prev;
    fn_1_2059D4(self, p);
    unlink(&p->link);
    push_head(&self->active, &p->link);
}

static inline f32 rnd01() {
    s32 r = ((s32(*)(VObj*))lbl_1_bss_5BE0C.vt[0x2C / 4])(&lbl_1_bss_5BE0C);
    return (f32)r / lbl_1_rodata_17630;
}

void fn_1_2059D4(Emitter* self, Particle* p) {
    f32 ra = lbl_1_rodata_1762C * rnd01() + lbl_1_rodata_17628;
    f32 rb = lbl_1_rodata_1762C * rnd01() + lbl_1_rodata_17628;
    f32 rc = lbl_1_rodata_1762C * rnd01() + lbl_1_rodata_17628;
    PObj* o = p->obj;
    o->f08 = self->f68;
    o = p->obj;
    o->f18 = self->f6C;
    o->f1C = self->f70;
    p->obj->f24 = self->fEC;
    f32 hi = self->f78;
    f32 lo = self->f74;
    p->obj->f20 = (hi - lo) * rnd01() + lo;
    p->obj->f30 = self->f1C;
    p->active = 1;
    f32* v = self->f58;
    o = p->obj;
    o->pos[0] = v[0] + ra * self->f80;
    o->pos[1] = v[1] + rb * self->f84;
    o->pos[2] = v[2] + rc * self->f88;
    v = self->f58;
    p->pos[0] = v[0] + ra * self->f80;
    p->pos[1] = v[1] + rb * self->f84;
    p->pos[2] = v[2] + rc * self->f88;
    f32* w = self->f90;
    p->vel[0] = w[0];
    p->vel[1] = w[1];
    p->vel[2] = w[2];
    p->vel[0] = self->fAC * fn_1_13A4BC(lbl_1_rodata_17634 * self->f54) + p->vel[0];
    p->vel[1] = self->fB0 * fn_1_13A4BC(lbl_1_rodata_17634 * self->f54 + lbl_1_rodata_17638) + p->vel[1];
    p->vel[2] = self->fB4 * fn_1_13A4BC(lbl_1_rodata_17634 * self->f54 + lbl_1_rodata_1763C) + p->vel[2];
    p->vel[0] = p->vel[0] + self->fB8 * ra;
    p->vel[1] = p->vel[1] + self->fBC * rb;
    p->vel[2] = p->vel[2] + self->fC0 * rc;
    f32* d = self->fD0;
    p->f40 = d[0];
    p->f44 = d[1];
    p->f48 = d[2];
    f32 sx = ra * self->fD4;
    f32 sy = rb * self->fD8;
    f32 sz = rc * self->fDC;
    p->f40 = p->f40 * (sx + self->fE0);
    p->f44 = p->f44 * (sy + self->fE4);
    p->f48 = p->f48 * (sz + self->fE8);
    p->f24 = self->fA0;
    f32 c = (self->fD4 * ra < lbl_1_rodata_17618) ? lbl_1_rodata_17628 : lbl_1_rodata_17620;
    p->f24 = p->f24 * -c;
    p->f28 = self->fA4;
    p->f2C = self->fA8;
    p->f30 = self->fF0;
    p->f34 = self->fF4;
    p->f38 = self->fF8;
}

void fn_1_205E50(Emitter* self, Particle* p, f32 dt) { age(self, p, dt); }

s32 fn_1_205FD8(Emitter* self, Arg1* arg) {
    lbl_1_bss_5BE20++;
    Node* head = &self->active;
    if (self->f8C != 0) {
        Arg1B* a = (Arg1B*)arg;
        for (Node* n = self->active.next; n != head; n = n->next) {
            Particle* p = (Particle*)n;
            lbl_1_bss_5BE24++;
            B34* b = a->f34;
            Elem* e = (Elem*)b->f10->items[b->f44[lbl_80239590->f8]];
            s32 i = e->index;
            void* sub;
            if (i >= 0) {
                sub = e->items[i];
            } else if (e->count != 0) {
                sub = e->items[e->count - 1];
            } else {
                sub = e->f14;
            }
            fn_800AD8E4(p->obj->pos, p->pos, (f32*)sub + 3);
            Batch* bt = arg->f34;
            *(PObj**)(bt->ents + bt->count * 16 + 0xC) = p->obj;
            bt->count++;
        }
    } else if (self->f7C != 0) {
        for (Node* n = self->active.next; n != head; n = n->next) {
            Particle* p = (Particle*)n;
            lbl_1_bss_5BE24++;
            f32* v = self->f7C;
            f32 x = p->pos[0] + v[0];
            f32 y = p->pos[1] + v[1];
            f32 z = p->pos[2] + v[2];
            p->obj->pos[0] = x;
            p->obj->pos[1] = y;
            p->obj->pos[2] = z;
            Batch* bt = arg->f34;
            *(PObj**)(bt->ents + bt->count * 16 + 0xC) = p->obj;
            bt->count++;
        }
    } else {
        for (Node* n = self->active.next; n != head; n = n->next) {
            Particle* p = (Particle*)n;
            lbl_1_bss_5BE24++;
            Batch* bt = arg->f34;
            *(PObj**)(bt->ents + bt->count * 16 + 0xC) = p->obj;
            bt->count++;
        }
    }
    return 1;
}

s32 fn_1_2061F8(Emitter* self, VObj* arg) {
    if (self->f100 & 1) {
        s64 us = ((s64(*)(VObj*))arg->vt[0x5C / 4])(arg);
        s64 q = us / 1000000;
        f32 t = lbl_1_rodata_17648 * (f32)q;
        if (lbl_1_data_2DBE8 != q) {
            lbl_1_data_2DBE8 = q;
            lbl_1_bss_5BE20 = 0;
            lbl_1_bss_5BE24 = 0;
        }
        s32 key = -1;
        if (lbl_1_bss_56B98 != 0) {
            key = *(s32*)((u8*)lbl_1_bss_56B98 + 0x60);
        }
        if (self->fFC < lbl_1_rodata_17618) {
            self->fFC = t;
        }
        f32 d;
        if (self->f110 == key && key != -1) {
            d = self->f114;
        } else {
            d = t - self->fFC;
            if (d >= lbl_1_rodata_1764C) {
                d = lbl_1_rodata_1764C;
            }
            if (d <= lbl_1_rodata_17618) {
                d = lbl_1_rodata_17618;
            }
            self->f114 = d;
            self->fFC = t;
        }
        if (d <= lbl_1_rodata_17650) {
            return 0;
        }
        ((s32(*)(Emitter*, VObj*, s32))((VObj*)self)->vt[0xAC / 4])(self, arg, key);
        self->f110 = key;
    }
    ((void(*)(Emitter*, VObj*))((VObj*)self)->vt[0x84 / 4])(self, arg);
    return 0;
}

void fn_1_206398(VObj* self, VObj* other) {
    ((void(*)(VObj*, VObj*))other->vt[0x88 / 4])(other, self);
}
}
