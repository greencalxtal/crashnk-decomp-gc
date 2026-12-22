// REL unit .text 0x1002E8..0x1003C4 (HUD): destructor of a HUD element
// (fn_1_ED74C is its base destructor).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" void fn_800590E4(void* p);

struct Rt {
    void** vt;
    u32 rc;
    void release() {
        rc--;
        if ((rc & 0x7FFFFF) == 0)
            fn_800590E4(this);
    }
};

struct Ref {
    Rt* p;
    void release() {
        if (p)
            p->release();
    }
};

struct Elem {
    void* owner;    // 0x00
    void* vt;       // 0x04
    u8 pad08[0xF4 - 8];
    Ref ref;        // 0xF4
    u8 arrayF8[0x38];
};

extern "C" u8 lbl_1_data_155D4[];

extern "C" void fn_80006FAC(void* ptr, void (*dtor)(void*), u32 size, u32 count);
extern "C" void fn_1_FF960(void* p);
extern "C" void fn_1_ED74C(void* self, s32 flag);
extern "C" void fn_80006E00(void* p);

extern "C" Elem* fn_1_1002E8(Elem* self, short flag) {
    if (self) {
        self->vt = lbl_1_data_155D4;
        self->ref.release();
        self->ref.p = 0;
        fn_80006FAC(self->arrayF8, fn_1_FF960, 0x38, 1);
        if (&self->ref) // member destructor's null check
            self->ref.release();
        fn_1_ED74C(self, 0);
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}
