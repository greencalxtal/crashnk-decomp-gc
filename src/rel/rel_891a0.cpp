// REL unit .text 0x891A0..0x892BC (fn_1_891A0): finds the insert index for value,
// shifts the rows at and after it up one slot, fills the new row (key, text via
// fn_1_13A2DC from lbl_1_data_F270, value) and sets self+0x1c. Returns the index.
// shortcut: index -1 (value below no threshold) makes the shift run from before
// the table, as retail does; callers are expected to pass a value that finds a slot.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" char* fn_1_892BC(char* self, s32 kind, s32 sub);
extern "C" char* fn_1_8931C(char* self, s32 kind, s32 sub);
extern "C" void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
extern "C" char lbl_1_data_F270[];

extern "C" s32 fn_1_891A0(char* self, s32 kind, s32 sub, s32 key, s32 arg, u32 value) {
    char* table = fn_1_8931C(self, kind, sub);
    s32 idx = 0;
    for (s32 i = 0; i < 5; i++, idx++) {
        if (value < *(u32*)(table + i * 0x18 + 0x14)) goto found;
    }
    idx = -1;
found:
    char* p = fn_1_892BC(self, kind, sub);
    if (idx < 4) {
        s32 off = 0x60;
        for (s32 n = 4 - idx; n > 0; n--, off -= 0x18) {
            u32* dst = (u32*)(p + off);
            u32* src = (u32*)(p + off - 0x18);
            for (s32 w = 0; w < 6; w++) dst[w] = src[w];
        }
    }
    char* rec = p + idx * 0x18;
    *(s32*)rec = key;
    fn_1_13A2DC((u8*)(rec + 4), 0x10, lbl_1_data_F270, arg);
    *(u32*)(rec + 0x14) = value;
    self[0x1c] = 1;
    return idx;
}
