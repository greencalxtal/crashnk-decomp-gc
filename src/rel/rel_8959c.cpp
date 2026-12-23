// REL unit .text 0x8959C..0x89740 (fn_1_8959C): looks the key up in the dict from
// fn_1_1A23AC; if the entry is flagged, its value names one of three strings
// (F600+0xec/0xf4/0xfc via fn_1_4C084) that picks a float from self+0xc..0x14.
// Otherwise (or when no name matches) self+0x18 takes the rodata default.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" char lbl_1_data_F600[];
extern "C" const float lbl_1_rodata_14AA8;
extern "C" void* fn_1_1A23AC();
extern "C" s32 fn_1_1BB3CC(void* dict, const char* name);
extern "C" void* fn_1_4C084(void* msg);
extern "C" s32 fn_8003D81C(const char* a, const char* b);

extern "C" void fn_1_8959C(char* self) {
    char* base = lbl_1_data_F600;
    char* arr = (char*)fn_1_1A23AC();
    s32 key = fn_1_1BB3CC(arr, base + 0xe0);
    u8 found = 0;
    void* val = 0;
    s32 n = *(s32*)(arr + 0x10);
    char* tab = *(char**)(arr + 4);
    for (s32 i = 0; i < n; i++) {
        char* e = tab + i * 12;
        if (*(s32*)e == key) {
            if (e[8] != 0) {
                val = *(void**)(e + 4);
                found = 1;
            }
            break;
        }
    }
    if (found) {
        const s32 nameOff[3] = {0xec, 0xf4, 0xfc};
        const s32 fieldOff[3] = {0xc, 0x10, 0x14};
        for (s32 k = 0; k < 3; k++) {
            if (fn_8003D81C((const char*)val, (const char*)fn_1_4C084(base + nameOff[k])) == 0) {
                *(f32*)(self + 0x18) = *(f32*)(self + fieldOff[k]);
                self[0x1c] = 1;
                return;
            }
        }
    }
    *(f32*)(self + 0x18) = lbl_1_rodata_14AA8;
    self[0x1c] = 0;
}
