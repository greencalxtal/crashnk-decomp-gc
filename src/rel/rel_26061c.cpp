// REL unit .text 0x26061C..0x26090C: spring joint
// constructors. Both call fn_1_2348C8(self), stamp
// lbl_1_data_35E30, store bodies at +0x1C/+0x20, vec
// floats at +0x30..+0x4C, params at +0x50..+0x58, flag
// bytes at +0x5C/+0x5D and zeroes +0x60..+0x68, then
// register through fn_1_2A6C20/fn_1_231E50 with ctx
// structs (word bytes 1/3 zeroed; second body in the
// two-body form sets word bit 0x100). Return self.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_35E30[];
extern float lbl_1_rodata_1A338;

struct InsertCtx61C {
    void* p;
    unsigned char b[4];
};

extern "C" {
void* fn_1_26061C(void* self, void* vecB, void* bodyA, void* vecA,
                  s32 comp, s32 ext, f32 p0, f32 p1, f32 p2);
void* fn_1_26076C(void* self, void* bodyA, void* vecA, void* bodyB,
                  void* vecB, s32 comp, s32 ext, f32 p0, f32 p1, f32 p2);
void fn_1_2348C8(void* self);
s32 fn_1_2A6C20(void* item, void* key);
void fn_1_231E50(void* self, void* a, s32 one, void* ctx);
}

extern "C" void* fn_1_26061C(void* self_, void* vecB_, void* bodyA,
                             void* vecA_, s32 comp, s32 ext, f32 p0,
                             f32 p1, f32 p2) {
    char* self = (char*)self_;
    char* vecB = (char*)vecB_;
    char* vecA = (char*)vecA_;
    fn_1_2348C8(self_);
    *(void**)(self + 0) = lbl_1_data_35E30;
    *(void**)(self + 0x1C) = bodyA;
    *(void**)(self + 0x20) = 0;
    *(f32*)(self + 0x30) = *(f32*)(vecA + 0);
    *(f32*)(self + 0x34) = *(f32*)(vecA + 4);
    *(f32*)(self + 0x38) = *(f32*)(vecA + 8);
    *(f32*)(self + 0x3C) = *(f32*)(vecA + 0xC);
    *(f32*)(self + 0x40) = *(f32*)(vecB + 0);
    *(f32*)(self + 0x44) = *(f32*)(vecB + 4);
    *(f32*)(self + 0x48) = *(f32*)(vecB + 8);
    *(f32*)(self + 0x4C) = *(f32*)(vecB + 0xC);
    *(f32*)(self + 0x50) = p0;
    *(f32*)(self + 0x54) = p1;
    *(f32*)(self + 0x58) = p2;
    *(u8*)(self + 0x5C) = (u8)comp;
    *(u8*)(self + 0x5D) = (u8)ext;
    *(f32*)(self + 0x60) = lbl_1_rodata_1A338;
    *(f32*)(self + 0x64) = lbl_1_rodata_1A338;
    *(f32*)(self + 0x68) = lbl_1_rodata_1A338;
    if (fn_1_2A6C20(bodyA, self_) == 0) {
        InsertCtx61C ctx;
        ctx.p = self_;
        ctx.b[1] = 0;
        ctx.b[3] = 0;
        fn_1_231E50((char*)bodyA + 8,
                    *(char**)((char*)bodyA + 0x10) +
                        *(s32*)((char*)bodyA + 0xC) * 8,
                    1, &ctx);
    }
    return self_;
}

extern "C" void* fn_1_26076C(void* self_, void* bodyA, void* vecA_,
                             void* bodyB, void* vecB_, s32 comp, s32 ext,
                             f32 p0, f32 p1, f32 p2) {
    char* self = (char*)self_;
    char* vecA = (char*)vecA_;
    char* vecB = (char*)vecB_;
    fn_1_2348C8(self_);
    *(void**)(self + 0) = lbl_1_data_35E30;
    *(void**)(self + 0x1C) = bodyA;
    *(void**)(self + 0x20) = bodyB;
    *(f32*)(self + 0x30) = *(f32*)(vecA + 0);
    *(f32*)(self + 0x34) = *(f32*)(vecA + 4);
    *(f32*)(self + 0x38) = *(f32*)(vecA + 8);
    *(f32*)(self + 0x3C) = *(f32*)(vecA + 0xC);
    *(f32*)(self + 0x40) = *(f32*)(vecB + 0);
    *(f32*)(self + 0x44) = *(f32*)(vecB + 4);
    *(f32*)(self + 0x48) = *(f32*)(vecB + 8);
    *(f32*)(self + 0x4C) = *(f32*)(vecB + 0xC);
    *(f32*)(self + 0x50) = p0;
    *(f32*)(self + 0x54) = p1;
    *(f32*)(self + 0x58) = p2;
    *(u8*)(self + 0x5C) = (u8)comp;
    *(u8*)(self + 0x5D) = (u8)ext;
    *(f32*)(self + 0x60) = lbl_1_rodata_1A338;
    *(f32*)(self + 0x64) = lbl_1_rodata_1A338;
    *(f32*)(self + 0x68) = lbl_1_rodata_1A338;
    if (fn_1_2A6C20(bodyA, self_) == 0) {
        InsertCtx61C ctx;
        ctx.p = self_;
        ctx.b[1] = 0;
        ctx.b[3] = 0;
        fn_1_231E50((char*)bodyA + 8,
                    *(char**)((char*)bodyA + 0x10) +
                        *(s32*)((char*)bodyA + 0xC) * 8,
                    1, &ctx);
    }
    if (fn_1_2A6C20(bodyB, self_) == 0) {
        InsertCtx61C ctx;
        ctx.p = self_;
        ctx.b[1] = 1;
        ctx.b[3] = 0;
        fn_1_231E50((char*)bodyB + 8,
                    *(char**)((char*)bodyB + 0x10) +
                        *(s32*)((char*)bodyB + 0xC) * 8,
                    1, &ctx);
    }
    return self_;
}
