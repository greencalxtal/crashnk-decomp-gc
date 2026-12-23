// Engine unit .text 0x800EF700..0x800EF794: two 0x40-byte-stride array
// accessors (+0x34, +0x38) and the static initializer that registers the
// destructors of the two combiner pool handles.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern char lbl_8023E228[];
extern void* lbl_8023E60C[];
extern void* lbl_8023E61C[];
void fn_800EF794(void* handle, short flag);
void fn_800EF808(void* handle, short flag);
void __register_global_object(void*, void*, void*);
}

extern "C" char* fn_800EF700(void* self) {
    return *(char**)((char*)self + 0x34);
}

extern "C" char* fn_800EF708(void* self, igS32 index) {
    return *(char**)((char*)self + 0x34) + (index << 6);
}

extern "C" char* fn_800EF718(void* self) {
    return *(char**)((char*)self + 0x38);
}

extern "C" char* fn_800EF720(void* self, igS32 index) {
    return *(char**)((char*)self + 0x38) + (index << 6);
}

extern "C" void fn_800EF730() {
    lbl_8023E60C[0] = 0;
    __register_global_object(lbl_8023E60C, (void*)fn_800EF808, lbl_8023E228 + 0x3D8);
    lbl_8023E61C[0] = 0;
    __register_global_object(lbl_8023E61C, (void*)fn_800EF794, lbl_8023E60C + 1);
}
