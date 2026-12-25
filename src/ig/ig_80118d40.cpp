// ig unit .text 0x80118D40-0x8011A384
// Vertex morphing: list set-up, the per-frame blend of position and normal targets,
// the change of morph base and the bake of a transform into it.

#include "ig/ig_morph.h"
#include "fake_tgmath.h"

#pragma auto_inline off

/* Vertex array access request: caller fills the first four words. */
struct Access {
    igU32 start;
    igS32 component; /* 0 positions, 1 normals */
    igU32 _08;
    igU32 count;
    char* data;
    igU32 stride;
    igU32 _18;
};

struct VertexArray : igObject {};

#define VA_CONFIGURE(o, fmt, n, flags) \
    VCALL(void (*)(void*, igU32*, igU32, igU32, igS32), o, 0x54)(o, fmt, n, flags, 0)
#define VA_FORMAT(o) VCALL(igU32* (*)(void*), o, 0x58)(o)
#define VA_LOCK(o, a) VCALL(void (*)(void*, Access*, igS32), o, 0x60)(o, a, 0)
#define VA_UNLOCK(o, a, readOnly) VCALL(void (*)(void*, Access*, igS32), o, 0x64)(o, a, readOnly)

struct Vertices {
    igU8 _00[0xC];
    igU32 count;
    igU8 _10[4];
    igU32 flags;
};

struct IndexList : MorphList<igU32> {};
struct DeltaList : MorphList<igVec3f> {};

template <class T>
struct ObjList : MorphList<T*> {};

struct Helper {
    void* vtable;
};

struct MorphBase {
    igU8 _00[8];
    Vertices* vertices;
    void* _0C;
    igU8 _10[4];
    igU32 targetCount;
    ObjList<DeltaList>* positionDeltas;
    ObjList<IndexList>* positionIndices;
    ObjList<DeltaList>* normalDeltas;
    ObjList<IndexList>* normalIndices;
    igS32 primType;
    igU32 primCount;
    igS32 _30;
    igU8 _34[4];
    Helper* lengths;
};

struct Geometry : igObject {
    igU8 _08[4];
    igObject* vertices;
};

struct BitSet : MorphList<igU32> {
    igU32 bits;
};

struct Sequence;

struct Morph {
    igU8 _00[0x20];
    ObjList<igObject>* geometries;
    igU8 _24[8];
    MorphBase* base;
    MorphList<igF32>* weights;
    MorphList<igF32>* lastWeights;
    MorphList<igU8>* dirty;
    BitSet* positionTouched;
    Vertices* output;
    Sequence* sequence;
    MorphBase* source;
    BitSet* normalTouched;
};

extern "C" {
void fn_800590E4(igObject* object);
void* fn_80024BF0(void* pool);
void* fn_8002487C(void* pool);
void* fn_80118608(void* pool);
void* fn_8013C61C(void* pool);
void* fn_800DE390(void* pool);
void* fn_8009001C(void* pool);
void fn_800D84A4(void* desc);
void fn_800FA0E8(void* rec, igS32 n);
void fn_800FA014(void* p);
void fn_800288A4(void* list, igS32 index);
void fn_80059F58(void* x, void* y);
void fn_8008E524(void* a, void* b);
void fn_8005B9F8(void* list, void* value);
void fn_801115F0(void* self);
void fn_80111CE8(igS32 a, igS32 b, igS32 c);
void fn_800A66FC(void* m);
void fn_800A6750(void* m);
void fn_800A82D4(igS32* status, void* dst, const void* src);
void fn_800A8D18(void* m, void* in, void* out, igU32 count);
void fn_800A8D9C(void* m, void* in, void* out, igU32 count);
void fn_8011B128(Sequence* self, void* player, long long time);
extern igU8 lbl_80219688[];   /* element defaults: +0 and +4 float, +8 byte; +0x14.. again */
extern igU32 lbl_80219694;    /* end marker of an empty position index list */
extern igU32 lbl_80219698;    /* and of an empty normal index list */
extern igF32 lbl_801E7C70;    /* 0.0f */
extern igF32 lbl_801E7C88;    /* 1.0f */
}

/* Sizes the weight, previous weight and dirty lists and fills them with defaults. */
static inline void resetLists(Morph* self, igS32 n, const igU8* defaults) {
    self->weights->setCount(n);
    self->lastWeights->setCount(n);
    self->dirty->setCount(n);
    for (igS32 i = 0; i < n; i++) {
        self->weights->set(i, *(const igF32*)defaults);
        self->lastWeights->set(i, *(const igF32*)(defaults + 4));
        self->dirty->set(i, defaults[8]);
    }
}

static inline void createLists(Morph* self) {
    {
        MorphRef r(fn_80024BF0(fn_8005A8B4(self)));
        morphAssign(self->weights, r.p);
    }
    {
        MorphRef r(fn_80024BF0(fn_8005A8B4(self)));
        morphAssign(self->lastWeights, r.p);
    }
    {
        MorphRef r(fn_8002487C(fn_8005A8B4(self)));
        morphAssign(self->dirty, r.p);
    }
}

/* Creates the lists on first use; true if a weight differs from the last blend. */
extern "C" bool fn_80118D40(Morph* self, igS32 count) {
    bool changed = false;
    if (self->weights == 0) {
        igS32 n = self->base->targetCount;
        createLists(self);
        resetLists(self, n, lbl_80219688);
    }
    for (igS32 i = 0; i < count; i++) {
        if (self->lastWeights->data[i] != self->weights->data[i]) {
            changed = true;
            break;
        }
    }
    return changed;
}

/* Adds weight * delta to the listed vertices. The first target that touches a vertex
 * starts from the base value, later ones from the output. */
static inline void blendTarget(MorphBase* base, ObjList<IndexList>* lists,
                               ObjList<DeltaList>*& deltas, BitSet*& touched, igU32 target,
                               igF32 weight, const char* src, igU32 srcStride, char* out,
                               igU32 outStride, const igU32& marker) {
    IndexList* list = lists->data[target];
    if (list == 0)
        return;
    if (list->count <= 0) {
        list->append(marker);
        return;
    }
    for (igU32 k = 0; k < (igU32)(list->count - 1); k++) {
        igU32 index = lists->data[target]->data[k];
        igU32 word = index >> 5;
        igU32 mask = 1 << (index & 31);
        const igF32* from = (touched->data[word] & mask)
                                ? (const igF32*)(out + index * outStride)
                                : (const igF32*)(src + index * srcStride);
        igF32 x = from[0];
        igF32 y = from[1];
        igF32 z = from[2];
        if (lbl_801E7C70 != weight) {
            const igVec3f& d = deltas->data[target]->data[k];
            x += d.x * weight;
            y += d.y * weight;
            z += d.z * weight;
        }
        touched->set(word, touched->data[word] | mask);
        igF32* to = (igF32*)(out + index * outStride);
        to[0] = x;
        to[1] = y;
        to[2] = z;
    }
}

extern "C" void fn_80119064(Morph* self) {
    igU32 count = self->base->targetCount;
    if (!fn_80118D40(self, count))
        return;
    Vertices* src = self->base->vertices;
    Vertices* out = self->output;
    igU32 srcFormat = *VA_FORMAT(src);
    igU32 outFormat = *VA_FORMAT(out);
    igU32 flags = 0;
    if ((srcFormat & 1) && (outFormat & 1))
        flags |= 2;
    if ((srcFormat & 2) && (outFormat & 2))
        flags |= 4;
    if (flags & 2) {
        flags ^= 2;
        for (igU32 i = 0; i < count; i++) {
            if (self->base->positionIndices->data[i] != 0 &&
                self->base->positionDeltas->data[i]->count > 0) {
                flags |= 2;
                break;
            }
        }
    }
    if (flags & 4) {
        flags ^= 4;
        for (igU32 i = 0; i < count; i++) {
            if (self->base->normalIndices->data[i] != 0 &&
                self->base->normalDeltas->data[i]->count > 0) {
                flags |= 4;
                break;
            }
        }
    }
    Access outPos, srcPos, outNormal, srcNormal;
    fn_800D84A4(&outPos);
    fn_800D84A4(&srcPos);
    fn_800D84A4(&outNormal);
    fn_800D84A4(&srcNormal);

    char* srcPosData = 0;
    char* outPosData = 0;
    char* srcNormalData = 0;
    char* outNormalData = 0;
    igU32 outPosStride = 0;
    igU32 srcPosStride = 0;
    igU32 outNormalStride = 0;
    igU32 srcNormalStride = 0;
    igU32 vertexCount = 0;
    igU32 positions = flags & 2;
    if (positions) {
        outPos.count = 0;
        outPos._08 = 0;
        outPos.component = 0;
        outPos.start = 0;
        VA_LOCK(out, &outPos);
        outPosData = outPos.data;
        outPosStride = outPos.stride;
        srcPos.count = 0;
        srcPos._08 = 0;
        srcPos.component = 0;
        srcPos.start = 0;
        VA_LOCK(src, &srcPos);
        srcPosData = srcPos.data;
        srcPosStride = srcPos.stride;
        vertexCount = outPos.count;
    }
    igU32 normals = flags & 4;
    if (normals) {
        outNormal.count = 0;
        outNormal._08 = 0;
        outNormal.component = 1;
        outNormal.start = 0;
        VA_LOCK(out, &outNormal);
        outNormalData = outNormal.data;
        outNormalStride = outNormal.stride;
        srcNormal.count = 0;
        srcNormal._08 = 0;
        srcNormal.component = 1;
        srcNormal.start = 0;
        VA_LOCK(src, &srcNormal);
        srcNormalData = srcNormal.data;
        srcNormalStride = srcNormal.stride;
    }

    fn_800FA0E8(self->positionTouched, self->output->count);
    fn_800FA014(self->positionTouched);
    fn_800FA0E8(self->normalTouched, self->output->count);
    fn_800FA014(self->normalTouched);

    for (igU32 i = 0; i < count; i++) {
        if (lbl_801E7C70 != self->weights->data[i] ||
            lbl_801E7C70 != self->lastWeights->data[i]) {
            igF32 weight = self->weights->data[i];
            if (positions) {
                blendTarget(self->base, self->base->positionIndices, self->base->positionDeltas,
                            self->positionTouched, i, weight, srcPosData, srcPosStride,
                            outPosData, outPosStride, lbl_80219694);
            }
            if (normals) {
                blendTarget(self->base, self->base->normalIndices, self->base->normalDeltas,
                            self->normalTouched, i, weight, srcNormalData, srcNormalStride,
                            outNormalData, outNormalStride, lbl_80219698);
            }
        }
        self->lastWeights->set(i, self->weights->data[i]);
    }

    if (normals) {
        for (igU32 v = 0; v < vertexCount; v++) {
            if (self->normalTouched->data[v >> 5] & (1 << (v & 31))) {
                igF32* n = (igF32*)(outNormalData + v * outNormalStride);
                igF32 length = n[0] * n[0] + n[1] * n[1] + n[2] * n[2];
                if (length > lbl_801E7C70)
                    length = sqrtf(length);
                igF32 inv = lbl_801E7C88 / length;
                n[0] *= inv;
                n[1] *= inv;
                n[2] *= inv;
            }
        }
    }
    if (positions) {
        VA_UNLOCK(src, &srcPos, 1);
        VA_UNLOCK(out, &outPos, 0);
    }
    if (normals) {
        VA_UNLOCK(src, &srcNormal, 1);
        VA_UNLOCK(out, &outNormal, 0);
    }
}

extern "C" void fn_80119898(Morph* self, long long time) {
    if (self->sequence != 0)
        fn_8011B128(self->sequence, self, time);
    if (self->output != 0)
        fn_80119064(self);
}

/* Takes a new morph base: builds the output vertex array, the lists and, when there
 * is none, the geometry that draws it. */
extern "C" void fn_801198E8(Morph* self, MorphBase* base) {
    morphAssign(self->base, base);
    if (self->base->vertices != 0) {
        {
            MorphRef r(fn_800DE390(fn_8005A8B4(self)));
            morphAssign(self->output, r.p);
        }
        MorphBase* current = self->base;
        Vertices* output = self->output;
        Vertices* src = current->vertices;
        igU32* format = VA_FORMAT(src);
        VA_CONFIGURE(output, format, src->count, current->vertices->flags | 4);
        Vertices* vertices = self->base->vertices;
        igU32 formatWord = *VA_FORMAT(vertices);
        MorphRef converter(fn_8013C61C(fn_8005A8B4(self)));
        for (igU32 i = 0; i < self->base->vertices->count; i++) {
            VCALL(void (*)(void*, Vertices*, Vertices*, igU32, igU32, igU32*), converter.p, 0x60)
            (converter.p, vertices, self->output, i, i, &formatWord);
        }
        VCALL(void (*)(void*), self->output, 0xB0)(self->output);
    }
    igS32 n = self->base->targetCount;
    createLists(self);
    resetLists(self, n, lbl_80219688 + 0x14);

    while (self->geometries->count >= 1) {
        ObjList<igObject>* list = self->geometries;
        if (list->data[0] != 0)
            list->data[0]->release();
        fn_800288A4(list, 0);
        list->data[list->count] = 0;
    }
    MorphRef r(fn_8009001C(fn_8005A8B4(self)));
    Geometry* geometry = (Geometry*)r.p;
    morphAssign(geometry->vertices, self->output);
    fn_8008E524(geometry, self->base->_0C);
    VCALL(void (*)(void*, igS32, igU32, igS32), geometry, 0x90)
    (geometry, self->base->primType, self->base->primCount, self->base->_30);
    igS32 type = self->base->primType;
    if (type == 4 || type == 5 || type == 2) {
        for (igU32 i = 0; i < self->base->primCount; i++) {
            igS32 length = VCALL(igS32 (*)(void*, igU32), self->base, 0x58)(self->base, i);
            VCALL(void (*)(void*, igU32, igS32), geometry, 0x94)(geometry, i, length);
        }
    }
    fn_8005B9F8(self->geometries, geometry);
}

/* Bakes matrix m into a copy of the source base, then makes that copy the morph base. */
extern "C" void fn_80119F14(Morph* self, void* m) {
    if (self->source == 0) {
        {
            MorphRef r(fn_80118608(fn_8005A8B4(self)));
            morphAssign(self->source, r.p);
        }
        fn_80059F58(self->source, self->base);
        if (self->base != 0)
            ((igObject*)self->base)->release();
        self->base = 0;
    }
    igU32 format = *VA_FORMAT(self->source->vertices);
    igU32 total = 0;
    if (format & 1) {
        Access access;
        fn_800D84A4(&access);
        access.component = 0;
        access.start = 0;
        access._08 = 0;
        access.count = 0;
        VA_LOCK(self->source->vertices, &access);
        if (self->source->_0C != 0) {
            total = access.count;
        } else {
            igS32 type = self->source->primType;
            if (type == 4 || type == 2 || type == 5) {
                for (igU32 i = 0; i < self->source->primCount; i++) {
                    total += VCALL(igU32 (*)(void*, igU32), self->source->lengths, 0x60)(
                        self->source->lengths, i);
                }
            } else if (type == 0) {
                total = self->source->primCount;
            } else if (type == 1) {
                total = self->source->primCount << 1;
            } else if (type == 3) {
                total = self->source->primCount * 3;
            } else {
                total = 0;
            }
        }
        if (access.stride == 0xC) {
            fn_800A8D9C(m, access.data, access.data, total);
        } else {
            char* p = access.data;
            for (igU32 i = 0; i < total; i++) {
                fn_800A8D9C(m, p, p, 1);
                p += access.stride;
            }
        }
        VA_UNLOCK(self->source->vertices, &access, 0);
        for (igS32 i = 0; i < self->source->positionDeltas->count; i++) {
            DeltaList* list = self->source->positionDeltas->data[i];
            for (igS32 j = 0; j < list->count; j++)
                fn_800A8D18(m, &list->data[j], &list->data[j], 1);
        }
    }
    if (format & 2) {
        igF32 normalMatrix[16];
        igS32 status;
        fn_800A66FC(normalMatrix);
        fn_800A82D4(&status, normalMatrix, m);
        fn_800A6750(normalMatrix);
        Access access;
        fn_800D84A4(&access);
        access.component = 1;
        access.start = 0;
        VA_LOCK(self->source->vertices, &access);
        if (access.stride == 0xC) {
            fn_800A8D18(normalMatrix, access.data, access.data, total);
        } else {
            char* p = access.data;
            for (igU32 i = 0; i < total; i++) {
                fn_800A8D18(normalMatrix, p, p, 1);
                p += access.stride;
            }
        }
        VA_UNLOCK(self->source->vertices, &access, 0);
        for (igS32 i = 0; i < self->source->normalDeltas->count; i++) {
            DeltaList* list = self->source->normalDeltas->data[i];
            for (igS32 j = 0; j < list->count; j++)
                fn_800A8D18(normalMatrix, &list->data[j], &list->data[j], 1);
        }
    }
    fn_801198E8(self, self->source);
}

extern "C" void fn_8011A348(void* self) {
    fn_801115F0(self);
    fn_80111CE8((igS32)self, 4, 1);
}
