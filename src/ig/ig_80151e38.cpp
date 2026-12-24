// Engine unit .text 0x80151E38..0x80151EDC: fn_80151E38 (replace the owner link at +8 of the object, detaching
// the old one first) and fn_80151E98 (detach the link, then fn_80058A3C). fn_8014F0DC and fn_8014EFD0 take
// (list, object) in that order: the list is the link at +8.
#include "ig/ig_types.h"

extern "C" void fn_8014EFD0(void* list, void* obj);
extern "C" void fn_8014F0DC(void* list, void* obj);
extern "C" void fn_80058A3C(void* self);

extern "C" void fn_80151E38(void* self, void* value) {
    igU8* obj = (igU8*)self;
    if (*(void**)(obj + 8))
        fn_8014F0DC(*(void**)(obj + 8), self);
    *(void**)(obj + 8) = value;
    if (*(void**)(obj + 8))
        fn_8014EFD0(*(void**)(obj + 8), self);
}

extern "C" void fn_80151E98(void* self) {
    igU8* obj = (igU8*)self;
    if (*(void**)(obj + 8))
        fn_8014F0DC(*(void**)(obj + 8), self);
    fn_80058A3C(self);
}
