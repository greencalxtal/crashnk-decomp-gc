// main_rel unit .text 0x1B1714..0x1B1A94 (GUI/front-end): five functions, 896 B.
//
//  fn_1_1B1714 (412 B): reads a record from a stream cursor (+0xC): two 16-byte
//    blocks, 4-byte fields at +0x1C, +0x20 (both branches of the retail
//    `if (this->+0x1C)` read the same bytes), a flag at +0x48 (value == 1), then
//    five 4-byte fields at +0x4C..+0x5C. Each read copies from the cursor and
//    advances it by the size read.
//  fn_1_1B18B0 (36 B): comparator for fn_80077A34, forwards to fn_8003D81C(a, b+4).
//  fn_1_1B18D4 (152 B): looks up a name in the table at bss+0x4D8 (strcmp against
//    the literal first, then fn_80077A34 with stride 0x14); falls back to the
//    defaults at +0x4E8 / +0x4F8.
//  fn_1_1B196C (148 B): copies the name (max 0x64 bytes), cuts it at ".tga" or
//    ".png" and resolves it through fn_1_135B20.
//  fn_1_1B1A00 (148 B): static initializer (.ctors): stores the float limits and
//    zero defaults, then registers the two destructor records.
//
// Offsets, calls and arguments from the retail disassembly. Byte offsets into
// the bss block are kept as byte arithmetic on the object address.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define NULL 0

extern "C" {
void __register_global_object(void*, void*, void*);
void* fn_1_135B20(void* table, const char* key);
void* fn_1_136A10(void*, s32);
void fn_1_1A03F0(void* self, void* stream);
void* fn_1_1BA1BC(void* stream);
int fn_8003D81C(const char* a, const char* b);
u32 fn_80077A34(void* needle, s32 base, s32 count, s32 stride, void* cmp);
void* memcpy(void*, const void*, unsigned long);
int strcmp(const char* a, const char* b);
char* strncpy(char* dst, const char* src, unsigned long n);
char* strstr(const char*, const char*);
void fn_1_40C9C(void);

extern f32 __float_epsilon;
extern f32 __float_max;
extern f32 __float_min;
extern char lbl_1_data_24E64[];
extern char lbl_1_data_24EA0[];
extern char lbl_1_data_24EA8[];
extern char lbl_1_bss_4C6F0[];
extern u32 lbl_1_bss_4CBE8;
extern void* lbl_1_bss_3AEC0;
}

// Stream cursor sits at +0xC of the stream object.
static void read_bytes(void* stream, void* dst, u32 n) {
    u8** cur = (u8**)((u8*)stream + 0xC);
    memcpy(dst, *cur, n);
    *cur += n;
}

extern "C" {

void fn_1_1B1714(void* self, void* stream) {
    u8* obj = (u8*)self;
    s32 flag;

    fn_1_1A03F0(self, stream);
    *(void**)(obj + 0x44) = fn_1_1BA1BC(stream);
    read_bytes(stream, obj + 0x24, 0x10);
    read_bytes(stream, obj + 0x34, 0x10);
    read_bytes(stream, obj + 0x1C, 4);
    if (*(s32*)(obj + 0x1C) != 0) {
        read_bytes(stream, obj + 0x20, 4);
    } else {
        read_bytes(stream, obj + 0x20, 4);
    }
    read_bytes(stream, &flag, 4);
    *(u8*)(obj + 0x48) = (u8)(flag == 1);
    read_bytes(stream, obj + 0x4C, 4);
    read_bytes(stream, obj + 0x50, 4);
    read_bytes(stream, obj + 0x54, 4);
    read_bytes(stream, obj + 0x58, 4);
    read_bytes(stream, obj + 0x5C, 4);
}

int fn_1_1B18B0(const char* a, const char* b) {
    return fn_8003D81C(a, b + 4);
}

s32 fn_1_1B18D4(const char* name) {
    u8* bss = (u8*)lbl_1_bss_4C6F0;
    void* found = NULL;
    u8* tbl;

    if (strcmp(name, lbl_1_data_24E64) == 0) {
        return *(s32*)(bss + 0x4E8);
    }
    tbl = *(u8**)(bss + 0x4D8);
    if (tbl != NULL) {
        found = (void*)fn_80077A34(
            (void*)name, *(s32*)(tbl + 0x4), *(s32*)(tbl + 0x10), 0x14, (void*)fn_1_1B18B0);
    }
    if (found == NULL) {
        return *(s32*)(bss + 0x4F8);
    }
    return *(s32*)found;
}

void* fn_1_1B196C(const char* arg) {
    if (lbl_1_bss_4CBE8 != 0) {
        char name[0x64];
        strncpy(name, arg, 0x64);
        char* cut = strstr(name, lbl_1_data_24EA0);
        if (cut == NULL) {
            cut = strstr(name, lbl_1_data_24EA8);
            if (cut == NULL) {
                goto resolve;
            }
        }
        *cut = 0;
    resolve:
        return fn_1_135B20(*(void**)((u8*)lbl_1_bss_3AEC0 + 0x338), name);
    }
    return NULL;
}

void fn_1_1B1A00(void) {
    u8* bss = (u8*)lbl_1_bss_4C6F0;

    *(f32*)(bss + 0x24C) = __float_epsilon;
    *(f32*)(bss + 0x250) = __float_max;
    *(f32*)(bss + 0x254) = __float_min;
    *(s32*)(bss + 0x4E8) = 0;
    __register_global_object(bss + 0x4E8, (void*)fn_1_40C9C, bss + 0x4DC);
    *(s32*)(bss + 0x4F8) = 0;
    __register_global_object(bss + 0x4F8, (void*)fn_1_40C9C, bss + 0x4EC);
}

}
