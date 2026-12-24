// main_rel unit .text 0x13545C-0x13566C
//
// fn_1_13545C: constructor of a 100-slot list. +0 = a, +4 = lbl_1_data_18858,
// +8/+C = refcounted handles (cleared), +0x10.. = slots, +0x1A0 = count.
// fn_1_135518: calls method 0x2C of +0 on each slot, drops the two handles,
// frees the object when flags (as a halfword) is positive.
// The retail code re-tests +8/+C right after clearing them; those tests are dead
// and are not written here.

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern "C" char lbl_1_data_18858[];
extern "C" void fn_800590E4(void* p);
extern "C" void fn_80006E00(void* p);
extern "C" void* memset(void*, int, unsigned long);

typedef void* (*VMethod)(void* self, void* arg);

// Calls the virtual method at byte offset `off` of obj's vtable.
static void* vcall(void* obj, u32 off, void* arg) {
    char* vt = *(char**)obj;
    return (*(VMethod*)(vt + off))(obj, arg);
}

// Drops one reference (count in the low 23 bits of +4); frees at zero.
static void release_ref(void* p) {
    if (p != 0) {
        FLD(s32, p, 4) -= 1;
        if ((FLD(s32, p, 4) & 0x7FFFFF) == 0)
            fn_800590E4(p);
    }
}

extern "C" void* fn_1_13545C(void* self, void* a) {
    FLD(void*, self, 0) = a;
    FLD(void*, self, 4) = lbl_1_data_18858;
    FLD(void*, self, 8) = 0;
    FLD(void*, self, 0xC) = 0;
    release_ref(FLD(void*, self, 8));
    FLD(void*, self, 8) = 0;
    release_ref(FLD(void*, self, 0xC));
    FLD(void*, self, 0xC) = 0;
    FLD(s32, self, 0x1A0) = 0;
    memset((char*)self + 0x10, 0, 0x190);
    return self;
}

extern "C" void* fn_1_135518(void* self, s32 flags) {
    if (self != 0) {
        FLD(void*, self, 4) = lbl_1_data_18858;
        for (s32 i = 0; i < FLD(s32, self, 0x1A0); i++) {
            void* obj = FLD(void*, self, 0);
            void* slot = FLD(void*, self, 0x10 + 4 * i);
            vcall(obj, 0x2C, slot);
        }
        release_ref(FLD(void*, self, 8));
        FLD(void*, self, 8) = 0;
        release_ref(FLD(void*, self, 0xC));
        FLD(void*, self, 0xC) = 0;
        release_ref(FLD(void*, self, 0xC));
        release_ref(FLD(void*, self, 8));
        if ((s16)flags > 0)
            fn_80006E00(self);
    }
    return self;
}
