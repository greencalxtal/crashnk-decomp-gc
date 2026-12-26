// Engine unit .text 0x800ECE48..0x800EE328: the animation player/combiner
// behind igAnimationSequence playback. Two global singleton handles are
// created by fn_800ECE48 and released by fn_800ECF0C; the rest advances
// 64-bit fixed-point (18 fraction bits) animation clock entries, resolves
// key frames through per-track evaluators and blends quaternion/translation
// tracks into 4x4 matrices.
//
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. The layouts below are read off the retail code (offsets
// are what the compiled functions touch), not from engine headers.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;

struct V3 {
    f32 x, y, z;
};
struct V4 {
    f32 x, y, z, w;
};
struct M44 {
    f32 m[16];
};

// Every engine object starts with a vtable and a reference count. The count
// lives in the low 23 bits; fn_800590E4 destroys the object at zero.
struct Obj {
    void** vtable; // 0x00
    u32 refCount;  // 0x04
};

struct List { // growable pointer array
    u8 _00[8];
    s32 count; // 0x08
    u8 _0C[4];
    void** items; // 0x10
};

struct Seq : Obj { // animation sequence player
    s32 count08; // 0x08
    u8 _0C[8];
    void** items10; // 0x10
    s32 state14; // 0x14
    u8 _18[4];
    u8 flag1C; // 0x1C
    u8 _1D[3];
    f32 weight20; // 0x20
    u8 _24[4];
    u64 time28; // 0x28 (64-bit clock)
};

struct Eval : Obj { // per-track key evaluator (methods called by the player)
    f32 f08; // 0x08
    f32 f0C; // 0x0C
    u64 v10; // 0x10
    u64 v18; // 0x18
};

struct TrkA : Obj { // track of a group (self->p10)
    s32 id08; // 0x08
    Seq* owner0C; // 0x0C
    Eval* eval10; // 0x10
    V4 quat14; // 0x14
    V3 trans24; // 0x24
    s32 key30; // 0x30
    u8 flag34; // 0x34
    u8 _35[3];
    s32 mirror38; // 0x38
};

struct TrkB : Obj { // key of a sequence (Seq->items10)
    s64 key08; // 0x08
    Eval* eval10; // 0x10
};

struct E1 : Obj { // track group
    s32 count08; // 0x08
    u8 _0C[4];
    TrkA** items10; // 0x10
};

struct Info { // key/time table of a sequence
    u8 _00[0x20];
    u64 a20; // 0x20
    u64 b28; // 0x28
    u64 dur30; // 0x30
};

struct E2 : Obj { // playback entry
    Info* info08; // 0x08
    s32 flag0C; // 0x0C
    s32 type10; // 0x10
    s32 state14; // 0x14
    Seq* seq18; // 0x18
    u8 flag1C; // 0x1C
    u8 _1D[3];
    f32 weight20; // 0x20
    u8 _24[4];
    u64 t28; // 0x28
    u64 t30; // 0x30
    f32 scale38; // 0x38
    u8 _3C[4];
    u64 dur40; // 0x40
    u64 start48; // 0x48
    f32 blend50; // 0x50
    f32 range54; // 0x54
    u64 v58; // 0x58
    u64 len60; // 0x60
    u8 _68[0x10];
    E2* parent78; // 0x78
    u8 flag7C; // 0x7C
    u8 _7D;
    u8 flag7E; // 0x7E
    u8 _7F;
    u64 a80; // 0x80
    u64 t88; // 0x88
    u64 a90; // 0x90
};

struct Self : Obj { // the player object
    u8 _08[4];
    Obj* p0C; // 0x0C (vtable slot 0x54 returns a count)
    List* p10; // 0x10 (array of E1*)
    List* p14; // 0x14 (array of s32)
    List* p18; // 0x18 (array of E2*)
    u8* p1C; // 0x1C (array of V4)
    u8* p20; // 0x20 (array of M44, stride 0x40)
    s32 i24; // 0x24
    u64 t28; // 0x28 last update time
    u8 valid30; // 0x30
    u8 b31; // 0x31
    u8 _32[2];
    u8 b34; // 0x34
    u8 _35[3];
    f32 scale38; // 0x38
};

extern "C" {
extern Obj* lbl_8023E60C;
extern Obj* lbl_8023E61C;
extern f32 lbl_801E79C0; // 0.0f
extern f32 lbl_801E79C4; // 1.0f
extern f64 lbl_801E79C8; // 2^52

void* fn_8004E1C0(); // memory pool 3
void* fn_800F0178(void* pool);
void* fn_800F4BC0(void* pool);
void fn_800590E4(void* object);

void fn_800F41E8(void* entry, u64 now);
u32 fn_80130E4C(s64 num, s64 den, s64* rem); // 64-bit divide with remainder
void fn_800EE938(Self* self);
void fn_800EF240(Self* self, E2* entry);

// MSL/engine float and 64-bit helpers (defined outside this unit).
u64 __cvt_dbl_usll(f64 value);
f32 __cvt_sll_flt(s32 hi, s32 lo);
u64 __div2i(s32 ahi, s32 alo, s32 bhi, s32 blo);

// Quaternion/matrix helpers of the engine.
void fn_800AAAA8(V4* q, const M44* m); // matrix -> quaternion
void fn_800AB090(const V4* q, M44* m); // quaternion -> matrix
void fn_800AB260(V4* out, const V4* a, const V4* b, f32 t); // quaternion slerp
void fn_800A6EFC(M44* m, V3* t); // read translation column
}

static inline void releaseObj(void* p) {
    if (p == 0)
        return;
    Obj* o = (Obj*)p;
    o->refCount--;
    if ((o->refCount & 0x7FFFFF) == 0)
        fn_800590E4(o);
}

// Scaled time as a 64-bit fixed-point value (18 fraction bits).
static inline u64 scaleTicks(u32 t, f32 scale) {
    return (u64)((f32)t * scale) << 18;
}

// The two singleton handles created once and released at shutdown. The
// refcount release is igObject::release inlined, as in the retail code.
extern "C" void fn_800ECE48() {
    void* pool = fn_8004E1C0();
    releaseObj(lbl_8023E60C);
    Obj* a = (Obj*)fn_800F0178(pool);
    lbl_8023E60C = a;
    ((u8*)a)[0x1C] = 0;
    pool = fn_8004E1C0();
    releaseObj(lbl_8023E61C);
    lbl_8023E61C = (Obj*)fn_800F4BC0(pool);
}

extern "C" void fn_800ECF0C() {
    releaseObj(lbl_8023E60C);
    lbl_8023E60C = 0;
    releaseObj(lbl_8023E61C);
    lbl_8023E61C = 0;
}

// Walk the track groups backwards from the last track to the group's current
// limit. Once a track owned by `entry` is seen, every following track whose
// owner has the same id as a meta-list element selects that element: the
// highest key wins and its owner sequence is returned (0 when none matches).
extern "C" Seq* fn_800ECFA0(Self* self, E2* entry, TrkA** out) {
    s32 count = ((s32 (*)(Obj*))self->p0C->vtable[0x54 / 4])(self->p0C);
    List* meta = (List*)*(void**)((u8*)entry->info08 + 0x18);
    Seq* result = 0;
    s32 bestKey = 0;
    u8 haveBest = 0;
    for (s32 i = 0; i < count; i++) {
        E1* group = ((E1**)self->p10->items)[i];
        s32 limit = ((s32*)self->p14->items)[i];
        u8 found = 0;
        for (s32 j = group->count08 - 1; j >= limit; j--) {
            TrkA* t = ((TrkA**)group->items10)[j];
            Seq* owner = t->owner0C;
            if (owner == (Seq*)entry) {
                found = 1;
                continue;
            }
            if (!found)
                continue;
            s32 key = t->key30;
            if (haveBest && key <= bestKey)
                break;
            u8 inMeta = 0;
            for (s32 k = 0; k < meta->count; k++) {
                TrkA* cand = (TrkA*)meta->items[k];
                if (*(u32*)((u8*)owner + 0x08) == (u32)cand->id08) {
                    *out = cand;
                    bestKey = key;
                    result = owner;
                    inMeta = 1;
                    haveBest = 1;
                    break;
                }
            }
            if (inMeta)
                break;
        }
    }
    return result;
}

// Detach `entry` from every track that references it: the first referencing
// track found walking each group backwards marks the ones behind it with
// state 3, then the entry's own sequence pointer is dropped.
extern "C" void fn_800ED0F4(Self* self, E2* entry) {
    s32 count = ((s32 (*)(Obj*))self->p0C->vtable[0x54 / 4])(self->p0C);
    for (s32 i = 0; i < count; i++) {
        E1* group = ((E1**)self->p10->items)[i];
        s32 n = group->count08;
        if (n >= 1) {
            u8 found = 0;
            do {
                n--;
                TrkA* t = ((TrkA**)group->items10)[n];
                Seq* owner = t->owner0C;
                if (owner == (Seq*)entry) {
                    found = 1;
                } else if (found) {
                    owner->state14 = 3;
                }
            } while (n != 0);
        }
    }
    entry->flag0C = 0;
    releaseObj(entry->seq18);
    entry->seq18 = 0;
    fn_800EE938(self);
}

// Advance every playback entry by one update step.
// now is the current 64-bit fixed-point time (18 fraction bits).
extern "C" s32 fn_800ED200(Self* self, s64 now) {
    List* list = self->p18;
    s32 count = list->count;
    if (count == 0)
        return 0;

    for (s32 i = 0; i < count; i++) {
        E2* e = (E2*)list->items[i];
        if (e->state14 == 0 || e->flag1C != 0)
            fn_800F41E8(e, now);
    }

    u32 t = (u32)(now >> 18);

    for (s32 i = 0; i < count; i++) {
        E2* e = (E2*)list->items[i];
        s32 type = e->flag0C;
        s32 st = e->state14;
        s32 sub = e->type10;

        if (type == 0 || st == 3) {
            if (st == 2)
                e->state14 = 0;
        } else if ((type == 1 || type == 2) && (sub == 3 || sub == 4)) {
            if (st == 2)
                e->state14 = 0;
        } else if (e->flag1C != 0) {
            if (e->start48 != 0) {
                u64 delta = scaleTicks(t, e->scale38);
                e->dur40 = e->len60 - delta;
                fn_800F41E8(e, now);
                e->start48 = now;
                e->state14 = 0;
                if (type == 2) {
                    TrkA* trk;
                    Seq* seq = fn_800ECFA0(self, e, &trk);
                    if (seq == 0) {
                        e->flag0C = 1;
                    } else {
                        seq->refCount++;
                        releaseObj(e->seq18);
                        e->seq18 = seq;
                        seq->state14 = 1;
                    }
                }
            } else {
                TrkA* trk;
                Seq* seq = fn_800ECFA0(self, e, &trk);
                if (seq == 0) {
                    e->len60 = 0;
                    e->blend50 = lbl_801E79C0;
                    e->range54 = lbl_801E79C4;
                    s64 d = (s64)e->info08->dur30;
                    e->v58 = (u64)(d / 3);
                    u64 delta = scaleTicks(t, e->scale38);
                    e->dur40 = 0 - delta;
                    fn_800F41E8(e, now);
                    e->start48 = now;
                    e->state14 = 0;
                    if (st == 2)
                        e->state14 = 0;
                    continue;
                } else {
                    seq->refCount++;
                    releaseObj(e->seq18);
                    e->seq18 = seq;
                    Seq* owner = trk->owner0C;
                    if (owner->count08 > 0) {
                        e->state14 = 2;
                        // Locate the current key: the time since the
                        // sequence start is divided by the sequence
                        // duration, and the remainder picks the interval
                        // in the key list.
                        Info* info = e->info08;
                        s64 dur = info->dur30;
                        s64 rem;
                        u32 whole = fn_80130E4C(
                            seq->time28 - info->a20 - info->b28, dur, &rem);
                        rem += info->b28;
                        TrkB* best = (TrkB*)owner->items10[0];
                        s64 bestKey = best->key08;
                        s64 bestDiff = bestKey - rem;
                        s32 n = owner->count08;
                        // Nearest key at or after the remainder; without
                        // one, the first key of the next round.
                        for (s32 k = 1; k < n; k++) {
                            TrkB* cand = (TrkB*)owner->items10[k];
                            s64 ck = cand->key08;
                            s64 diff = ck - rem;
                            if (diff >= 0 && diff < bestDiff) {
                                bestDiff = diff;
                                best = cand;
                            } else if (ck < bestKey) {
                                bestKey = ck;
                                best = cand;
                            }
                        }
                        u64 q = whole;
                        if (bestDiff < 0)
                            q++;
                        e->t30 = e->info08->a20 + (best->key08 + dur * q);
                        Eval* ev = best->eval10;
                        e->len60 = ev->v18;
                        e->blend50 = ev->f08;
                        e->range54 = ev->f0C - ev->f08;
                        e->v58 = ev->v10;
                    } else {
                        Eval* ev = trk->eval10;
                        e->len60 = ev->v18;
                        e->blend50 = ev->f08;
                        e->range54 = ev->f0C - ev->f08;
                        e->v58 = ev->v10;
                        u64 delta = scaleTicks(t, e->scale38);
                        e->dur40 = e->len60 - delta;
                        fn_800F41E8(e, now);
                        e->start48 = now;
                        e->state14 = 0;
                        if (type == 2)
                            e->seq18->state14 = 1;
                    }
                }
            }

            if (e->state14 == 2) {
                if ((s64)e->seq18->time28 >= (s64)e->t30) {
                    u64 delta = scaleTicks(t, e->scale38);
                    e->dur40 = e->len60 - delta;
                    fn_800F41E8(e, now);
                    e->start48 = now;
                    e->state14 = 0;
                    if (type == 2)
                        e->seq18->state14 = 1;
                }
            }
            if (e->state14 == 0) {
                f32 span = (f32)(s64)e->v58;
                f32 elapsed = (f32)(s64)(now - e->start48);
                f32 ratio = elapsed / span;
                if (ratio > lbl_801E79C4)
                    ratio = lbl_801E79C4;
                f32 value = ratio * e->range54 + e->blend50;
                if (sub == 2) {
                    value = lbl_801E79C4 - value;
                    if (value <= lbl_801E79C0) {
                        e->state14 = 3;
                        releaseObj(e->seq18);
                        e->seq18 = 0;
                    }
                } else if (value >= lbl_801E79C4) {
                    switch (sub) {
                    case 0:
                        e->flag0C = 0;
                        fn_800EE938(self);
                        releaseObj(e->seq18);
                        e->seq18 = 0;
                        break;
                    case 1:
                        if (e->seq18 != 0) {
                            e->flag0C = 0;
                            fn_800EE938(self);
                            e->seq18->state14 = 3;
                            releaseObj(e->seq18);
                            e->seq18 = 0;
                        } else {
                            fn_800ED0F4(self, e);
                        }
                        break;
                    case 5:
                        fn_800ED0F4(self, e);
                        break;
                    }
                }
                e->weight20 = value;
            }
        }
    }

    // Accumulate the blended weight of every active entry.
    for (s32 i = 0; i < count; i++) {
        E2* e = (E2*)list->items[i];
        if (e->flag7C != 0 && e->flag7E == 0) {
            u64 add = (u64)(e->weight20 * (f32)(s64)e->t88);
            e->a90 = e->a80 + add;
        }
    }

    // Advance the clocks.
    for (s32 i = 0; i < list->count; i++) {
        E2* e = (E2*)list->items[i];
        if (e->state14 == 3) {
            fn_800EF240(self, e);
        } else if (e->flag7C != 0) {
            f32 acc = (f32)(s64)e->a90;
            f32 rate = (f32)(s64)e->info08->dur30 / acc;
            u64 delta = scaleTicks(t, e->scale38);
            e->dur40 += delta;
            e->dur40 -= scaleTicks(t, rate);
            e->scale38 = rate;
        } else if (e->parent78 != 0) {
            f32 acc = (f32)(s64)e->parent78->a90;
            f32 rate = (f32)(s64)e->info08->dur30 / acc;
            u64 delta = scaleTicks(t, e->scale38);
            e->dur40 += delta;
            e->dur40 -= scaleTicks(t, rate);
            e->scale38 = rate;
        }
    }
    return count;
}

// Tick the player: fetch the current time from the clock source (vtable slot
// 0x5C), update the entries when it changed, and blend the evaluated tracks.
extern "C" void* fn_800EDCB8(Self* self, void** source) {
    u64 now = ((u64(*)(void**))((Obj*)source)->vtable[0x5C / 4])(source);
    s32 count = ((s32 (*)(Obj*))self->p0C->vtable[0x54 / 4])(self->p0C);
    if (self->valid30 != 0 && self->t28 == now)
        return self->p20;
    if (fn_800ED200(self, now) == 0)
        return self->p20;

    if (self->p18->count == 1) {
        E1* group = 0;
        for (s32 i = 0;; i++) {
            group = ((E1**)self->p10->items)[i];
            if (group->count08 != 0)
                break;
        }
        TrkA* t = ((TrkA**)group->items10)[0];
        Seq* owner = t->owner0C;
        if (owner->flag1C != 0 || owner->state14 == 0) {
            u8* mat = self->p20;
            for (s32 i = 0; i < count; i++) {
                E1* g = ((E1**)self->p10->items)[i];
                if (g->count08 >= 1) {
                    TrkA* tr = ((TrkA**)g->items10)[0];
                    Eval* ev = tr->eval10;
                    if (ev != 0) {
                        if (tr->flag34 == 0) {
                            ((void (*)(Eval*, void*, u64, void*, s32))ev->vtable[0x5C / 4])(
                                ev, &tr->quat14, owner->time28, &tr->id08, 0);
                        } else {
                            ((void (*)(Eval*, void*, void*, u64, void*, s32))ev->vtable[0x64 / 4])(
                                ev, &tr->quat14, &tr->trans24, owner->time28, &tr->id08, 0);
                        }
                        if (tr->mirror38 != -1) {
                            u8* extra = (u8*)tr + tr->mirror38 * 4;
                            tr->quat14.x = -tr->quat14.x;
                            tr->quat14.y = -tr->quat14.y;
                            tr->quat14.z = -tr->quat14.z;
                            *(f32*)(extra + 0x14) = -*(f32*)(extra + 0x14);
                        }
                    }
                    fn_800AB090(&tr->quat14, (M44*)mat);
                    *(f32*)(mat + 0x30) = tr->trans24.x;
                    *(f32*)(mat + 0x34) = tr->trans24.y;
                    *(f32*)(mat + 0x38) = tr->trans24.z;
                }
                mat += 0x40;
            }
        }
        owner->flag1C = 0;
    } else {
        for (s32 i = 0; i < count; i++) {
            E1* g = ((E1**)self->p10->items)[i];
            M44* mat = (M44*)(self->p20 + i * 0x40);
            V4* quatOut = (V4*)(self->p1C + i * 0x10);
            if (g->count08 < 1)
                continue;
            s32 cur = ((s32*)self->p14->items)[i];
            TrkA* t = ((TrkA**)g->items10)[cur];
            Seq* owner = t->owner0C;
            owner->flag1C = 0;
            Eval* ev = t->eval10;
            if (ev != 0 && owner->state14 == 0) {
                if (t->flag34 == 0) {
                    ((void (*)(Eval*, void*, u64))ev->vtable[0x58 / 4])(ev, &t->quat14,
                                                                       owner->time28);
                } else {
                    ((void (*)(Eval*, void*, void*, u64))ev->vtable[0x60 / 4])(
                        ev, &t->quat14, &t->trans24, owner->time28);
                }
                if (t->mirror38 != -1) {
                    u8* extra = (u8*)t + t->mirror38 * 4;
                    t->quat14.x = -t->quat14.x;
                    t->quat14.y = -t->quat14.y;
                    t->quat14.z = -t->quat14.z;
                    *(f32*)(extra + 0x14) = -*(f32*)(extra + 0x14);
                }
            }
            s32 next = cur + 1;
            *quatOut = t->quat14;
            mat->m[12] = t->trans24.x;
            mat->m[13] = t->trans24.y;
            mat->m[14] = t->trans24.z;
            for (; next < g->count08; next++) {
                TrkA* n = ((TrkA**)g->items10)[next];
                Eval* nev = n->eval10;
                Seq* nowner = n->owner0C;
                s32 nstate = nowner->state14;
                if (nev != 0 && (nstate == 0 || (nowner->flag1C != 0 && nstate == 1))) {
                    if (n->flag34 == 0) {
                        ((void (*)(Eval*, void*, u64))nev->vtable[0x58 / 4])(
                            nev, &n->quat14, nowner->time28);
                    } else {
                        ((void (*)(Eval*, void*, void*, u64))nev->vtable[0x60 / 4])(
                            nev, &n->quat14, &n->trans24, nowner->time28);
                    }
                    if (n->mirror38 != -1) {
                        u8* extra = (u8*)n + n->mirror38 * 4;
                        n->quat14.x = -n->quat14.x;
                        n->quat14.y = -n->quat14.y;
                        n->quat14.z = -n->quat14.z;
                        *(f32*)(extra + 0x14) = -*(f32*)(extra + 0x14);
                    }
                }
                if (nstate != 2) {
                    f32 w = nowner->weight20;
                    fn_800AB260(quatOut, quatOut, &n->quat14, w);
                    f32 inv = lbl_801E79C4 - w;
                    mat->m[12] = mat->m[12] * inv + w * n->trans24.x;
                    mat->m[13] = mat->m[13] * inv + w * n->trans24.y;
                    mat->m[14] = mat->m[14] * inv + w * n->trans24.z;
                }
                nowner->flag1C = 0;
            }
            fn_800AB090(quatOut, mat);
        }
    }
    self->t28 = now;
    self->valid30 = 1;
    ((void (*)(Self*, s32))self->vtable[0x5C / 4])(self, 0);
    return self->p20;
}

// Store a flag on the player.
extern "C" void fn_800EE1DC(Self* self, u8 value) {
    self->b31 = value;
}

// Read a 4x4 matrix from the player (vtable 0x50), then split it into a
// quaternion and a translation.
extern "C" s32 fn_800EE1E4(Self* self, V4* outQuat, V3* outTrans, s32 unused, s32 a4,
                          s32 a5) {
    M44 m;
    s32 ret = ((s32 (*)(Self*, M44*, s32, s32))self->vtable[0x50 / 4])(self, &m, a4, a5);
    fn_800AAAA8(outQuat, &m);
    fn_800A6EFC(&m, outTrans);
    return ret;
}

// Same, when only the rotation is wanted.
extern "C" s32 fn_800EE258(Self* self, V4* outQuat) {
    M44 m;
    s32 ret = ((s32 (*)(Self*, M44*))self->vtable[0x50 / 4])(self, &m);
    fn_800AAAA8(outQuat, &m);
    return ret;
}

// Same as fn_800EE1E4 through the 0x54 entry point, with two extra args.
extern "C" s32 fn_800EE2AC(Self* self, V4* outQuat, V3* outTrans, s32 unused, s32 a4,
                          s32 a5, s32 a6, s32 a7) {
    M44 m;
    s32 ret = ((s32 (*)(Self*, M44*, s32, s32, s32, s32))self->vtable[0x54 / 4])(self, &m, a4,
                                                                              a5, a6, a7);
    fn_800AAAA8(outQuat, &m);
    fn_800A6EFC(&m, outTrans);
    return ret;
}
