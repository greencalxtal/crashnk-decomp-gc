// Engine unit .text 0x801173DC..0x8011778C: LOD level selection by squared
// distance and the state reset (2 functions). Reconstructed from the retail
// disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"
#include "fake_tgmath.h"

extern "C" igF32 __float_max;

struct Array {
    igU8 _00[8];
    igS32 count;     // +0x08
    igS32 capacity;  // +0x0C
    void* data;      // +0x10
};

struct Lod {
    igU8 _00[0x1C];
    Array* objects;    // +0x1C
    Array* distances;  // +0x20
    igObject* current; // +0x24
    igS32 index;       // +0x28
    float curDist;     // +0x2C
    float nextDist;    // +0x30
    igU8 _34[0x40 - 0x34];
    Array* biases;     // +0x40
};

extern "C" igObject* fn_801173DC(Lod* self, float dist) {
    if (dist >= self->curDist && dist < self->nextDist)
        return self->current;

    Array* dists = self->distances;
    igS32 count = dists->count;
    igS32 n = self->objects ? self->objects->count : 0;
    float* times = (float*)dists->data;
    igS32 i;
    igS32 next;
    if (dist < self->curDist) {
        i = self->index;
        while (i >= 0 && dist < times[i])
            i--;
        next = i + 1;
    } else {
        next = self->index + 2;
        while (next < count && dist >= times[next])
            next++;
        i = next - 1;
    }
    self->index = i;
    if (i >= 0) {
        self->curDist = times[i];
        if (i < n) {
            igObject* obj = ((igObject**)self->objects->data)[i];
            if (obj)
                obj->addRef();
            if (self->current)
                self->current->release();
            self->current = obj;
        } else {
            if (self->current)
                self->current->release();
            self->current = 0;
        }
    } else {
        self->curDist = 0.0f;
        if (self->current)
            self->current->release();
        self->current = 0;
    }
    if (next < count)
        self->nextDist = times[next];
    else
        self->nextDist = __float_max;
    if (self->biases) {
        igS32 nb = self->biases->count;
        if (i < nb && i >= 0) {
            float b = ((float*)self->biases->data)[i];
            self->curDist = self->curDist + (b * b - 2.0f * b * sqrtf(self->curDist));
        }
        if (next < nb) {
            float b = ((float*)self->biases->data)[next];
            self->nextDist = self->nextDist + (b * b + 2.0f * b * sqrtf(self->nextDist));
        }
    }
    return self->current;
}

extern "C" void fn_8011771C(Lod* self) {
    if (self->current)
        self->current->release();
    self->current = 0;
    self->index = -1;
    self->curDist = 0.0f;
    self->nextDist = 0.0f;
}
