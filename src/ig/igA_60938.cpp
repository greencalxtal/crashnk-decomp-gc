// Engine unit .text 0x80060938..0x80060980: logs one field element and
// flushes the log stream (1 function).
#include "ig/ig_object.h"

extern "C" {
void fn_8005E220(void* table, void* name, igS32 size, ...);
void fn_8005E4F8();
extern char lbl_801FB310[];
}

struct igField {
    igU8  _00[8];
    igS32 _offset; // +8
    igS32 _size;   // +0xC
};

extern "C" void fn_80060938(igField* self, void* object, void* a, void* b) {
    fn_8005E220(lbl_801FB310, b, self->_size,
                *(void**)((char*)object + self->_offset));
    fn_8005E4F8();
}
