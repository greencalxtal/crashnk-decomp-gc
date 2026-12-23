// Engine unit .text 0x8014FB58..0x8014FBB8 (1 function): calls the virtual at
// +0x9C of this->_2C->_0C for indices 0..5, passing &this->_18.
#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))
typedef void (*VFn3)(void*, igS32, void*);

extern "C" void fn_8014FB58(void* self) {
    for (igS32 i = 0; i < 6; i++) {
        void* obj = *(void**)((char*)*(void**)((char*)self + 0x2C) + 0x0C);
        ((VFn3)VT(obj)[0x9C / 4])(obj, i, (char*)self + 0x18);
    }
}
