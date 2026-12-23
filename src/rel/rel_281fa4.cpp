// REL unit .text 0x281FA4..0x2820D8: iterate the
// pointer list at arg0+0x1C (count arg0+0x20); for
// each item where slot 0x30 on arg0 returns 0 and the
// AABB at item+0x20..0x38 overlaps arg1+0xE0..0xF8
// (min/max per axis), hit = slot 0x1C(item,arg1) or
// previous result; return early with hit when
// arg1+0x110 byte is set, else the final result.

typedef unsigned char u8;
typedef float f32;

typedef u8 (*Slot30Fn)(void* self, void* item);
typedef u8 (*Slot1CFn)(void* self, void* arg);

extern "C" u8 fn_1_281FA4(char* arg0, char* arg1) {
    u8 result = 0;
    void** p = *(void***)(arg0 + 0x1C);
    void** end = *(void***)(arg0 + 0x1C) +
                 *(int*)(arg0 + 0x20);
    while (p != end) {
        char* item = (char*)*p;
        if (((Slot30Fn*)(*(char**)arg0))[12](arg0, item) == 0 &&
            !( *(f32*)(item + 0x20) > *(f32*)(arg1 + 0xF0)) &&
            !( *(f32*)(item + 0x30) < *(f32*)(arg1 + 0xE0)) &&
            !( *(f32*)(item + 0x24) > *(f32*)(arg1 + 0xF4)) &&
            !( *(f32*)(item + 0x34) < *(f32*)(arg1 + 0xE4)) &&
            !( *(f32*)(item + 0x28) > *(f32*)(arg1 + 0xF8)) &&
            !( *(f32*)(item + 0x38) < *(f32*)(arg1 + 0xE8))) {
            u8 hit = 0;
            if (((Slot1CFn*)(*(char**)item))[7](item, arg1) != 0 ||
                result != 0) {
                hit = 1;
            }
            result = hit;
            if (*(u8*)(arg1 + 0x110) != 0) {
                return hit;
            }
        }
        p += 1;
    }
    return result;
}
