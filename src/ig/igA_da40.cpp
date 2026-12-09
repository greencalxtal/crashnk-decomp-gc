// Engine unit .text 0x8005DA40..0x8005DAFC: meta-field write helpers
// (2 functions): resolve the field's slot in the object and hand it on.
#include "ig/ig_object.h"

extern "C" {
void fn_8005E220(void* table, void* name, igS32 size, ...);
void fn_8005E4F8();
void fn_80059D78(void* object, void* value, void* name);
void fn_8005A394(void* object, void* value, void* name);
extern char lbl_801FAB48[];
}

struct igField {
    igU8  _00[8];
    igS32 _offset; // +8
    igS32 _size;   // +0xC
};

extern "C" void fn_8005DA40(igField* self, void* object, void* value, void* name) {
    fn_8005E220(lbl_801FAB48, name, self->_size, *(void**)((char*)object + self->_offset));
    fn_8005E4F8();
    if (value) {
        void* obj = *(void**)((char*)object + self->_offset);
        if (obj)
            fn_80059D78(obj, value, name);
    }
}

extern "C" void fn_8005DAC4(igField* self, void* object, void* value, void* name) {
    void* obj = *(void**)((char*)object + self->_offset);
    if (obj)
        fn_8005A394(obj, value, name);
}
