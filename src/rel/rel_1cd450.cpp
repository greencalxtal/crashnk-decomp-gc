// REL unit .text 0x1CD450..0x1CD6F8 (auto/tu_1cd450): two teardown functions.
// Offsets: +0x24, +0x58, +0x5C are plain words cleared here; +0x30, +0x34,
// +0x68 are ref-counted objects (count at +4, low 23 bits; the last release
// frees through fn_800590E4); +0x7C..+0x88 is a 4-slot pointer table; +0x3C
// is a list (count at +8, items at +0x10); +0x20, +0x28, +0x2C, +0x34 are
// cleared on the way out.

typedef int s32;

extern "C" {
void fn_1_1CDB88(void* self);
void fn_1_1CE394(void* self);
void fn_1_1CE33C(void* self);
void fn_1_1BE7C0(void* self, s32 slot, s32 flag);
void fn_80151084(void* self, s32 index);
void fn_800590E4(void* p);
}

#define S32(p, o) (*(s32*)((char*)(p) + (o)))
#define PTR(p, o) (*(void**)((char*)(p) + (o)))
#define U8(p, o) (*(unsigned char*)((char*)(p) + (o)))

static void release(void* obj) {
    if (obj) {
        S32(obj, 4) -= 1;
        if (!(S32(obj, 4) & 0x7FFFFF)) fn_800590E4(obj);
    }
}

// Releases every item of the list, then zeroes the item array and the count.
static void clear_list(void* list) {
    s32 count = S32(list, 8);
    for (s32 i = 0; i < count; i++) {
        release(((void**)PTR(list, 0x10))[i]);
    }
    count = S32(list, 8);
    for (s32 i = 0; i < count; i++) {
        ((void**)PTR(list, 0x10))[i] = 0;
    }
    S32(list, 8) = 0;
}

extern "C" void fn_1_1CD450(void* self) {
    fn_1_1CE394(self);
    fn_1_1CDB88(self);
    release(PTR(self, 0x68));
    S32(self, 0x68) = 0;
    S32(self, 0x24) = 0;
    S32(self, 0x58) = 0;
    S32(self, 0x5C) = 0;
    for (s32 i = 0; i < 4; i++) {
        void** slot = (void**)((char*)self + 0x7C + i * 4);
        release(*slot);
        *slot = 0;
    }
    if (U8(self, 0x8C) != 0) {
        for (s32 i = 0; i < 4; i++) {
            fn_1_1BE7C0(self, i, 0);
        }
    }
    release(PTR(self, 0x30));
    S32(self, 0x30) = 0;
    release(PTR(self, 0x34));
    S32(self, 0x34) = 0;
}

extern "C" void fn_1_1CD5AC(void* self) {
    clear_list(PTR(self, 0x3C));
    release(PTR(self, 0x28));
    S32(self, 0x28) = 0;
    release(PTR(self, 0x2C));
    S32(self, 0x2C) = 0;
    S32(self, 0x34) = 0;
    for (s32 i = S32(PTR(self, 0x30), 8) - 1; i >= 0; i--) {
        fn_80151084(self, i);
    }
    fn_1_1CE33C(self);
    S32(self, 0x20) = 0;
}
