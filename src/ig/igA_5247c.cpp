// Engine unit .text 0x8005247C..0x80052560: prints the memory pool statistics
// banner and drops repeated entries of a collection.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_8005E220(const char* format, ...);
extern "C" void fn_8005E4F8();
extern "C" char lbl_801F997C[];

extern "C" void fn_8005247C(void* collection, const char* name) {
    if (!name)
        name = lbl_801F997C;
    fn_8005E220(name);
    fn_8005E4F8();
    igS32 i;
    igS32 j;
    for (i = 0; i < 0x27; i++) {
        void* object = ((igObjectVt*)collection)->v0x008((void*)i);
        if (!object)
            continue;
        igS32 found = 0;
        for (j = 0; j < i; j++) {
            void* other = ((igObjectVt*)collection)->v0x008((void*)j);
            if (other == object) {
                found = 1;
                break;
            }
        }
        if (!found)
            ((igObjectVt2*)collection)->v0x064((void*)0, object);
    }
}
