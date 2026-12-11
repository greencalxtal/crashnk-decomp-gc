//@ group: fn_1_1C87D8
//@ reference: fn_1_1C87D8
// 148 B, 2 copies. Registration sweep: for every entry of the global list
// (stride 0x20, count at +0x10, array at +4) call the registrar with the item,
// two callbacks and the +0x58 field of the second global object.
#include "rel/twins.h"

extern "C" {
extern void* ${s1};   // global list object
extern void* ${s2};   // global owner object
extern char ${s3}[];   // first callback (its address is passed)
extern char ${s4}[];   // second callback
extern void ${s5}(void* item, void* a, void* b, void* c, void* d);
}

extern "C" void ${name}() {
    void* list = ${s1};
    if (list != 0) {
        void* array = *(void**)((char*)list + 4);
        for (int i = 0; i < *(int*)((char*)list + 0x10); i++) {
            void* c = *(void**)((char*)${s2} + 0x58);
            ${s5}((char*)array + i * 0x20, ${s3}, ${s4}, c, c);
        }
    }
}
