//@ group: fn_1_1A08A0
//@ reference: fn_1_1B99C0
// 208 B, 2 generated copies (fn_1_1A08A0 itself is a hand unit). Destroys the
// global boot object at ${s1}: restores the three base vtables at +8, frees
// the +4 buffer with the allocator selected by the +0xC kind (0/1/2 ->
// ${s5}/${s6}/${s7}), clears +4 and +0, frees the object through ${s6} and
// clears the global slot. Traced from the asm of fn_1_1B99C0.
#include "rel/twins.h"

extern "C" {
extern void* ${s1};
extern void* ${s2};
extern void* ${s3};
extern void* ${s4};
void ${s5}(void* p);
void ${s6}(void* p);
void ${s7}(void* p);

void ${name}(void) {
    char* obj = (char*)${s1};
    if (obj != 0) {
        *(void**)(obj + 8) = &${s2};
        *(void**)(obj + 8) = &${s3};
        *(void**)(obj + 8) = &${s4};
        void* buf = *(void**)(obj + 4);
        if (buf != 0) {
            switch (*(int*)(obj + 0xC)) {
            case 0:
                ${s5}(buf);
                break;
            case 1:
                ${s6}(buf);
                break;
            case 2:
                ${s7}(buf);
                break;
            }
            *(void**)(obj + 4) = 0;
        }
        *(void**)(obj + 0) = 0;
        ${s6}(obj);
        ${s1} = 0;
    }
}
}
