// REL unit .text 0x1CD754..0x1CD95C (auto/tu_1cd754): two teardown/reset
// functions over one object. Offsets: +0x28, +0x2C are list pointers (count
// at +8, item array at +0x10); +0x30, +0x34, +0x38 are ref-counted objects
// (count at +4, low 23 bits; the last release frees through fn_800590E4).

typedef int s32;

extern "C" {
void fn_1_1CDB88(void* self);
void fn_800590E4(void* p);
void fn_80151E38(void* object, s32 arg);
}

#define S32(p, o) (*(s32*)((char*)(p) + (o)))
#define PTR(p, o) (*(void**)((char*)(p) + (o)))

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

extern "C" void fn_1_1CD754(void* self) {
    fn_1_1CDB88(self);
    S32(self, 0x28) = 0;
    S32(self, 0x2C) = 0;
    S32(self, 0x30) = 0;
}

extern "C" void fn_1_1CD790(void* self) {
    release(PTR(self, 0x30));
    S32(self, 0x30) = 0;
    release(PTR(self, 0x34));
    S32(self, 0x34) = 0;
    release(PTR(self, 0x38));
    S32(self, 0x38) = 0;
    clear_list(PTR(self, 0x2C));
    clear_list(PTR(self, 0x28));
    fn_80151E38(self, 0);
    S32(self, 0x0C) = 0;
}
