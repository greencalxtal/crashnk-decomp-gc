// REL unit .text 0x270648..0x270D5C (Havok physics: waking of touching bodies).
//
//   fn_1_270648  queues a body and records every contact pair that joins it to
//                a body that is not active (v5C and, without repeats, v98).
//   fn_1_27089C  activates the bodies of a contact list, then empties the two
//                body lists and refreshes the world (fn_1_262EAC).
//   fn_1_270A18  activates one body and refreshes the world.
//   fn_1_270A54  activates a body, moves its touching pairs to the entity pair
//                list v44 and recurses into the bodies it touched.

#include "rel/havok_island.h"

extern "C" {
void fn_1_262EAC(World* w, u8 a, u8 b);
void fn_1_2732D8(Vec<Pair>* v, u32 size);  // resize
void fn_1_270A54(World* w, Body* body);
}

static inline void addUnique(Vec<Body*>& v, Body* const& body) {
    Body** e = v.end();
    Body** p = v.begin();
    while (p != e && *p != body) {
        p++;
    }
    if (p == e) {
        fn_1_23A1C8(&v, e, 1, &body);
    }
}

extern "C" void fn_1_270648(World* w, Body* body) {
    addUnique(w->v68, body);
    fn_1_383CC(&w->v98);
    Pair last(0, 0);
    for (Contact *c = w->vF8.begin(), *e = w->vF8.end(); c != e; c++) {
        if (c->pair.same(last)) {
            continue;
        }
        Pair* pe = w->v98.end();
        if (findPair(w->v98.data, pe, c->pair) == pe) {
            Body* a = c->pair.a->body;
            Body* b = c->pair.b->body;
            if (a == body && !b->active()) {
                w->v5C.push(c->pair);
                w->v98.push(c->pair);
                last = c->pair;
            } else if (b == body && !a->active()) {
                w->v5C.push(c->pair);
                w->v98.push(c->pair);
                last = c->pair;
            }
        }
    }
}

extern "C" void fn_1_27089C(World* w, Vec<Contact>* contacts) {
    for (Contact *c = contacts->begin(), *e = contacts->end(); c != e; c++) {
        Body* a = c->pair.a->body;
        Body* b = c->pair.b->body;
        if (!a->active() && !a->fixed()) {
            fn_1_270A54(w, a);
        } else if (!b->active() && !b->fixed()) {
            fn_1_270A54(w, b);
        }
    }
    u8 resting = 0;
    u8 moving = 0;
    for (Body **p = w->v68.begin(), **e = w->v68.end(); p != e; p++) {
        if (!(*p)->active()) {
            resting = 1;
            break;
        }
    }
    Body** e;
    Body** p = w->v74.data;
    for (e = p + w->v74.size; p != e; p++) {
        if ((*p)->active()) {
            moving = 1;
            break;
        }
    }
    w->v68.size = 0;
    w->v74.size = 0;
    fn_1_262EAC(w, moving, resting);
}

extern "C" void fn_1_270A18(World* w, Body* body) {
    fn_1_270A54(w, body);
    fn_1_262EAC(w, 1, 0);
}

extern "C" void fn_1_270A54(World* w, Body* body) {
    body->setActive(1, 0);
    addUnique(w->v74, body);

    OwnVec<Body*> pending;
    Pair* p = w->v5C.begin();
    while (p < w->v5C.end()) {
        if (p->a->body == body || p->b->body == body) {
            OwnVec<Entity*> as;
            OwnVec<Entity*> bs;
            p->a->body->collect(&as);
            p->b->body->collect(&bs);
            for (Entity **i = as.begin(), **ie = as.end(); i != ie; i++) {
                for (Entity **je = bs.end(), **j = bs.begin(); j != je; j++) {
                    Entity* y = *j;
                    Entity* x = *i;
                    if (x->f14 < y->f14 || (x->f14 == y->f14 && x->f50 < y->f50)) {
                        w->v44.push(Pair(y, x));
                    } else {
                        w->v44.push(Pair(x, y));
                    }
                }
            }
            Body* other = p->otherBody(body);
            if (!other->fixed() && !other->active()) {
                pending.push(other);
            }
            *p = w->v5C.end()[-1];
            fn_1_2732D8(&w->v5C, w->v5C.size - 1);
        } else {
            p++;
        }
    }
    for (Body **e = pending.end(), **b = pending.begin(); b != e; b++) {
        fn_1_270A54(w, *b);
    }
}
