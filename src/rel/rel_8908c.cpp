// REL unit .text 0x8908C..0x89108 (fn_1_8908C): scans a 12-byte-entry name
// table backwards for the key; returns the matching index or -1.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" s32 fn_8003D81C(const char* a, const char* b);

extern "C" s32 fn_1_8908C(char* self, const char* key) {
    char* tab = *(char**)(self + 0x14);
    s32 found = -1;
    for (s32 i = *(s32*)(self + 0x18) - 1; i >= 0; i--) {
        if (fn_8003D81C(key, *(const char**)(tab + i * 12)) == 0) {
            found = i;
            break;
        }
    }
    return found;
}
