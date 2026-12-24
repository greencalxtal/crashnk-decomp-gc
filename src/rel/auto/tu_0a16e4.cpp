// REL unit .text 0xA16E4-0xA17C0: fn_1_A16E4.
// Sets the four flag bytes at self+0x1c, creates a 0x18-byte child object
// (if the factory returns one), registers it with fn_1_1698D0 and resets
// the two sub-objects at +0x18 / +0x14.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

#define FIELD(T, p, off) (*(T*)((char*)(p) + (off)))
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

typedef void* (*VFnA)(void*, void*);

extern "C" {
extern void* lbl_1_bss_48F78;
extern char lbl_1_data_3790[];

void fn_1_1698D0(void* manager, void* object);
void fn_1_A4008(void* self);
void fn_1_A23F8(void* self);
}

extern "C" void fn_1_A16E4(void* self) {
    for (s32 i = 0; i < 4; i++) {
        ((u8*)self)[0x1c + i] = 1;
    }
    void* obj = FIELD(void*, self, 0);
    void* nw = VCALL(VFnA, obj, 0x1c)(obj, (void*)0x18);
    if (nw != 0) {
        // The stores to +4 for lbl_1_data_1D70 / lbl_1_data_1D54 are overwritten below.
        FIELD(void*, nw, 0) = obj;
        FIELD(s16, nw, 8) = 0xe;
        FIELD(void*, nw, 4) = lbl_1_data_3790;
        FIELD(s32, nw, 0xc) = -1;
        FIELD(u32, nw, 0x10) = 0;
        FIELD(s32, nw, 0x14) = -1;
    }
    fn_1_1698D0(lbl_1_bss_48F78, nw);
    fn_1_A4008(FIELD(void*, self, 0x18));
    fn_1_A23F8(FIELD(void*, self, 0x14));
}
