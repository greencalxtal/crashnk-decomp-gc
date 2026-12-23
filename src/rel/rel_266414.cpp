// main_rel unit .text 0x266414-0x2665B4
// Havok mesh shape: a run of triangles of a shared mesh.
#include "global.h"

struct Vec2664 {
    f32 x, y, z, w;
};

struct Mesh2664 {
    u8 pad0[0x18];
    Vec2664* vertices; // 0x18
    u8 pad1C[8];
    u16* indices;      // 0x24, three per triangle
};

struct Shape2664 {
    u8 pad0[0xC];
    u16 numVertices;   // 0x0C
    u16 padE;
    s32 numTriangles;  // 0x10
    u32 pad14;
    Mesh2664* mesh;    // 0x18
};

struct Info2664 {
    s32 numTriangles;
    s32 numVertices;
    s32 extent; // bytes from the shape to the end of the data it refers to
};

extern "C" void fn_1_266414(Shape2664* self, Info2664* out) {
    out->numTriangles = self->numTriangles;
    out->numVertices = self->numVertices;
    Mesh2664* mesh = self->mesh;
    s32 extent = 0x1C;
    s32 indexEnd = (s32)((u32)mesh->indices + self->numTriangles * 6 - (u32)self);
    if (indexEnd > extent) {
        extent = indexEnd;
    }
    s32 vertexEnd = (s32)((u32)mesh->vertices + self->numVertices * 16 - (u32)self);
    if (vertexEnd > extent) {
        extent = vertexEnd;
    }
    out->extent = extent;
}

extern "C" s32 fn_1_266474(Shape2664* self, s32* iterator) {
    s32 i = *iterator;
    if (i < 0 || i >= self->numTriangles) {
        return -1;
    }
    *iterator = i + 1;
    return i;
}

extern "C" void fn_1_2664A4(Shape2664* self, s32 triangle, Vec2664* out) {
    Mesh2664* mesh = self->mesh;
    u16* index = mesh->indices + triangle * 3;
    Vec2664* v = mesh->vertices;
    Vec2664* a = &v[index[0]];
    Vec2664* b = &v[index[1]];
    Vec2664* c = &v[index[2]];
    out[0].x = a->x;
    out[0].y = a->y;
    out[0].z = a->z;
    out[0].w = a->w;
    out[1].x = b->x;
    out[1].y = b->y;
    out[1].z = b->z;
    out[1].w = b->w;
    out[2].x = c->x;
    out[2].y = c->y;
    out[2].z = c->z;
    out[2].w = c->w;
}

extern "C" void fn_1_266540(u32* self) {
    self[0] = 0;
    self[1] = 0;
}

extern "C" {
void* fn_1_2665B4(void* self);
void fn_1_266ED0(void* self, void* node);
void fn_1_236F64(void* p, int size, int tag);
}

extern "C" void* fn_1_266550(void* self, s16 flag) {
    if (self != 0) {
        fn_1_266ED0(self, fn_1_2665B4(self));
        if (flag > 0) {
            fn_1_236F64(self, 8, 0x15);
        }
    }
    return self;
}
