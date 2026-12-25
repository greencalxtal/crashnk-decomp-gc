// Engine unit .text 0x80045EC8..0x80045F2C: constructor of the object that
// owns a 16-byte buffer from the current engine context (1 function).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern char lbl_801F7B70[];  // vtable

void fn_800589A4(void* self);
void* fn_8005A8B4(void* self);
}

extern "C" void* fn_80045EC8(void* self) {
    fn_800589A4(self);
    *(void**)self = lbl_801F7B70;
    void* context = fn_8005A8B4(self);
    void* buffer = ((igObjectVt*)context)->v0x0B4((void*)16);
    *(void**)((char*)self + 0x08) = buffer;
    *(igU32*)((char*)self + 0x0C) = 0;
    return self;
}
