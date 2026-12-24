// main_rel unit .text 0x3634C-0x36B00 (carved from auto/tu_03634c).
//
// fn_1_3634C parses a float out of a "(...)" field of a string and returns
// its bits; fn_1_363CC and fn_1_3640C are small text/name helpers;
// fn_1_364E4 builds the object (allocates the sub-objects and registers
// the callbacks above).
//
// Names are local placeholders: only offsets and call targets are verified.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;
typedef double f64;

#define AT(T, p, o) (*(T*)((char*)(p) + (o)))

extern "C" char* strstr(const char* s, const char* sub);
extern "C" unsigned long strlen(const char* s);
extern "C" void fn_1_13A3B0(char* dst, const char* src, s32 max, s32 n);
extern "C" void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
extern "C" f64 fn_8007CCE8(void* v);
extern "C" s32 fn_8007DEFC(void* v);
extern "C" s32 fn_8003D81C(void* a, void* b);
extern "C" s32 fn_1_AE5EC(void* a, void* b, void* c, s32 d, void* e, void* f, f32 g);
extern "C" void* fn_1_230868(void* mem, void* alloc);
extern "C" s32 fn_1_230BE4(void* obj, void* id);
extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" void* fn_1_8AC70(void* mem, void* alloc);
extern "C" void fn_1_2317B4(void* obj, s32 a, s32 b, s32 c);
extern "C" void fn_1_36E20(void* self, void* obj, void* data, void* alloc, void* cb);
extern "C" void fn_1_37264(void* self, void* obj, void* alloc);
extern "C" void fn_1_37568(void* self, void* obj, void* alloc);

extern "C" char lbl_1_data_39E8[];
extern "C" char lbl_1_data_3C78[];
extern "C" char lbl_1_data_3C7C[];
extern "C" f32 lbl_1_rodata_14258;
extern "C" f32 lbl_1_rodata_1425C;
extern "C" void* lbl_1_bss_1FE10;
extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_48BAC;
extern "C" void* lbl_1_bss_48BB0;
extern "C" void* lbl_1_bss_4A268;
extern "C" void* lbl_1_bss_60E68;
extern "C" void* lbl_1_bss_E78;

// Returns the bits of the float parsed from the text between "(" and ")".
extern "C" u32 fn_1_3634C(char* text) {
    char buf[0x40];
    char* open = strstr(text, lbl_1_data_3C78);
    char* close = strstr(text, lbl_1_data_3C7C);
    fn_1_13A3B0(buf, open + 1, 0x40, (close - open) - 1);
    f32 v = (f32)fn_8007CCE8(buf);
    return *(u32*)&v;
}

extern "C" void fn_1_363CC(char* s) {
    fn_8007DEFC(s + strlen(s) - 2);
}

// exact != 0: first match in list table->+0x8 (the item itself);
// exact == 0: first match in list table->+0x10 (item + 1).
extern "C" void* fn_1_3640C(void* key, u8 exact) {
    void* table = lbl_1_bss_4A268;
    void* list = AT(void*, table, exact ? 0x8 : 0x10);
    void** items = AT(void**, list, 0x10);
    for (s32 i = 0; i < AT(s32, list, 0x8); i++) {
        void* item = items[i];
        if (fn_8003D81C(key, AT(void*, item, 0x8)) == 0) {
            return exact ? item : (char*)item + 1;
        }
    }
    return 0;
}

// Allocator interface: vtable slot at +0x1C.
typedef void* (*AllocFn)(void* self, u32 size);

static void* allocate(void* alloc, u32 size) {
    void** vt = AT(void**, alloc, 0x0);
    return ((AllocFn)vt[7])(alloc, size);
}

// 8-byte link object: owner at +0, zero at +4 (null if the allocation fails).
static void* allocLink(void* alloc) {
    void* p = allocate(alloc, 8);
    if (p != 0) {
        AT(void*, p, 0x0) = alloc;
        AT(u32, p, 0x4) = 0;
    }
    return p;
}

extern "C" void* fn_1_364E4(void* self, void* alloc) {
    AT(void*, self, 0x0) = alloc;
    lbl_1_bss_48BB0 = alloc != 0 ? alloc : lbl_1_bss_48BAC;
    if (lbl_1_bss_60E68 == 0) {
        void* p = allocate(alloc, 0x80);
        if (p != 0) {
            p = fn_1_230868(p, alloc);
        }
        lbl_1_bss_60E68 = p;
    }
    AT(void*, self, 0x4) = lbl_1_bss_60E68;

    void* obj = AT(void*, self, 0x4);
    AT(f32, obj, 0x58) = lbl_1_rodata_14258;
    AT(f32, obj, 0x5C) = lbl_1_rodata_1425C;
    AT(s32, obj, 0x60) = 0x383;
    AT(s32, obj, 0x20) = 1;
    AT(void*, obj, 0x24) = lbl_1_data_39E8 + 0x1A4;
    AT(void*, obj, 0x28) = lbl_1_data_39E8 + 0x21C;
    AT(s32, obj, 0x2C) = 1;

    char name[0x100];
    s32 n = fn_1_AE5EC(AT(void*, lbl_1_bss_28B0, 0x17C), lbl_1_data_39E8 + 0x1A4, obj, 1,
                       &lbl_1_rodata_1425C, obj, lbl_1_rodata_14258);
    fn_1_13A2DC((u8*)name, 0x100, lbl_1_data_39E8 + 0x298, n);
    AT(s32, self, 0x8) = fn_1_230BE4(obj, fn_1_6EE4(lbl_1_bss_E78, name));

    fn_1_2317B4(obj, 1, 1, 1);
    fn_1_2317B4(obj, 1, 3, 2);
    fn_1_2317B4(obj, 1, 4, 2);
    fn_1_2317B4(obj, 1, 5, 2);
    fn_1_2317B4(obj, 1, 6, 2);
    fn_1_2317B4(obj, 1, 8, 1);
    fn_1_2317B4(obj, 1, 8, 8);
    fn_1_2317B4(obj, 1, 0xA, 1);
    fn_1_2317B4(obj, 1, 9, 0xA);
    fn_1_2317B4(obj, 1, 0xD, 1);
    fn_1_2317B4(obj, 1, 0xC, 8);
    fn_1_2317B4(obj, 1, 0xB, 0xA);
    fn_1_2317B4(obj, 1, 0xB, 8);
    fn_1_2317B4(obj, 1, 0xF, 8);
    fn_1_2317B4(obj, 1, 0xF, 0x10);
    fn_1_2317B4(obj, 1, 0x10, 1);
    fn_1_2317B4(obj, 1, 0x10, 8);
    fn_1_2317B4(obj, 1, 0x10, 0x10);

    if (lbl_1_bss_1FE10 == 0) {
        void* p = allocate(alloc, 0x52C);
        if (p != 0) {
            p = fn_1_8AC70(p, alloc);
        }
        lbl_1_bss_1FE10 = p;
    }

    AT(void*, self, 0x10) = allocLink(alloc);
    fn_1_36E20(self, AT(void*, self, 0x10), lbl_1_data_39E8 + 0x2AC, alloc, 0);
    AT(void*, self, 0x14) = allocLink(alloc);
    fn_1_36E20(self, AT(void*, self, 0x14), lbl_1_data_39E8 + 0x2B4, alloc, 0);
    AT(void*, self, 0x18) = allocLink(alloc);
    fn_1_36E20(self, AT(void*, self, 0x18), lbl_1_data_39E8 + 0x2BC, alloc, 0);
    AT(void*, self, 0x1C) = allocLink(alloc);
    fn_1_36E20(self, AT(void*, self, 0x1C), lbl_1_data_39E8 + 0x2C8, alloc, 0);
    AT(void*, self, 0x20) = allocLink(alloc);
    fn_1_36E20(self, AT(void*, self, 0x20), lbl_1_data_39E8 + 0x2D0, alloc, 0);
    AT(void*, self, 0x24) = allocLink(alloc);
    fn_1_36E20(self, AT(void*, self, 0x24), lbl_1_data_39E8 + 0x2DC, alloc, 0);
    AT(void*, self, 0x28) = allocLink(alloc);
    fn_1_36E20(self, AT(void*, self, 0x28), lbl_1_data_39E8 + 0x2E8, alloc, (void*)fn_1_3634C);
    AT(void*, self, 0x2C) = allocLink(alloc);
    fn_1_36E20(self, AT(void*, self, 0x2C), lbl_1_data_39E8 + 0x2F0, alloc, (void*)fn_1_363CC);
    AT(void*, self, 0x30) = allocLink(alloc);
    fn_1_37264(self, AT(void*, self, 0x30), alloc);
    AT(void*, self, 0x34) = allocLink(alloc);
    fn_1_37568(self, AT(void*, self, 0x34), alloc);
    AT(void*, self, 0x38) = allocLink(alloc);
    fn_1_36E20(self, AT(void*, self, 0x38), lbl_1_data_39E8 + 0x2F8, alloc, (void*)fn_1_3640C);

    AT(s32, self, 0xC) = 0;
    return self;
}
