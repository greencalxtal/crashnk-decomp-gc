// Engine unit .text 0x801450B4..0x80145160 (fn_801450B4, 1 function): for each entry
// of the list at self+0x28, asks the entry's child (+0x0C) for a box through
// virtual slot 0x50, copies it into the entry's node (+0x08, offset 0x18) and calls
// the node's virtual slot 0x54.
#include "ig/ig_twins.h"

typedef void* (*VCallRetArg)(void* self, void* arg);
typedef void (*VCall0)(void* self);

static void* vcall_ret(void* obj, igU32 slot, void* arg) {
    VCallRetArg fn = *(VCallRetArg*)(*(char**)obj + slot);
    return fn(obj, arg);
}

static void vcall0(void* obj, igU32 slot) {
    VCall0 fn = *(VCall0*)(*(char**)obj + slot);
    fn(obj);
}

extern "C" void fn_801450B4(char* self) {
    for (igS32 i = 0; i < *(igS32*)(*(char**)(self + 0x28) + 0x08); ++i) {
        char** items = *(char***)(*(char**)(self + 0x28) + 0x10);
        char* entry = items[i];
        float* box = (float*)vcall_ret(*(void**)(entry + 0x0C), 0x50, *(void**)(self + 0x08));
        char* node = *(char**)(entry + 0x08);
        float* dst = (float*)(node + 0x18);
        dst[0] = box[0];
        dst[1] = box[1];
        dst[2] = box[2];
        dst[3] = box[3];
        vcall0(node, 0x54);
    }
}
