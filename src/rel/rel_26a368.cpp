// REL unit .text 0x26A368..0x26B18C (Havok physics: island pair update).
//
//   fn_1_26A368  per step: rebuilds the pair lists of the island when it has
//                contacts (fn_1_26AAC4 twice around fn_1_27089C), then keeps
//                the known pairs vB0 that still have a contact in vBC.
//   fn_1_26A4D4  collects the pairs of a body list and records new pairs.
//   fn_1_26A720  pair test of two bodies; reports whether the pair changed.
//   fn_1_26AAC4  walks the pair list v44 and moves pairs between the lists.
//   fn_1_26AFE4  dispatch on the sum of the two entities' sort keys (f14).
//
// Names are local placeholders: only offsets, call targets and constants come
// from retail. Fields not named in havok_island.h are read through at<T>().

#include "rel/havok_island.h"

template <class T>
static inline T& at(void* base, u32 off) {
    return *(T*)((u8*)base + off);
}

extern "C" {
void fn_1_262238(World* w);
void fn_1_27328C(u8* p);
void fn_1_27089C(World* w, Vec<Contact>* c);
u8* fn_1_274680(void* self, u8* pos);  // erases the element at pos, returns pos
void fn_1_263250(void** out, void* map, u32* key);
void fn_1_2623FC(World* w, Vec<Entity*>* v);
u8 fn_1_262B38(World* w, Entity* a, Entity* b);
void fn_1_38298(Vec<Pair>* v, s32 a);

void fn_1_26B338(World* w, Entity* a, Entity* b, Vec<Pair>* pa, Vec<Pair>* pb, Vec<Contact>* c);
void fn_1_26B458(World* w, Entity* a, Entity* b, Vec<Pair>* pa, Vec<Pair>* pb, Vec<Contact>* c);
void fn_1_26B828(World* w, Entity* a, Entity* b, Vec<Pair>* pa, Vec<Pair>* pb, Vec<Contact>* c);
void fn_1_26BC08(World* w, Entity* a, Entity* b, Vec<Pair>* pa, Vec<Pair>* pb, Vec<Contact>* c);
void fn_1_26BF88(World* w, Entity* a, Entity* b, Vec<Pair>* pa, Vec<Pair>* pb, Vec<Contact>* c);
void fn_1_26CD3C(World* w, Entity* a, Entity* b, Vec<Pair>* pa, Vec<Pair>* pb, Vec<Contact>* c);
void fn_1_26D35C(World* w, Entity* a, Entity* b, Vec<Pair>* pa, Vec<Pair>* pb, Vec<Contact>* c);
void fn_1_26D928(World* w, Entity* a, Entity* b, Vec<Pair>* pa, Vec<Pair>* pb, Vec<Contact>* c);
void fn_1_26E9F4(World* w, Entity* a, Entity* b, Vec<Pair>* pa, Vec<Pair>* pb, Vec<Contact>* c);
void fn_1_26F884(World* w, Entity* a, Entity* b, Vec<Pair>* pa, Vec<Pair>* pb, Vec<Contact>* c);
void fn_1_26FB9C(World* w, Entity* a, Entity* b, Vec<Pair>* pa, Vec<Pair>* pb, Vec<Contact>* c);
void fn_1_270020(World* w, Entity* a, Entity* b, Vec<Pair>* pa, Vec<Pair>* pb, Vec<Contact>* c);
void fn_1_27228C(World* w, Entity* a, Entity* b, Vec<Pair>* pa, Vec<Pair>* pb, Vec<Contact>* c);
}

// Narrow-phase handler table: the sum of the two entities' f14 keys picks the
// handler; a few cases choose the argument order by a flag byte at Entity+0x1E4.
extern "C" void fn_1_26AFE4(World* w, Entity* a, Entity* b, Vec<Pair>* pa, Vec<Pair>* pb, Vec<Contact>* c) {
    switch (a->f14 + b->f14) {
    case 0x8:
        fn_1_26B338(w, a, b, pa, pb, c);
        break;
    case 0x14:
        fn_1_26B458(w, a, b, pa, pb, c);
        break;
    case 0x104:
        if (at<u8>(a, 0x1E4) != 0) {
            fn_1_26CD3C(w, b, a, pa, pb, c);
        }
        break;
    case 0x404:
        fn_1_26D928(w, a, b, pa, pb, c);
        break;
    case 0x410:
        fn_1_26BC08(w, a, b, pa, pb, c);
        break;
    case 0x500:
        if (at<u8>(b, 0x1E4) != 0) {
            fn_1_26CD3C(w, a, b, pa, pb, c);
        } else {
            fn_1_26BF88(w, a, b, pa, pb, c);
        }
        break;
    case 0x800:
        fn_1_26B828(w, a, b, pa, pb, c);
        break;
    case 0x1004:
        fn_1_26E9F4(w, a, b, pa, pb, c);
        break;
    case 0x1010:
        fn_1_26F884(w, a, b, pa, pb, c);
        break;
    case 0x1100:
        fn_1_26D35C(w, a, b, pa, pb, c);
        break;
    case 0x1400:
        fn_1_26FB9C(w, a, b, pa, pb, c);
        break;
    case 0x2000:
        fn_1_270020(w, a, b, pa, pb, c);
        break;
    case 0x2004:
    case 0x2010:
    case 0x2100:
    case 0x2400:
    case 0x3000:
    case 0x4000:
        fn_1_27228C(w, a, b, pa, pb, c);
        break;
    default:
        break;
    }
}

// Ordered pair key for the lookup map: hi = first + sign(second), lo = second.
static void pairKey(Entity* first, Entity* second, u32* key) {
    key[0] = (u32)first + (u32)((s32)second >> 31);
    key[1] = (u32)second;
}

// Pair list update for the contacts [from, end) of one pair of v44.
// Runs fn_1_26AFE4 for pair (a, b) and moves the pairs in the lists.
extern "C" void fn_1_26AAC4(World* w, Vec<Pair>* pa, Vec<Contact>* contacts, Vec<Pair>* pb, u32 flagArg) {
    u8 flag = (u8)flagArg;
    Vec<Pair>& v44 = w->v44;
    Pair* end = v44.data + v44.size;
    for (Pair* e = v44.data; e != end; e++) {
        Pair pr = *e;
        u32 savedContacts = contacts->size;
        u32 savedPa = pa->size;
        fn_1_26AFE4(w, pr.a, pr.b, pa, pb, contacts);
        if (flag != 0) {
            if (pa->size != 0) {
                Vec<Pair>& vB0 = w->vB0;
                if (findPair(vB0.data, vB0.data + vB0.size, pr) == vB0.data + vB0.size) {
                    return;
                }
                Vec<Pair>& vBC = at<Vec<Pair> >(w, 0xBC);
                if (findPair(vBC.data, vBC.data + vBC.size, pr) == vBC.data + vBC.size) {
                    vBC.push(pr);
                }
                fn_1_383CC(pa);
            }
            if (contacts->size > savedContacts) {
                Contact* c = contacts->data + savedContacts;
                Contact* cend = contacts->data + contacts->size;
                for (; c != cend; c++) {
                    if (!(at<f32>(c, 0x54) < at<f32>(w, 0x18))) {
                        continue;
                    }
                    Vec<Pair>& vB0 = w->vB0;
                    if (findPair(vB0.data, vB0.data + vB0.size, pr) == vB0.data + vB0.size) {
                        // Retail pushes the last contact's pair and leaves the contact loop.
                        Pair* last = (Pair*)((u8*)(contacts->data + contacts->size - 1) + 8);
                        pa->push(*last);
                        break;
                    }
                    Vec<Pair>& vBC = at<Vec<Pair> >(w, 0xBC);
                    if (findPair(vBC.data, vBC.data + vBC.size, pr) == vBC.data + vBC.size) {
                        vBC.push(pr);
                    }
                }
            }
            if (pa->size != 0) {
                return;
            }
        } else {
            if (pa->size > savedPa) {
                Pair* p = pa->data + savedPa;
                while (p != pa->data + pa->size) {
                    Vec<Pair>& vB0 = w->vB0;
                    if (findPair(vB0.data, vB0.data + vB0.size, *p) == vB0.data + vB0.size) {
                        p++;
                        continue;
                    }
                    Vec<Pair>& vBC = at<Vec<Pair> >(w, 0xBC);
                    vBC.push(*p);
                    // Swap-remove: the last element takes this slot.
                    *p = pa->data[pa->size - 1];
                    pa->size--;
                }
            }
            if (contacts->size > savedContacts) {
                Contact* c = contacts->data + savedContacts;
                Contact* cend = contacts->data + contacts->size;
                for (; c != cend; c++) {
                    if (!(at<f32>(c, 0x54) < at<f32>(w, 0x18))) {
                        continue;
                    }
                    if (findPair(pa->data, pa->data + pa->size, pr) == pa->data + pa->size) {
                        pa->push(pr);
                    }
                }
            }
        }
    }
}

extern "C" void fn_1_26A368(World* w, u32 flag) {
    if (at<u32>(w, 0x20) == 0) {
        return;
    }
    fn_1_383CC(&w->v44);
    fn_1_262238(w);
    fn_1_27328C((u8*)w + 0x1F4);
    fn_1_383CC(&at<Vec<Pair> >(w, 0xBC));
    fn_1_26AAC4(w, &at<Vec<Pair> >(w, 0xEC), &w->vF8, &w->vC8, flag);
    fn_1_383CC(&w->v44);
    fn_1_27089C(w, &w->vF8);
    fn_1_26AAC4(w, &at<Vec<Pair> >(w, 0xEC), &w->vF8, &w->vC8, flag);
    if (at<Vec<Pair> >(w, 0xEC).size != 0) {
        return;
    }
    // Known pairs without a contact in vBC are erased from vB0.
    Pair* it = w->vB0.data;
    while (it != w->vB0.data + w->vB0.size) {
        Vec<Pair>& vBC = at<Vec<Pair> >(w, 0xBC);
        if (findPair(vBC.data, vBC.data + vBC.size, *it) != vBC.data + vBC.size) {
            it++;
        } else {
            it = (Pair*)fn_1_274680(&w->vB0, (u8*)it);
        }
    }
}

// Pair list update for the v44 pairs; body lists are collected per body.
extern "C" void fn_1_26A4D4(World* w, Vec<Body*>* bodies, Vec<Pair>* pa, Vec<Contact>* contacts, Vec<Pair>* pb) {
    if (at<u32>(w, 0x20) == 0) {
        return;
    }
    Vec<Entity*>& v1D0 = at<Vec<Entity*> >(w, 0x1D0);
    Vec<Entity*>& v1DC = at<Vec<Entity*> >(w, 0x1DC);
    fn_1_383CC(&w->v44);
    v1D0.size = 0;
    Body** bend = bodies->data + bodies->size;
    for (Body** bp = bodies->data; bp != bend; bp++) {
        v1DC.size = 0;
        (*bp)->collect(&v1DC);
        Entity** eend = v1DC.data + v1DC.size;
        for (Entity** ep = v1DC.data; ep != eend; ep++) {
            fn_1_23A1C8((Vec<Body*>*)&v1D0, (Body**)(v1D0.data + v1D0.size), 1, (Body* const*)ep);
        }
    }
    fn_1_2623FC(w, &v1D0);
    fn_1_27328C((u8*)w + 0x1F4);
    fn_1_383CC(&at<Vec<Pair> >(w, 0xBC));

    u32 saved = contacts->size;
    Vec<Pair>& v44 = w->v44;
    Pair* end = v44.data + v44.size;
    for (Pair* it = v44.data; it != end; it++) {
        fn_1_26AFE4(w, it->a, it->b, pa, pb, contacts);
        if (contacts->size > saved) {
            Contact* c = contacts->data + saved;
            Contact* cend = contacts->data + contacts->size;
            for (; c != cend; c++) {
                f32 ma = at<f32>(it->a->body, 0x14);
                f32 mb = at<f32>(it->b->body, 0x14);
                f32 m = (ma > mb) ? ma : mb;
                if (!(at<f32>(c, 0x54) < at<f32>(w, 0x18) * m)) {
                    continue;
                }
                Pair key = *it;
                if (findPair(pa->data, pa->data + pa->size, key) == pa->data + pa->size) {
                    pa->push(key);
                }
            }
        }
        saved = contacts->size;
    }
}

// Pair test of two bodies: collects their entities, pairs them through the
// known-pair map and reports whether a pair was added to v44.
extern "C" void fn_1_26A720(World* w, Body* a, Body* b, u8* out, Vec<Contact>* contacts) {
    *out = 0;
    if (at<u32>(w, 0x20) == 0) {
        return;
    }
    fn_1_383CC(&w->v44);
    OwnVec<Entity*> va;
    OwnVec<Entity*> vb;
    a->collect(&va);
    b->collect(&vb);

    bool changed = false;
    Entity** aend = va.data + va.size;
    Entity** bend = vb.data + vb.size;
    for (Entity** ai = va.data; ai != aend; ai++) {
        for (Entity** bi = vb.data; bi != bend; bi++) {
            Entity* x = *ai;
            Entity* y = *bi;
            if (!fn_1_262B38(w, x, y)) {
                continue;
            }
            Entity* first = x;
            Entity* second = y;
            if (x->f14 < y->f14 || (x->f14 == y->f14 && x->f50 < y->f50)) {
                first = y;
                second = x;
            }
            u32 key[2];
            pairKey(first, second, key);
            void* node = 0;
            fn_1_263250(&node, (u8*)w + 0x50, key);
            if (node == (u8*)w + 0x54) {
                Pair p(first, second);
                w->v44.push(p);
                changed = true;
            }
        }
    }
    if (!changed) {
        return;
    }

    fn_1_27328C((u8*)w + 0x1F4);
    fn_1_383CC(&at<Vec<Pair> >(w, 0xBC));
    Vec<Pair> l28 = {0, 0, 0};
    Vec<Pair> l34 = {0, 0, 0};
    u32 saved = contacts->size;
    Pair* pend = w->v44.data + w->v44.size;
    for (Pair* p = w->v44.data; p != pend; p++) {
        fn_1_26AFE4(w, p->a, p->b, &l34, &l28, contacts);
        if (contacts->size > saved) {
            Contact* c = contacts->data + saved;
            Contact* cend = contacts->data + contacts->size;
            for (; c != cend; c++) {
                f32 ma = at<f32>(c->pair.a->body, 0x14);
                f32 mb = at<f32>(c->pair.b->body, 0x14);
                f32 m = (ma > mb) ? ma : mb;
                if (!(at<f32>(c, 0x54) < at<f32>(w, 0x18) * m)) {
                    continue;
                }
                if (findPair(l34.data, l34.data + l34.size, *p) == l34.data + l34.size) {
                    l34.push(*p);
                }
            }
        }
        saved = contacts->size;
    }
    if (l34.size != 0) {
        *out = 1;
    }
    fn_1_38298(&l28, 0);
    fn_1_38298(&l34, 0);
}
