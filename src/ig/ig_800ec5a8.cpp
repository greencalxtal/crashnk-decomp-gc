// Engine unit .text 0x800EC5A8..0x800EC758: accessors of a transform sequence's
// key lists (+0x08/+0x10 gated by the bits of +0x48, 64-bit key times at +0x38),
// then igAnimationBinding's skeleton setter (fn_800EC634) and the mirror axis of
// a bone (fn_800EC6EC).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

template <class T>
struct List : public igContainer {
    T* items; // 0x10
};

struct Vec3 {
    float x, y, z;
};

struct Sequence : public igObject {
    List<Vec3>* list08; // 0x08 (flag 1)
    void* _0C;
    List<Vec3>* list10; // 0x10 (flag 8)
    igU8 _14[0x38 - 0x14];
    List<long long>* times; // 0x38
    igU8 _3C[0x48 - 0x3C];
    igU8 flags; // 0x48
};

class Skeleton : public igObject {
public:
    virtual void v50();
    virtual igS32 boneCount(); // vtable +0x54
};

struct Binding : public igObject { // igAnimationBinding
    Skeleton* skeleton; // 0x08
    igS32* trackIndex;  // 0x0C
    igS32 boundCount;   // 0x10
    igObject* _14;
    List<igU32>* swapBits; // 0x18: two bits per bone
};

extern "C" void* fn_8005A648(void* self, igU32 size);

extern "C" long long fn_800EC5A8(Sequence* self, igS32 index) {
    return self->times->items[index];
}

extern "C" Vec3* fn_800EC5C4(Sequence* self, igS32 index) {
    if (self->flags & 1)
        return &self->list08->items[index];
    return 0;
}

extern "C" igS32 fn_800EC5EC(Sequence* self) {
    if (self->flags & 1)
        return self->list08->_08;
    return 0;
}

extern "C" igS32 fn_800EC60C(Sequence* self) {
    if (self->flags & 8)
        return self->list10->_08;
    return 0;
}

extern "C" igU8 fn_800EC62C(Sequence* self) {
    return self->flags;
}

extern "C" igS32 fn_800EC634(Binding* self, Skeleton* skeleton) {
    igS32 bones = skeleton->boneCount();
    if (bones == 0 || self->skeleton != 0)
        return 0;
    if (skeleton)
        skeleton->addRef();
    if (self->skeleton)
        self->skeleton->release();
    self->skeleton = skeleton;
    self->trackIndex = (igS32*)fn_8005A648(self, bones * 4);
    return 1;
}

static inline igS32 testBit(List<igU32>* bits, igU32 bit) {
    return (bits->items[bit >> 5] & (1 << (bit & 31))) != 0;
}

// Returns 0..2 for the component to negate, -1 for a bone that is not mirrored.
extern "C" igS32 fn_800EC6EC(Binding* self, igU32 bone) {
    List<igU32>* bits = self->swapBits;
    if (bits == 0)
        return -1;
    igU32 axis = 0;
    if (testBit(bits, bone * 2))
        axis |= 1;
    if (testBit(bits, bone * 2 + 1))
        axis |= 2;
    return axis - 1;
}
