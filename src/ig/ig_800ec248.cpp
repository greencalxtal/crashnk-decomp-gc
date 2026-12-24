// Engine unit .text 0x800EC248..0x800EC598: track lookup by name and the cached
// skeleton binding of an animation (fn_800EC248..fn_800EC448), then accessors of
// the optional key lists of a transform sequence (+0x08/+0x10, gated by the bits of +0x48).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

#pragma auto_inline off

template <class T>
struct List : public igContainer {
    T* items; // 0x10
};

struct Track : public igObject {
    char* name; // 0x08
};

class Skeleton : public igObject {
public:
    virtual void v50();
    virtual igS32 boneCount();               // vtable +0x54
    virtual void v58();
    virtual const char* boneName(igS32 bone); // vtable +0x5C
};

struct Binding : public igObject { // igAnimationBinding
    Skeleton* skeleton; // 0x08
    igS32* trackIndex;  // 0x0C: track of each bone, -1 for none
    igS32 boundCount;   // 0x10
    igObject* _14;
    igObject* swapBits; // 0x18
};

struct Animation : public igObject {
    igU8 _08[8];
    List<Binding*>* bindings; // 0x10
    List<Track*>* tracks;     // 0x14
};

struct Vec3 {
    float x, y, z;
};

struct Sequence : public igObject {
    List<Vec3>* list08; // 0x08 (flag 1)
    void* _0C;
    List<Vec3>* list10; // 0x10 (flag 8)
    igU8 _14[0x48 - 0x14];
    igU8 flags; // 0x48
};

extern "C" {
int strcmp(const char* a, const char* b);
void fn_8005B9F8(void* list, void* value);
Binding* fn_800EC758(void* pool);
igS32 fn_800EC634(Binding* self, Skeleton* skeleton);
igS32 fn_800EC448(Animation* self, Skeleton* skeleton, Binding** out);
}

extern "C" igS32 fn_800EC248(Animation* self, const char* name) {
    igS32 count = self->tracks->_08;
    for (igS32 i = 0; i < count; i++) {
        if (strcmp(self->tracks->items[i]->name, name) == 0)
            return i;
    }
    return -1;
}

extern "C" igS32 fn_800EC2CC(Animation* self, Skeleton* skeleton, Binding** out) {
    Binding* binding = fn_800EC758(0);
    fn_800EC634(binding, skeleton);
    igS32 bones = skeleton->boneCount();
    igS32 i;
    igS32 bound = 0;
    for (i = 0; i < bones; i++) {
        igS32 track = fn_800EC248(self, skeleton->boneName(i));
        if (track != -1)
            bound++;
        binding->trackIndex[i] = track;
    }
    if (bound != 0) {
        binding->boundCount = bound;
        fn_8005B9F8(self->bindings, binding);
        *out = binding;
    } else {
        *out = 0;
    }
    binding->release();
    return bound;
}

extern "C" igS32 fn_800EC3D4(Animation* self, Skeleton* skeleton, Binding** out) {
    Binding* cached = 0;
    fn_800EC448(self, skeleton, &cached);
    if (cached) {
        *out = cached;
        return cached->boundCount;
    }
    return fn_800EC2CC(self, skeleton, out);
}

extern "C" igS32 fn_800EC448(Animation* self, Skeleton* skeleton, Binding** out) {
    List<Binding*>* list = self->bindings;
    igS32 count = list->_08;
    for (igS32 i = 0; i < count; i++) {
        Binding* binding = list->items[i];
        if (binding->swapBits == 0 && binding->skeleton == skeleton) {
            *out = binding;
            return i;
        }
    }
    *out = 0;
    return -1;
}

extern "C" void fn_800EC4A8(Sequence* self) {
    self->flags = self->flags & 0xF7;
    if (self->list10)
        self->list10->release();
    self->list10 = 0;
}

extern "C" Vec3* fn_800EC50C(Sequence* self, igS32 index) {
    if (self->flags & 8)
        return &self->list10->items[index];
    return 0;
}

extern "C" void fn_800EC534(Sequence* self) {
    self->flags &= ~1;
    if (self->list08)
        self->list08->release();
    self->list08 = 0;
}
