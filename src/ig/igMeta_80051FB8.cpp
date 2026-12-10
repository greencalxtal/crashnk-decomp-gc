// Engine unit .text 0x80051FB8..0x8005211C: applies one bit-flagged context
// entry to every distinct meta object of an object list (fn_80051FB8).
#include "ig/ig_object.h"

extern "C" {
void fn_80036DC8(void* out, igS32 bit, igS32 a, igS32 b, igS32 c, igS32 d, igS32 e, igS32 f);
void fn_80036E50(void* out, igS32 value);
}

typedef void* (*GetItemFn)(void* self, igS32 index);
typedef void* (*GetMetaFn)(void* item);
typedef void (*ApplyFn)(void* meta, void* text, igS32 value);

extern "C" void fn_80051FB8(void* object, igS32 bit, igS32 a, igS32 b) {
    igU32 mask = 1U << bit;
    for (igS32 i = 0; i < 0x27; i++) {
        void* item = ((GetItemFn)((void**)*(void**)object)[2])(object, i);
        if (item == 0)
            continue;
        void* meta = ((GetMetaFn)((void**)*(void**)item)[0x134 / 4])(item);
        if (meta == 0)
            continue;
        igS32 found = 0;
        for (igS32 j = 0; j < i; j++) {
            void* other = ((GetItemFn)((void**)*(void**)object)[2])(object, j);
            if (other != 0 && ((GetMetaFn)((void**)*(void**)other)[0x134 / 4])(other) == meta) {
                found = 1;
                break;
            }
        }
        if (found == 0 && (*(igU32*)((char*)meta + 0xC) & 0x2000) &&
            (*(igU32*)((char*)meta + 0x10) & mask)) {
            igS32 zero8 = 0;
            igS32 zeroC = 0;
            char text[0xC0];
            fn_80036DC8(text, bit, a, b, 0, 0, 0, 0);
            ((ApplyFn)((void**)*(void**)meta)[0x5C / 4])(meta, text, -1);
            fn_80036E50(text, -1);
            (void)zero8;
            (void)zeroC;
        }
    }
}
