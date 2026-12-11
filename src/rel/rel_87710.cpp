// REL unit .text 0x87710..0x87758 (tu_086c20).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): one dispatch.
// fn_1_87710 asks fn_1_8908C for a mode; -1 means "none" and returns 0,
// otherwise the object's +0xC value goes through fn_1_84000.

typedef signed int s32;

extern "C" s32 fn_1_8908C(void* self);
extern "C" s32 fn_1_84000(s32, s32 index);

extern "C" s32 fn_1_87710(void* self) {
    s32 index = fn_1_8908C(self);
    if (index == -1) {
        return 0;
    }
    return fn_1_84000(*(s32*)((char*)self + 0xC), index);
}
