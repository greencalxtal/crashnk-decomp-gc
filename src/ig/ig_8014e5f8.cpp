// ig unit .text 0x8014E5F8..0x8014E7E4: per-slot update of a sub-object (fn_8014E5F8) and a three-component
// vector push to six slots (fn_8014E658).

#include "ig/ig_twins.h"

extern "C" float lbl_801E8000;

// The sub-object is self->+0x2C->+0xC; its vtable slot 0x68 sets a vector, slot 0x9C updates a slot.
static char* subObject(void* self) {
    return *(char**)(*(char**)((char*)self + 0x2C) + 0xC);
}

extern "C" void fn_8014E5F8(void* self) {
    for (igS32 i = 0; i < 6; i++) {
        char* sub = subObject(self);
        void (*fn)(void*, igS32, void*) = *(void (**)(void*, igS32, void*))(*(char**)sub + 0x9C);
        fn(sub, i, (char*)self + 0x18);
    }
}

static void setVec(void* self, igS32 index, const float* v) {
    char* sub = subObject(self);
    void (*fn)(void*, igS32, const float*) = *(void (**)(void*, igS32, const float*))(*(char**)sub + 0x68);
    fn(sub, index, v);
}

extern "C" void fn_8014E658(void* self, const float* in) {
    float c0 = lbl_801E8000;
    float x = in[0];
    float y = in[1];
    float v0[3] = {c0, c0, c0};
    float v1[3] = {x, y, c0};
    float v2[3] = {x, c0, c0};
    float v3[3] = {c0, c0, c0};
    float v4[3] = {c0, y, c0};
    float v5[3] = {x, y, c0};
    setVec(self, 0, v0);
    setVec(self, 1, v1);
    setVec(self, 2, v2);
    setVec(self, 3, v3);
    setVec(self, 4, v4);
    setVec(self, 5, v5);
}
