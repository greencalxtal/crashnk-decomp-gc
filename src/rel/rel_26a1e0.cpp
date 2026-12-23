// REL unit .text 0x26A1E0..0x26A2F4 (Havok physics: pair notifications).
//
//   fn_1_26A1E0  walks the pair list at World+0xEC: each pair is added to the
//                known pairs (fn_1_270D60) and, when a listener is given, is
//                reported to it as a PairEvent built on the stack.

#include "rel/havok_island.h"

extern "C" {
extern const s32 lbl_1_rodata_1B400;  // 1: kind of the base event
extern const s32 lbl_1_rodata_1B408;  // 3: kind of the pair event
void fn_1_270D60(World* w, Pair* pair);
}

// Same class chain as the pair event in rel_270d60.cpp, kept local to this
// unit: the stack object's vtable stores are the retail ones.
struct PairNotifyKind : Event {
    s32 kind;  // 0x08

    PairNotifyKind(s32 k) {
        vt = lbl_1_data_3CFC;
        kind = k;
    }
    ~PairNotifyKind() { vt = lbl_1_data_3CFC; }
};

struct PairNotify : PairNotifyKind {
    Pair pair;  // 0x0C

    PairNotify(Entity* a, Entity* b) : PairNotifyKind(lbl_1_rodata_1B400) {
        vt = lbl_1_data_36244;
        kind = lbl_1_rodata_1B408;
        pair.a = a;
        pair.b = b;
    }
    ~PairNotify() { vt = lbl_1_data_36244; }
};

// Listener: notify is the second virtual (vtable 0x0C).
struct PairListener {
    virtual void v08();
    virtual void notify(PairNotifyKind* ev);  // 0x0C
};

extern "C" void fn_1_26A1E0(World* w, PairListener* listener) {
    Vec<Pair>* list = (Vec<Pair>*)w->padEC;  // Vec at 0xEC: cap, size, data
    Pair* end = list->data + list->size;
    for (Pair* it = list->data; it != end; it++) {
        Pair copy = *it;
        fn_1_270D60(w, &copy);
        if (listener != 0) {
            PairNotify ev(it->a, it->b);
            listener->notify(&ev);
        }
    }
}
