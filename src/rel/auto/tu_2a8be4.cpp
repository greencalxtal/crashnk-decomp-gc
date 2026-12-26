// REL unit .text 0x2A8BE4..0x2A9964 (Havok physics: simulation time step).
//
// fn_1_2A8BE4 wakes the simulation when its state word (+0x1C) is 1.
// fn_1_2A8C28 advances the simulation to a target time {whole, fraction}: it
// returns the current time when the target is not ahead, steps the listener
// lists (+0x34 and +0x40) through the sub-step (adding the fractional step to
// the current time with carry into the whole part) when the active flag
// (+0x14) is set, or otherwise just forwards the target to the listeners
// (fn_1_288BC0) and jumps to it.
// fn_1_2A9160 merges the contact graph of the island: it collects the bodies
// of the pending pairs, repeatedly lets fn_1_27B228 build new pairs, drops
// those already known to the world, then removes contacts/pairs that touch a
// collected body and appends the freshly built ones.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail (build/GCNE7D/main_rel/asm/auto/tu_2a8be4.s).
// The call to vt+0x2C in fn_1_2A8C28 passes the address of the rodata 0.5f
// as third argument: retail leaves it in r5 (leftover base register).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

extern "C" {
double floor(double x);
double ceil(double x);
}

// Time = whole part + fraction in [0, 1).
struct Time {
    s32 whole;  // 0x00
    f32 frac;   // 0x04
    Time() {}   // non-POD: returned through a hidden pointer like retail
};

template <class T>
struct Vec {
    u32 cap;   // 0x00
    s32 size;  // 0x04
    T* data;   // 0x08
};

struct Body {
    u8 pad00[0x18];
    u8 flags;  // 0x18: bits 5 and 7 mark bodies that are not collected
};

struct Entity {
    u8 pad00[0x18];
    Body* body;  // 0x18
};

struct Pair {
    Entity* a;
    Entity* b;
};

// 0x80-byte contact record; the field copy in fn_1_2A9160 skips the vptr
// and the tail padding.
struct Contact {
    void** vt;     // 0x00
    s32 f04;       // 0x04
    Entity* a;     // 0x08
    Entity* b;     // 0x0C
    f32 f10[16];   // 0x10..0x4F
    u8 f50;        // 0x50
    u8 pad51[3];
    f32 f54[5];    // 0x54..0x67
    s32 f68;       // 0x68
    s32 f6C;       // 0x6C
    s32 f70;       // 0x70
    u8 pad74[0xC];
};

struct World {
    u8 pad00[0x18];
    f32 f18;       // 0x18
    u8 pad1C[0x98];
    s32 knownCount;  // 0xB4
    Pair* known;     // 0xB8
};

struct Island {
    u8 pad00[0x14];
    World* world;  // 0x14
};

struct Listener;
struct ListenerVt {
    u8 pad00[0x1C];
    void (*fn1C)(Listener*, void* sim, Time* t);  // 0x1C
    u8 pad20[0x1C];
    void (*fn3C)(Listener*, Time* t);  // 0x3C
    void (*fn40)(Listener*);           // 0x40
    u8 pad44[8];
    void (*fn4C)(Listener*, Time* t);  // 0x4C
};
struct Listener {
    ListenerVt* vt;
};

struct Sim;
struct SimVt {
    u8 pad00[0x20];
    f32 (*fn20)(Sim*);                                       // 0x20
    u8 pad24[4];
    u8 (*fn28)(Sim*, s32);                                   // 0x28
    void (*fn2C)(Sim*, World*, const f32*, f32 dt);          // 0x2C
};

struct Sim {
    SimVt* vt;          // 0x00
    u8 pad04[0x10];
    u8 active;          // 0x14
    u8 pad15[0x1F];
    s32 aCount;         // 0x34
    Listener** aList;   // 0x38
    u8 pad3C[4];
    s32 bCount;         // 0x40
    Listener** bList;   // 0x44
    u8 pad48[0x10];
    Time cur;           // 0x58
    u8 inStep;          // 0x60
    u8 pad61[0xF];
    Island* island;     // 0x70
    u32 f74;            // 0x74
    u32 f78;            // 0x78

    Time after(f32 dt) {
        Time t;
        t.whole = cur.whole;
        f32 fr = cur.frac + dt;
        if ((f32)__fabs(fr) >= 1.0f) {
            f32 w;
            if (fr > 0.0f) {
                w = (f32)floor(fr);
            } else {
                w = (f32)ceil(fr);
            }
            fr -= w;
            t.whole += (s32)w;
        }
        t.frac = fr;
        return t;
    }
};

extern "C" {
extern f32 lbl_1_rodata_1C088;
void fn_1_2AA8F0(void*, void*, void*);
void fn_1_29408C(void* self, s32 a);
void fn_1_288BC0(Listener* l, Time* t);
void fn_1_270E34(World* w);
void fn_1_270EF8(World* w, u32 a);
void fn_1_271294(World* w, u32 a);
#ifdef PORT  // PowerPC passes a struct by address
Time fn_1_2AB314(Sim* self, const Time& t);
#else
Time fn_1_2AB314(Sim* self, Time t);
#endif
void fn_1_2A9160(Sim* self);
void fn_1_2A9964(Sim* self, Pair* p);

Vec<Pair>* fn_1_27B30C(Island* i);
Vec<Contact>* fn_1_27B300(Island* i);
Vec<Pair>* fn_1_27B318(Island* i);
void fn_1_278570(Vec<Body*>* out, Vec<Body*>* in);
void fn_1_2A9E20(Vec<Contact>* v, s32 a);
void fn_1_2732D8(Vec<Pair>* v, s32 a);
void fn_1_27B228(Island* i, Vec<Body*>* bodies, Vec<Pair>* outPairs,
                 Vec<Contact>* outContacts, Vec<Pair>* outKnown);
void fn_1_253D54(Vec<Pair>* dst, Pair* b, Pair* e, u8* x);
void fn_1_27089C(World* w, Vec<Contact>* c);
void fn_1_274AA0(Vec<Contact>* v, Contact* pos, s32 n, Contact* value);
void fn_1_2632EC(Vec<Pair>* v, Pair* pos, s32 n, Pair* value);
void fn_1_23A1C8(void* v, void* pos, s32 n, void* value);
void fn_1_38298(Vec<Pair>* v, s32 a);
void fn_1_38238(Vec<Contact>* v, s32 a);
void fn_1_236D24(void* p);
}

extern "C" void fn_1_2A8BE4(void* mgr, Sim* self, void* arg) {
    if (*(s32*)((char*)self + 0x1C) == 1) {
        fn_1_2AA8F0(mgr, self, arg);
        fn_1_29408C(self, 1);
    }
}

// Returns the time reached (hidden result pointer in r3, this in r4).
#ifdef PORT  // PowerPC passes a struct by address
extern "C" Time fn_1_2A8C28(Sim* self, const Time& target) {
#else
extern "C" Time fn_1_2A8C28(Sim* self, Time target) {
#endif
    if (self->island == 0)
        return fn_1_2AB314(self, target);

    // cur >= target
    if (self->cur.whole > target.whole ||
        (self->cur.whole == target.whole && self->cur.frac >= target.frac)) {
        return self->cur;
    }

    if (self->active != 0) {
        f32 dt = (f32)(target.whole - self->cur.whole) + (target.frac - self->cur.frac);
        World* w = self->island->world;
        w->f18 = lbl_1_rodata_1C088 * self->vt->fn20(self);
        self->vt->fn2C(self, w, &lbl_1_rodata_1C088, dt);
        self->inStep = 1;
        for (Listener** l = self->aList, **e = self->aList + self->aCount; l != e; l++) {
            Time t = self->after(dt);
            (*l)->vt->fn3C(*l, &t);
        }
        self->inStep = 0;
        for (Listener** l = self->bList, **e = self->bList + self->bCount; l != e; l++) {
            Time t = self->after(dt);
            (*l)->vt->fn1C(*l, self, &t);
        }
        for (Listener** l = self->aList, **e = self->aList + self->aCount; l != e; l++)
            (*l)->vt->fn40(*l);
        if (self->island != 0)
            fn_1_270E34(self->island->world);
        if (self->vt->fn28(self, 0) != 0)
            fn_1_2A9160(self);
        for (Listener** l = self->aList, **e = self->aList + self->aCount; l != e; l++) {
            Time t = self->after(dt);
            (*l)->vt->fn4C(*l, &t);
        }
        if (self->island != 0) {
            if (self->f78 != 0)
                fn_1_270EF8(self->island->world, self->f78);
            if (self->f74 != 0)
                fn_1_271294(self->island->world, self->f74);
        }
        self->cur = self->after(dt);
    } else {
        for (Listener** l = self->aList, **e = self->aList + self->aCount; l != e; l++) {
            Time t = target;
            fn_1_288BC0(*l, &t);
        }
        self->cur = target;
    }
    self->island->world->f18 = 0.0f;
    return self->cur;
}

// Adds the body of `e` to `set` unless it is flagged or already present.
static inline void addBody(Vec<Body*>* set, Entity* e) {
    Body* b = e->body;
    if ((b->flags & 0xA0) == 0) {
        Body** p = set->data;
        Body** end = p + set->size;
        while (p != end && *p != b)
            p++;
        if (p == end)
            fn_1_23A1C8(set, end, 1, &b);
    }
}

static inline bool hasBody(Vec<Body*>* set, Body* b) {
    Body** p = set->data;
    Body** end = p + set->size;
    while (p != end && *p != b)
        p++;
    return p != end;
}

extern "C" void fn_1_2A9160(Sim* self) {
    Vec<Pair>* pairs = fn_1_27B30C(self->island);
    Vec<Body*> bodies = {0, 0, 0};
    for (Pair* p = pairs->data, *e = p + pairs->size; p != e; p++) {
        addBody(&bodies, p->a);
        addBody(&bodies, p->b);
    }
    Vec<Body*> grown;
    fn_1_278570(&grown, &bodies);
    Vec<Contact> contacts = {0, 0, 0};
    Vec<Pair> known = {0, 0, 0};
    s32 rounds = 0;
    while (pairs->size != 0) {
        rounds++;
        for (Pair* p = pairs->data, *e = p + pairs->size; p != e; p++)
            fn_1_2A9964(self, p);
        Vec<Pair> fresh = {0, 0, 0};
        fn_1_2A9E20(&contacts, 0);
        fn_1_2732D8(&known, 0);
        fn_1_27B228(self->island, &bodies, &fresh, &contacts, &known);
        World* w = self->island->world;
        // drop the new pairs the world already knows (either order)
        for (Pair* f = fresh.data; f != fresh.data + fresh.size;) {
            Pair* k = w->known;
            Pair* ke = k + w->knownCount;
            for (; k != ke; k++) {
                bool same = (k->a == f->a && k->b == f->b) ||
                            (k->b == f->a && k->a == f->b);
                if (same)
                    break;
            }
            if (k != ke) {
                Pair* last = fresh.data + fresh.size;
                *f = last[-1];
                fresh.size--;
            } else {
                f++;
            }
        }
        if (fresh.size != 0) {
            if (pairs != &fresh) {
                u8 unused;  // retail passes an uninitialised stack byte
                fn_1_253D54(pairs, fresh.data, fresh.data + fresh.size, &unused);
            }
            bodies.size = 0;
            for (Pair* p = pairs->data, *e = p + pairs->size; p != e; p++) {
                addBody(&bodies, p->a);
                addBody(&bodies, p->b);
            }
            for (Body** b = bodies.data, **e = b + bodies.size; b != e; b++) {
                if (!hasBody(&grown, *b))
                    fn_1_23A1C8(&grown, grown.data + grown.size, 1, b);
            }
        } else {
            fn_1_2732D8(pairs, 0);
        }
        fn_1_38298(&fresh, 0);
    }
    if (rounds > 1) {
        fn_1_2A9E20(&contacts, 0);
        fn_1_27B228(self->island, &grown, pairs, &contacts, &known);
    }

    // contacts of the island that touch a collected body are replaced
    Vec<Contact>* ic = fn_1_27B300(self->island);
    for (Contact* c = ic->data; c != ic->data + ic->size;) {
        if (hasBody(&grown, c->a->body) || hasBody(&grown, c->b->body)) {
            Contact* last = c + ic->size;
            c->f04 = last[-1].f04;
            c->a = last[-1].a;
            c->b = last[-1].b;
            c->f10[0] = last[-1].f10[0];
            c->f10[1] = last[-1].f10[1];
            c->f10[2] = last[-1].f10[2];
            c->f10[3] = last[-1].f10[3];
            c->f10[4] = last[-1].f10[4];
            c->f10[5] = last[-1].f10[5];
            c->f10[6] = last[-1].f10[6];
            c->f10[7] = last[-1].f10[7];
            c->f10[8] = last[-1].f10[8];
            c->f10[9] = last[-1].f10[9];
            c->f10[10] = last[-1].f10[10];
            c->f10[11] = last[-1].f10[11];
            c->f10[12] = last[-1].f10[12];
            c->f10[13] = last[-1].f10[13];
            c->f10[14] = last[-1].f10[14];
            c->f10[15] = last[-1].f10[15];
            c->f50 = last[-1].f50;
            c->f54[0] = last[-1].f54[0];
            c->f54[1] = last[-1].f54[1];
            c->f54[2] = last[-1].f54[2];
            c->f54[3] = last[-1].f54[3];
            c->f54[4] = last[-1].f54[4];
            c->f68 = last[-1].f68;
            c->f6C = last[-1].f6C;
            c->f70 = last[-1].f70;
            ic->size--;
            Contact* gone = ic->data + ic->size;
            ((void (*)(Contact*, s32))gone->vt[2])(gone, -1);
        } else {
            c++;
        }
    }
    fn_1_27089C(self->island->world, &contacts);
    for (Contact* c = contacts.data, *e = c + contacts.size; c != e; c++)
        fn_1_274AA0(ic, ic->data + ic->size, 1, c);

    Vec<Pair>* ip = fn_1_27B318(self->island);
    for (Pair* p = ip->data; p != ip->data + ip->size;) {
        if (hasBody(&grown, p->a->body) || hasBody(&grown, p->b->body)) {
            Pair* last = ip->data + ip->size;
            p->a = last[-1].a;
            p->b = last[-1].b;
            ip->size--;
        } else {
            p++;
        }
    }
    for (Pair* k = known.data, *e = k + known.size; k != e; k++)
        fn_1_2632EC(ip, ip->data + ip->size, 1, k);

    fn_1_38298(&known, 0);
    fn_1_38238(&contacts, 0);
    if (grown.data != 0)
        fn_1_236D24(grown.data);
    if (bodies.data != 0)
        fn_1_236D24(bodies.data);
}
