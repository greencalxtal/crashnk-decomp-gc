// Engine unit .text 0x800589A4..0x80058A2C: constructor of the igObject-derived
// class whose vtable is lbl_801FA810: initialises the reference word, clears a
// flag and asks the context for the byte at +4 (1 function).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801FA810[];
void* fn_8005A608(void* self);
void* fn_8004E358(void* base);
igU8 fn_8004E494(void* entry);
}

struct RefWord {
    igU32 flags : 9;
    igU32 count : 23;
};

struct Byte5 {
    igU8 flag : 1;
    igU8 rest : 7;
};

extern "C" void* fn_800589A4(void* self) {
    *(void**)self = (void*)lbl_801FA810;
    ((RefWord*)((char*)self + 4))->count = 1;
    ((Byte5*)((char*)self + 5))->flag = 0;
    if (*(igU8*)lbl_802329D0) {
        // base of the allocation -> its pool entry -> the entry's id
        *(igU8*)((char*)self + 4) = fn_8004E494(fn_8004E358(fn_8005A608(self)));
    } else {
        *(igU8*)((char*)self + 4) = 0;
    }
    return self;
}
