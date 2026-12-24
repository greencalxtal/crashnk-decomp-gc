// Engine unit .text 0x800EE354..0x800EF240: the animation combiner's set-up and
// playback-entry insertion. Per bone it keeps a list of tracks sorted by priority
// (+0x10) and the index of the topmost opaque track (+0x14); playback entries are
// at +0x18. Tracks and entries come from the pools lbl_8023E60C and lbl_8023E61C.
// Layouts as in igA_800ECE48.cpp and ig_800ef240.cpp.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

#pragma auto_inline off

struct Vec3 {
    float x, y, z;

    void set(float nx, float ny, float nz) {
        x = nx;
        y = ny;
        z = nz;
    }
    void set(const Vec3& v) { set(v.x, v.y, v.z); }
};
struct Quat {
    float x, y, z, w;
};
struct Matrix44 {
    float m[4][4];
};

template <class T>
struct List : public igContainer {
    T* items; // 0x10

    void set(igS32 index, T value) {
        if (_08 != 0 && index >= 0 && index < _08)
            items[index] = value;
    }
};

// Pool of recycled instances: `used` of the `_08` items are handed out.
template <class T>
struct Pool : public igContainer {
    T** items;  // 0x10
    igS32 used; // 0x14
};

class Skeleton : public igObject {
public:
    virtual void v50();
    virtual igS32 boneCount();  // vtable +0x54
    virtual igS32 jointCount(); // vtable +0x58
    igU32 _08;
    Vec3* translations; // 0x0C
};

struct BitSet : public igObject {
    igU8 _08[8];
    igU32* words; // 0x10

    bool test(igU32 bit) { return (words[bit >> 5] & (1 << (bit & 31))) != 0; }
};

struct AnimTrack : public igObject {
    char* name;       // 0x08
    igObject* source; // 0x0C: key evaluator, null for a constant track
    Quat rotation;    // 0x10
    Vec3 translation; // 0x20
};

struct Animation : public igObject {
    igU8 _08[0xC];
    List<AnimTrack*>* tracks; // 0x14
    igU8 _18[0x20];
    BitSet* ownTranslation; // 0x38

    bool hasOwnTranslation(igS32 track) { return ownTranslation ? ownTranslation->test(track) : false; }
};

struct Binding : public igObject { // igAnimationBinding
    Skeleton* skeleton; // 0x08
    igS32* trackIndex;  // 0x0C
};

struct Entry : public igObject { // playback entry
    Animation* animation; // 0x08
    igS32 mode0C;         // 0x0C: 0 = opaque
    igS32 _10;
    igS32 _14;
    igU32 _18;
    igU8 flag1C; // 0x1C
    igU8 _1D[0x48 - 0x1D];
    long long start48; // 0x48
    igU8 _50[0x78 - 0x50];
    Entry* parent78; // 0x78
};

struct Track : public igObject { // one entry's contribution to one bone
    igS32 id08;
    Entry* owner;       // 0x0C
    igObject* source;   // 0x10
    Quat rotation;      // 0x14
    Vec3 translation;   // 0x24
    igS32 priority;     // 0x30
    igU8 ownTranslation; // 0x34
    igS32 mirrorAxis;   // 0x38
};

typedef List<Track*> Group;

struct Combiner : public igObject {
    igU8 _08[4];
    Skeleton* skeleton;    // 0x0C
    List<Group*>* groups;  // 0x10
    List<igS32>* bases;    // 0x14
    List<Entry*>* entries; // 0x18
    void* _1C;
    Matrix44* matrices; // 0x20
    igU8 _24[0xC];
    igU8 valid30; // 0x30
    igU8 _31[3];
    void* boneMatrices;  // 0x34
    void* jointMatrices; // 0x38

    void setBase(igS32 bone, igS32 index) {
        bases->set(bone, index);
        valid30 = 0;
    }
};

class TransformSource : public igObject {
public:
    virtual void v50();
    virtual igS32 getMatrix(Matrix44* out); // vtable +0x54
};

class Clock : public igObject {
public:
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual long long getTime(); // vtable +0x5C
};

struct TimeSource : public igObject {
    igU8 _08[8];
    long long time; // 0x10
    igU8 hasTime;   // 0x18
};

extern "C" {
extern Pool<Track>* lbl_8023E60C;
extern Pool<Entry>* lbl_8023E61C;
extern void* lbl_8023E678;
extern void* lbl_8023E67C;
extern void* lbl_8023E68C;
extern void* lbl_8023E690;
extern void* lbl_802334E4;
extern Clock* lbl_80233CF8;

void fn_800282F4(void* list, igS32 count, igS32 elementSize);
void fn_800286D8(void* list, igS32 index, igS32 count, void* values);
void fn_800288A4(void* list, igS32 index);
igResult fn_80053480(void* field, void* object, igS32 count, void* pool);
void fn_80058A64(void* self);
void fn_8005A814(void* self, void* block);
void* fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, void* value);
void fn_800AAAA8(Quat* out, const Matrix44* m);
void fn_8012E2EC(void* pool, void* create);
void fn_8012E3F0(void* pool, void* object);
igS32 fn_800EC3D4(Animation* self, Skeleton* skeleton, Binding** out);
igS32 fn_800EC6EC(Binding* self, igU32 bone);
Group* fn_800EFCA8(void* pool);
void fn_800EF87C();
void fn_800F4324();
void fn_800EE7B0(Combiner* self, Track* track, igS32 bone);
igS32 fn_800EEB1C(Combiner* self, Animation* animation, igS32 mode, igS32 a10, igS32 a14, igS32* priorities,
                  igU8 perTrack, Binding* binding);
}

// Reference assignment as the engine inlines it: take the new one, drop the old one.
template <class T>
static inline void assignRef(T*& slot, T* value) {
    if (value)
        value->addRef();
    if (slot)
        slot->release();
    slot = value;
}

template <class T>
static inline void clearRef(T*& slot) {
    if (slot)
        slot->release();
    slot = 0;
}

template <class T>
static inline T* take(Pool<T>* pool, void (*create)()) {
    if (pool->used >= pool->_08)
        fn_8012E2EC(pool, (void*)create);
    igS32 index = pool->used;
    pool->used = index + 1;
    return pool->items[index];
}

template <class T>
static inline void removeAt(List<T*>* list, igS32 index) {
    if (list->items[index])
        list->items[index]->release();
    fn_800288A4(list, index);
    list->items[list->_08] = 0;
}

extern "C" igS32 fn_800EE354(TransformSource* self, Quat* out) {
    Matrix44 m;
    igS32 result = self->getMatrix(&m);
    fn_800AAAA8(out, &m);
    return result;
}

extern "C" long long fn_800EE3A8(TimeSource* self) {
    if (self->hasTime)
        return self->time;
    return lbl_80233CF8->getTime();
}

extern "C" void fn_800EE400(Combiner* self, Skeleton* skeleton) {
    assignRef(self->skeleton, skeleton);
    igS32 bones = skeleton->boneCount();
    igS32 joints = skeleton->jointCount();
    Group* group;
    igS32 i;
    for (i = 0; i < bones; i++) {
        group = fn_800EFCA8(fn_8005A8B4(self));
        fn_8005B9F8(self->groups, group);
        group->release();
    }
    List<igS32>* bases = self->bases;
    if (bones >= 0) {
        if (bones <= bases->_0C)
            bases->_08 = bones;
        else
            fn_800282F4(bases, bones, 4);
    }
    fn_80053480(lbl_8023E67C, self, bones, lbl_802334E4);
    fn_80053480(lbl_8023E678, self, bones, lbl_802334E4);
    Matrix44* m = self->matrices;
    for (i = 0; i < bones; i++, m++) {
        m->m[0][3] = 0.0f;
        m->m[1][3] = 0.0f;
        m->m[2][3] = 0.0f;
        m->m[3][3] = 1.0f;
    }
    if (self->boneMatrices) {
        fn_8005A814(self, self->boneMatrices);
        self->boneMatrices = 0;
    }
    if (self->jointMatrices) {
        fn_8005A814(self, self->jointMatrices);
        self->jointMatrices = 0;
    }
    fn_80053480(lbl_8023E68C, self, bones, lbl_802334E4);
    if (joints != 0)
        fn_80053480(lbl_8023E690, self, joints, lbl_802334E4);
}

extern "C" void fn_800EE62C(Combiner* self) {
    fn_80058A64(self);
    igS32 count = self->skeleton->boneCount();
    Group* group;
    Track* track;
    igS32 i, j;
    for (i = 0; i < count; i++) {
        group = self->groups->items[i];
        for (j = 0; j < group->_08; j++) {
            track = group->items[j];
            if (track->source && !track->ownTranslation)
                track->translation.set(self->skeleton->translations[i]);
        }
    }
    if (self->skeleton) {
        igS32 bones = self->skeleton->boneCount();
        igS32 joints = self->skeleton->jointCount();
        if (bones != 0) {
            if (self->boneMatrices == 0)
                fn_80053480(lbl_8023E68C, self, bones, lbl_802334E4);
            if (joints != 0 && self->jointMatrices == 0)
                fn_80053480(lbl_8023E690, self, joints, lbl_802334E4);
        }
    }
}

// Inserts a track in its bone's list, after the tracks of the same priority.
extern "C" void fn_800EE7B0(Combiner* self, Track* track, igS32 bone) {
    Group* group = self->groups->items[bone];
    igS32 count = group->_08;
    if (count == 0) {
        fn_8005B9F8(group, track);
        self->setBase(bone, 0);
        return;
    }
    igS32 at = 0;
    igS32 priority = track->priority;
    Track** items = group->items;
    do {
        if (items[at]->priority > priority)
            break;
        at++;
    } while (at != count);
    if (at == count) {
        fn_8005B9F8(group, track);
    } else {
        Track* ref = track; // the list takes over this reference
        if (ref)
            ref->addRef();
        fn_800286D8(group, at, 1, &ref);
        igS32 base = self->bases->items[bone];
        if (at <= base) {
            self->setBase(bone, base + 1);
        }
    }
    if (track->owner->mode0C == 0 && at > self->bases->items[bone]) {
        self->setBase(bone, at);
    }
}

extern "C" void fn_800EE938(Combiner* self) {
    igS32 count = self->groups->_08;
    Group* group;
    igS32 i, j;
    igU8 found;
    for (i = 0; i < count; i++) {
        group = self->groups->items[i];
        found = 0;
        for (j = group->_08 - 1; j > 0; j--) {
            if (group->items[j]->owner->mode0C == 0) {
                self->setBase(i, j);
                found = 1;
                break;
            }
        }
        if (!found) {
            self->setBase(i, 0);
        }
    }
}

// Detaches `entry` from the entries below it that name it as their parent.
extern "C" igS32 fn_800EEA1C(Combiner* self, Entry* entry) {
    igS32 bones = self->skeleton->boneCount();
    igS32 i, j;
    igU8 found;
    for (i = 0; i < bones; i++) {
        Group* group = self->groups->items[i];
        igS32 count = group->_08;
        if (count >= 1) {
            found = 0;
            for (j = count - 1; j >= 0; j--) {
                Entry* owner = group->items[j]->owner;
                if (owner == entry)
                    found = 1;
                else if (found && owner->parent78 == entry)
                    clearRef(owner->parent78);
            }
        }
    }
    return 1;
}

extern "C" igS32 fn_800EEB1C(Combiner* self, Animation* animation, igS32 mode, igS32 a10, igS32 a14,
                             igS32* priorities, igU8 perTrack, Binding* binding) {
    self->valid30 = 0;
    igS32 next = 0;
    igS32 bones = self->skeleton->boneCount();
    if (self->entries->_08 == 0)
        mode = 0;
    Entry* entry = take(lbl_8023E61C, fn_800F4324);
    assignRef(entry->animation, animation);
    entry->mode0C = mode;
    entry->_10 = a10;
    entry->_14 = a14;
    entry->flag1C = 1;
    entry->start48 = 0;
    fn_8005B9F8(self->entries, entry);
    for (igS32 i = 0; i < bones; i++) {
        igS32 index = binding->trackIndex[i];
        AnimTrack* source = index != -1 ? animation->tracks->items[index] : 0;
        if (source == 0)
            continue;
        Track* track = take(lbl_8023E60C, fn_800EF87C);
        igObject* evaluator = source->source;
        if (evaluator) {
            bool own = animation->hasOwnTranslation(binding->trackIndex[i]);
            igS32 priority = priorities[next];
            assignRef(track->owner, entry);
            assignRef(track->source, evaluator);
            track->priority = priority;
            track->ownTranslation = own;
            igS32 axis = fn_800EC6EC(binding, i);
            if (axis != -1)
                track->mirrorAxis = axis;
            if (!own)
                track->translation.set(self->skeleton->translations[i]);
        } else {
            Quat* authored = &source->rotation;
            Quat* rotation = authored;
            Quat mirrored;
            igS32 bit = binding->trackIndex[i];
            Vec3* translation = animation->hasOwnTranslation(bit) ? &animation->tracks->items[bit]->translation
                                                                  : &self->skeleton->translations[i];
            igS32 axis = fn_800EC6EC(binding, i);
            if (axis != -1) {
                mirrored = *authored;
                mirrored.x = -mirrored.x;
                mirrored.y = -mirrored.y;
                mirrored.z = -mirrored.z;
                (&mirrored.x)[axis] = -(&mirrored.x)[axis];
                rotation = &mirrored;
            }
            igS32 priority = priorities[next];
            assignRef(track->owner, entry);
            track->rotation = *rotation;
            track->translation = *translation;
            track->priority = priority;
        }
        if (perTrack)
            next++;
        fn_800EE7B0(self, track, i);
    }
    return 1;
}

extern "C" igS32 fn_800EEF78(Combiner* self, Animation* animation, igS32 mode, igS32 a10, igS32 a14,
                             igS32* priorities, igU8 perTrack) {
    Binding* binding;
    fn_800EC3D4(animation, self->skeleton, &binding);
    if (binding)
        return fn_800EEB1C(self, animation, mode, a10, a14, priorities, perTrack, binding);
    return 0;
}

// Drops every playback entry and returns all tracks to their pool.
extern "C" igS32 fn_800EF004(Combiner* self) {
    List<Entry*>* entries = self->entries;
    igS32 total = entries->_08;
    igS32 bones = self->skeleton->boneCount();
    if (total == 0)
        return 0;
    self->valid30 = 0;
    igS32 count = entries->_08;
    for (igS32 i = 0; i < count; i++) {
        fn_8012E3F0(lbl_8023E61C, entries->items[0]);
        removeAt(entries, 0);
    }
    Group* group;
    igS32 tracks;
    Track* track;
    igS32 j, i;
    for (i = 0; i < bones; i++) {
        group = self->groups->items[i];
        tracks = group->_08;
        for (j = 0; j < tracks; j++) {
            track = group->items[0];
            clearRef(track->owner);
            clearRef(track->source);
            track->rotation.x = 0.0f;
            track->rotation.y = 0.0f;
            track->rotation.z = 0.0f;
            track->rotation.w = 0.0f;
            track->translation.x = 0.0f;
            track->translation.y = 0.0f;
            track->translation.z = 0.0f;
            track->priority = 0;
            track->ownTranslation = 0;
            track->id08 = 1;
            track->mirrorAxis = -1;
            fn_8012E3F0(lbl_8023E60C, track);
            removeAt(group, 0);
        }
    }
    return 1;
}
