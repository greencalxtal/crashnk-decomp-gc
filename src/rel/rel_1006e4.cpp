// REL unit .text 0x1006E4..0x100790 (HUD): destructor of the {owner, ref}
// pair built by fn_1_100448.

typedef unsigned int u32;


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
extern "C" void fn_80006E00(void* p);

struct Ref {
    Rt* p;
    void release() {
        if (p)
            p->release();
    }
};

struct Target {
    void* owner;    // 0x00
    Ref obj;        // 0x04
};

extern "C" Target* fn_1_1006E4(Target* self, short flag) {
    if (self) {
        self->obj.release();
        self->obj.p = 0;
        if (&self->obj) // member destructor's null check
            self->obj.release();
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}
