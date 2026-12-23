// Engine unit .text 0x80140E98..0x80141494 (8 functions): glyph table lookup, text quad
// emitter and layout. Table entries are 0x28 bytes: u16 key at +0, float advance at +4,
// float size pair at +8/+0xC (corner) and +0x10/+0x14 (extent), uv floats at +0x18..+0x24.
// The mesh object's vtable: slot 0x68 sets a vertex, slot 0xBC sets a uv pair.
#include "ig/ig_twins.h"

extern "C" float lbl_801E7F68; /* float constant (0.0 for the z of every vertex) */
extern "C" igS32 fn_80028528(void* table, void* key, void* compare, igS32 size);
extern "C" void fn_8005B9F8(void* list, void* value);
extern "C" void* fn_8005A8B4(void* self);
extern "C" void* fn_80089F80(void* pool);
extern "C" void* fn_8009ACD8(void* pool);
extern "C" void fn_80058A54();

extern "C" igS32 fn_80141354(void* self, igU16 key);
extern "C" void fn_801410A0(void* self, void* mesh, igS32 base, float* pos, float* e);

typedef void (*VSetVertex)(void* self, igS32 index, const float* v);
typedef void (*VSetUv)(void* self, igS32 channel, igS32 index, const float* uv);
typedef void (*VCall74)(void* self, igS32 arg);
#define VFN(obj, off) (*(void**)((char*)*(void**)(obj) + (off)))

// Entry of the glyph table fn_80141354 searches (0x28 bytes each).
static char* glyphEntry(void* self, igS32 index) {
    char* data = *(char**)(*(char**)((char*)self + 0x1C) + 0x10);
    return data + index * 0x28;
}

// Release of an object with the count at +4 (freed when the masked count is 0).
static void releaseRef(void* p) {
    if (p == 0)
        return;
    igU32 rc = *(igU32*)((char*)p + 4) - 1;
    *(igU32*)((char*)p + 4) = rc;
    if ((rc & 0x7FFFFF) == 0)
        fn_800590E4((igObject*)p);
}

extern "C" int fn_80140E98(void* a, void* b) {
    return (igS32)*(igU16*)a - (igS32)*(igU16*)b;
}

extern "C" igS32 fn_80140EA8(void* self, igU16 key) {
    return fn_80141354(self, key) >= 0 ? 2 : 0;
}

extern "C" float fn_80140ED4(void* self, igU16 key) {
    igS32 index = fn_80141354(self, key);
    if (index < 0)
        return lbl_801E7F68;
    return *(float*)(glyphEntry(self, index) + 4);
}

// Text layout with one mesh vertex block of 6 per glyph; the pen moves by the glyph advance.
extern "C" void fn_80140F28(void* self, void* mesh, const char* text) {
    float pos[2];
    igS32 count = *(igS32*)((char*)mesh + 0xC);
    pos[0] = lbl_801E7F68;
    pos[1] = *(float*)((char*)self + 0x10);
    igS32 base = 0;
    for (; *text != 0; text++) {
        igS32 index = fn_80141354(self, (igU16)(signed char)*text);
        if (index < 0)
            continue;
        if (base + 6 > count)
            break;
        float* e = (float*)glyphEntry(self, index);
        fn_801410A0(self, mesh, base, pos, e);
        pos[0] += e[1];
        base += 6;
    }
}

// Same layout for a u16 string; every glyph uses vertex block 0.
extern "C" void fn_80140FEC(void* self, void* mesh, const igU16* text) {
    float pos[2];
    igS32 count = *(igS32*)((char*)mesh + 0xC);
    pos[0] = lbl_801E7F68;
    pos[1] = *(float*)((char*)self + 0x10);
    for (; *text != 0; text++) {
        igS32 index = fn_80141354(self, *text);
        if (index < 0)
            continue;
        if (count <= 6)
            break;
        float* e = (float*)glyphEntry(self, index);
        fn_801410A0(self, mesh, 0, pos, e);
        pos[0] += e[1];
    }
}

// Emits one glyph quad as six vertices (two triangles) with its uvs.
extern "C" void fn_801410A0(void* self, void* mesh, igS32 base, float* pos, float* e) {
    (void)self;
    float x0 = pos[0] + e[2];
    float y0 = pos[1] + e[3];
    float x1 = x0 + e[4];
    float y1 = y0 + e[5];
    float v[3];
    v[2] = lbl_801E7F68;

    float c[6][2] = {{x0, y0}, {x1, y1}, {x1, y0}, {x0, y0}, {x0, y1}, {x1, y1}};
    for (igS32 i = 0; i < 6; i++) {
        v[0] = c[i][0];
        v[1] = c[i][1];
        ((VSetVertex)VFN(mesh, 0x68))(mesh, base + i, v);
    }

    float t1[2] = {e[8], e[7]};
    float t2[2] = {e[6], e[9]};
    ((VSetUv)VFN(mesh, 0xBC))(mesh, 0, base + 0, e + 6);
    ((VSetUv)VFN(mesh, 0xBC))(mesh, 0, base + 1, e + 8);
    ((VSetUv)VFN(mesh, 0xBC))(mesh, 0, base + 2, t1);
    ((VSetUv)VFN(mesh, 0xBC))(mesh, 0, base + 3, e + 6);
    ((VSetUv)VFN(mesh, 0xBC))(mesh, 0, base + 4, t2);
    ((VSetUv)VFN(mesh, 0xBC))(mesh, 0, base + 5, e + 8);
}

// Engine key search: fn_80028528 looks the key up in the table at self+0x1C.
extern "C" igS32 fn_80141354(void* self, igU16 key) {
    igU16 k = key;
    return fn_80028528(*(void**)((char*)self + 0x1C), &k, (void*)fn_80140E98, 0x28);
}

// Re-links two entries of the list at self+0x14 (each +1 ref through the vtable slot 0x74),
// then sets the word at self+0x18 to 0x10001 and drops the two references again.
extern "C" void fn_8014138C(void* self, igU32 flag) {
    fn_80058A54();
    if ((flag & 0xFF) == 0)
        return;
    fn_8005B9F8(*(void**)((char*)self + 0x14), *(void**)((char*)self + 0x20));
    void* a = fn_80089F80(fn_8005A8B4(self));
    ((VCall74)VFN(a, 0x74))(a, 1);
    fn_8005B9F8(*(void**)((char*)self + 0x14), a);
    void* b = fn_8009ACD8(fn_8005A8B4(self));
    ((VCall74)VFN(b, 0x74))(b, 1);
    fn_8005B9F8(*(void**)((char*)self + 0x14), b);
    *(igU32*)((char*)self + 0x18) = 0x10001;
    releaseRef(b);
    releaseRef(a);
}
