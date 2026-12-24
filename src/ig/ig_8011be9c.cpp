// Engine unit .text 0x8011BE9C..0x8011CCB4: two enum getters, the progressive
// mesh level-of-detail update (fn_8011BF54), the blend mode setup (fn_8011C284),
// the render list builder (fn_8011C3FC) and three list accessors.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

// retail keeps the calls between the functions of this unit
#pragma auto_inline off

/* Calls the virtual at byte offset `off` of obj's vtable. */
#define VSLOT(obj, off) (*(void**)((char*)*(void**)(obj) + (off)))

struct PtrList {
    igU8 _00[8];
    igS32 count;
    igS32 cap;
    void** data;
};

struct BitSet {
    igU8 _00[8];
    igS32 words;
    igS32 cap;
    igU32* data;
};

struct IndexArray {
    igU8 _00[0xC];
    igU16* data;
};

struct U16List {
    igU8 _00[0x10];
    igU16* data;
};

struct LodData {
    igU8 _00[0xC];
    IndexArray* source;  /* +0x0C full index list */
    U16List* remap;      /* +0x10 vertex -> coarser vertex */
    U16List* limits;     /* +0x14 vertex limit per triangle count */
    igU32 minTris;       /* +0x18 */
    igU32 maxTris;       /* +0x1C */
    igU16 vertexCount;   /* +0x20 */
};

struct Lod {
    igU8 _00[0x20];
    PtrList* nodes;
    igU8 _24[8];
    LodData* data;       /* +0x2C */
    void* indexBuffer;   /* +0x30 */
    igU8 _34[4];
    BitSet* dirty;       /* +0x38 */
    igU32 curTris;       /* +0x3C */
    igU32 newTris;       /* +0x40 */
    igU16 curLimit;      /* +0x44 */
    igU16 newLimit;      /* +0x46 */
};

struct Attr {
    igU8 _00[0xC];
    igS32 mode;          /* +0x0C */
    igS32 _10;
};

struct Scene {
    igU8 _00[0x20];
    PtrList* passes;     /* +0x20 list of lists, [pass][2] holds the texture */
    igU8 _24[0x18];
    igU16 perPass;       /* +0x3C */
    igU16 passCount;     /* +0x3E */
    igU8 built;          /* +0x40 */
    igU8 _41[3];
    PtrList* groups;     /* +0x44 list of render lists */
};

struct NodeList {
    igU8 _00[0x10];
    PtrList* list;
};

extern "C" {
extern void* lbl_80240A40;
extern void* lbl_80240A48;
extern char lbl_80219C68[];
extern char lbl_80219CC8[];
void* fn_80054328(void* a, void* b, void* c, int n);
void* memcpy(void*, const void*, unsigned long);
void fn_800FA014(void* bits);
void fn_800282F4(void* vec, igS32 n, igS32 elem);
void* fn_8005A8B4(void* self);
void* fn_8008829C(void* pool);
void* fn_80089144(void* pool);
void* fn_80089F80(void* pool);
void* fn_80086BA8(void* pool);
void* fn_800994A4(void* pool);
void* fn_8009768C(void* self, igS32 index);
void* fn_80125274(void* self, igS32 i, igS32 j);
void fn_8005B9F8(void* list, void* value);
void fn_8005BA54(void* list, void* value);
void fn_8005BAB8(void* list, igS32 newCount);
}

extern "C" void* fn_8011BE9C() {
    char* base = lbl_80219C68;
    if (lbl_80240A40 == 0)
        lbl_80240A40 = fn_80054328(base + 0x54, base + 0x2C, base + 0x40, 5);
    return lbl_80240A40;
}

extern "C" void* fn_8011BEF8() {
    char* base = lbl_80219CC8;
    if (lbl_80240A48 == 0)
        lbl_80240A48 = fn_80054328(base + 0x30, base + 0x18, base + 0x24, 3);
    return lbl_80240A48;
}

extern "C" void fn_8011BF54(Lod* self, igF32 level) {
    LodData* d = self->data;
    void* node = self->nodes->data[0];
    igU32 minTris = d->minTris;
    igU32 maxTris = d->maxTris;
    U16List* limits = d->limits;
    self->newTris = (igU32)(level * (igF32)(maxTris - minTris) + (igF32)minTris);
    if (self->newTris != minTris) {
        self->newLimit = limits->data[self->newTris - 1];
        if (self->newTris < maxTris && self->newLimit == limits->data[self->newTris])
            self->newTris++;
    } else {
        self->newLimit = (igU16)(self->data->vertexCount - 1);
    }
    if (self->curTris == self->newTris)
        return;

    void* buffer = self->indexBuffer;
    IndexArray* source = self->data->source;
    igU16* indices = ((igU16* (*)(void*, igS32, igS32, igS32))VSLOT(buffer, 0x58))(buffer, 0, 0, -1);
    igU16* remap = self->data->remap->data;
    if (self->curLimit > self->newLimit) {
        igU32 n = self->newTris * 3;
        for (igU32 i = 0; i < n; i++) {
            while (*indices > self->newLimit)
                *indices = remap[*indices];
            indices++;
        }
        self->curLimit = self->newLimit;
    } else if (self->curLimit < self->newLimit) {
        igU16* p = indices;
        igU16* restored = remap + self->curLimit;
        igU32 span = self->newLimit - self->curLimit;
        for (igU16 i = 0; i <= span; i++) {
            BitSet* bits = self->dirty;
            igU16 v = restored[i];
            igS32 word = v >> 5;
            igU32 value = bits->data[word] | (1 << (v & 31));
            if (bits->words != 0 && word >= 0 && word < bits->words)
                bits->data[word] = value;
        }
        igU16* src = source->data;
        igU32 oldCount = self->curTris * 3;
        for (igU32 i = 0; i < oldCount; i++) {
            if (self->dirty->data[*p >> 5] & (1 << (*p & 31))) {
                igU16 v = *src;
                while (v > self->newLimit)
                    v = remap[v];
                *p = v;
            }
            p++;
            src++;
        }
        igU32 newCount = self->newTris * 3;
        memcpy(p, src, (newCount - oldCount) * 2);
        for (igU32 i = oldCount; i < newCount; i++) {
            igU16 v = *p;
            while (v > self->newLimit)
                v = remap[v];
            *p++ = v;
        }
        fn_800FA014(self->dirty);
        self->curLimit = self->newLimit;
    }
    /* retail passes the advanced pointer after the collapse loop */
    ((void (*)(void*, igU16*, igS32, igS32, igS32))VSLOT(buffer = self->indexBuffer, 0x60))(buffer, indices, 0, 0, -1);
    self->curTris = self->newTris;
    ((void (*)(void*, igS32, igU32, igS32))VSLOT(node, 0x90))(node, 3, self->newTris, 0);
}

static inline void setBlend(void* target, igS32 src, igS32 dst) {
    ((void (*)(void*, igS32))VSLOT(target, 0x74))(target, src);
    ((void (*)(void*, igS32))VSLOT(target, 0x78))(target, dst);
}

extern "C" igS32 fn_8011C284(void* self, Attr* attr, Attr* state, void* blend, igU8 queryOnly) {
#ifdef PORT
    if (state)
#endif
    state->mode = attr->mode; /* retail writes through a null state when queryOnly */
    switch (attr->mode) {
    case 1:
        if (!queryOnly) {
            state->mode = 0;
            setBlend(blend, 6, 0);
        }
        return 2;
    case 2:
        if (!queryOnly) {
            state->mode = 0;
            setBlend(blend, 1, 1);
        }
        return 1;
    case 11:
        if (!queryOnly) {
            state->mode = 0;
            setBlend(blend, 4, 5);
        }
        return 9;
    default:
#ifdef PORT
        if (state)
#endif
        state->mode = 0;
        setBlend(blend, 4, 5);
        return 9;
    }
}

static inline void releaseRef(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 0x4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

static inline void addIndexed(Scene* self, igS32 group, void* obj, igS16 index) {
    ((void (*)(void*, igS16))VSLOT(obj, 0x58))(obj, index);
    fn_8005B9F8(self->groups->data[group], obj);
}

static inline void setEnabled(void* obj, igS32 value) {
    ((void (*)(void*, igS32))VSLOT(obj, 0x74))(obj, value);
}

extern "C" void fn_8011C3FC(Scene* self) {
    PtrList* entries = (PtrList*)fn_8008829C(fn_8005A8B4(self));
    igU8 multi = 0;
    igS32 i;

    self->passCount = (igU16)self->passes->count;
    for (i = 0; i < self->passCount; i++) {
        void* tex = *(void**)((char*)fn_80125274(self, i, 2) + 0xC);
        if (tex) {
            Attr* image = (Attr*)fn_8009768C(tex, 0);
            if (image && image->_10 > 3) {
                multi = 1;
                break;
            }
        }
    }

    igS32 first = 0;
    for (i = 1; i < self->passCount; i++) {
        Attr* head = (Attr*)((PtrList*)self->passes->data[i])->data[0];
        if (head->mode == 0)
            first = i;
    }
    for (i = first; i < self->passCount; i++)
        fn_8005BA54(entries, self->passes->data[i]);
    fn_8005BAB8(self->groups, self->passCount - first);

    for (i = 0; i < self->passCount - first; i++) {
        void* list = fn_8008829C(fn_8005A8B4(self));
        PtrList* groups = self->groups;
        if (list)
            ((igU32*)list)[1]++;
        releaseRef(groups->data[i]);
        if (groups->count != 0 && i >= 0 && i < groups->count)
            groups->data[i] = list;
        releaseRef(list);
    }

    igS32 total = (self->passCount - first) * 4;
    void* blend = fn_80089144(fn_8005A8B4(self));
    void* state = fn_80089F80(fn_8005A8B4(self));
    if (multi == 1)
        setBlend(blend, 4, 5);
    setEnabled(state, multi);
    fn_8005B9F8(self->groups->data[0], state);
    if (multi == 1)
        fn_8005B9F8(self->groups->data[0], blend);
    void* common = fn_80086BA8(fn_8005A8B4(self));
    setEnabled(common, 0);
    fn_8005B9F8(self->groups->data[0], common);

    igS32 n = 0;
    for (i = 0; i < self->perPass && n < total; i++) {
        void* a = entries->data[n];
        void* b = entries->data[n + 1];
        void* c = entries->data[n + 2];
        void* d = entries->data[n + 3];
        n += 4;
        addIndexed(self, 0, a, (igS16)i);
        addIndexed(self, 0, b, (igS16)i);
        addIndexed(self, 0, c, (igS16)i);
        addIndexed(self, 0, d, (igS16)i);
    }

    igS32 group = 1;
    void* blendOn = fn_80089F80(fn_8005A8B4(self));
    setEnabled(blendOn, 1);
    while (n < total) {
        Attr* a = (Attr*)entries->data[n];
        void* b = entries->data[n + 1];
        void* c = entries->data[n + 2];
        void* d = entries->data[n + 3];
        n += 4;
        void* groupBlend = fn_80089144(fn_8005A8B4(self));
        Attr* groupState = (Attr*)fn_800994A4(fn_8005A8B4(self));
        igS32 kind = fn_8011C284(self, a, groupState, groupBlend, 0);
        fn_8005B9F8(self->groups->data[group], blendOn);
        fn_8005B9F8(self->groups->data[group], groupBlend);
        fn_8005B9F8(self->groups->data[group], common);
        addIndexed(self, group, groupState, 0);
        addIndexed(self, group, b, 0);
        addIndexed(self, group, c, 0);
        addIndexed(self, group, d, 0);

        /* merge the following passes that blend the same way */
        if (n < total && kind != 9) {
            Attr* next = (Attr*)entries->data[n];
            for (igS32 j = 1; j < self->perPass && n < total; j++) {
                if (kind != fn_8011C284(self, next, 0, 0, 1))
                    break;
                void* e = entries->data[n];
                void* f = entries->data[n + 1];
                void* g = entries->data[n + 2];
                void* h = entries->data[n + 3];
                n += 4;
                addIndexed(self, group, e, (igS16)j);
                addIndexed(self, group, f, (igS16)j);
                addIndexed(self, group, g, (igS16)j);
                addIndexed(self, group, h, (igS16)j);
                if (n < total)
                    next = (Attr*)entries->data[n];
            }
        }
        group++;
        releaseRef(groupState);
        releaseRef(groupBlend);
    }
    fn_8005BAB8(self->groups, group);
    self->built = 1;
    releaseRef(blendOn);
    releaseRef(common);
    releaseRef(state);
    releaseRef(blend);
    releaseRef(entries);
}

extern "C" igS32 fn_8011CC0C(NodeList* self) {
    PtrList* list = self->list;
    if (list)
        return list->count;
    return 0;
}

extern "C" void* fn_8011CC28(NodeList* self, igS32 i) {
    return self->list->data[i];
}

extern "C" bool fn_8011CC3C(NodeList* self, void* value) {
    PtrList* list = self->list;
    if (list) {
        igS32 n = list->count;
        if (n < list->cap)
            list->count = n + 1;
        else
            fn_800282F4(list, n + 1, 4);
        list->data[n] = value;
    }
    return true;
}
