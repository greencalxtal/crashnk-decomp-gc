// ig unit .text 0x8011A394-0x8011A570
// Applies the weighted targets to the combiners of the class that keeps its weights in
// a float list: the targets with a non-zero weight are collected, then handed over.

#include "ig/ig_morph.h"

#pragma auto_inline off

struct Sequence;

struct Combiner : igObject {
    virtual void vf50();
    virtual void setCount(igU32 n);                   /* +0x54 */
    virtual void vf58();
    virtual void setWeight(igU32 slot, igF32 weight); /* +0x5C */
    virtual void vf60();
    virtual void setTarget(igU32 slot, igU32 target); /* +0x64 */
};

struct Combiners {
    igU8 _00[0x10];
    MorphList<Combiner*>* list;
};

struct Blender {
    igU8 _00[0x2C];
    MorphList<igF32>* weights;
    MorphList<igU32>* active;
    Sequence* sequence;
    Combiners* combiners;
};

extern "C" {
void fn_8011B14C(Sequence* self, MorphList<igF32>* out, long long time);
extern const igF32 lbl_801E7C90; /* 5e-7 */
}

/* Magnitude of w: retail clears the sign bit through the first (big-endian) byte. */
static inline igF32 magnitude(igF32 w) {
#ifdef PORT
    return w < 0.0f ? -w : w;
#else
    union {
        igF32 f;
        struct {
            igU8 sign : 1;
            igU8 rest : 7;
        } b;
    } u;
    u.f = w;
    u.b.sign = 0;
    return u.f;
#endif
}

extern "C" void fn_8011A394(Blender* self) {
    self->active->count = 0;
    igU32 count = self->weights->count;
    for (igU32 i = 0; i < count; i++) {
        if (magnitude(self->weights->data[i]) > lbl_801E7C90)
            self->active->append(i);
    }
    igU32 active = self->active->count;
    MorphList<Combiner*>* list = self->combiners->list;
    for (igS32 i = 0; i < list->count; i++) {
        Combiner* combiner = list->data[i];
        combiner->setCount(active);
        for (igU32 k = 0; k < active; k++) {
            igU32 index = self->active->data[k];
            combiner->setWeight(k, self->weights->data[index]);
            combiner->setTarget(k, index);
        }
    }
}

extern "C" void fn_8011A52C(Blender* self, long long time) {
    if (self->sequence != 0)
        fn_8011B14C(self->sequence, self->weights, time);
    fn_8011A394(self);
}
