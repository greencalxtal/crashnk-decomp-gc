// REL unit .text 0x2AAA98..0x2AAEB4: animation-channel bookkeeping on a
// Havok object with two hkArrays of track pointers (+0x30 and +0x3C), a
// current integer accumulator +0x58, a fractional time +0x5C, a busy byte
// +0x60, a step +0x64, a Havok state object +0x70 and a resolver +0x7C.
//   fn_1_2AAA98: resynchronise (arg = {index, frac}), average the step over
//                the requested count and forward every sample to vtable
//                slot 0x30, then fn_1_2AB768.
//   fn_1_2AAC60: probe the +0x70 state object (fn_1_27B270/27B204/27B30C).
//   fn_1_2AACD0: vtable slot 0x20 + fn_1_27B300 -> fn_1_2A52FC(+0x7C).
//   fn_1_2AAD44: release the old +0x7C resolver (vtable slot 0) and store.
//   fn_1_2AADA4: allocate one of four resolver kinds and install it.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

static inline f32 fabsf(f32 x) { return __fabsf(x); }

struct SampleArg {
    s32 index;  // 0x0
    f32 frac;   // 0x4
};

struct SampleResult {
    u32 w0;   // 0x0
    f32 f4;   // 0x4
    u32 w8;   // 0x8
    f32 fC;   // 0xC
};

// Main object: the virtual layout is pinned by the retail vtable offsets
// (0x20 = the 7th virtual, 0x30 = the 11th).
struct MainObj {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual f32 v20();                    // 0x20
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual SampleResult v30(SampleArg& arg);  // 0x30

    u8 pad04[0x1C];       // 0x04
    f32 f20;              // 0x20
    f32 f24;              // 0x24
    f32 f28;              // 0x28
    f32 f2C;              // 0x2C
    s32 cap30;            // 0x30
    s32 size34;           // 0x34
    void** data38;        // 0x38
    s32 cap3C;            // 0x3C
    s32 size40;           // 0x40
    void** data44;        // 0x44
    u8 pad48[0x10];       // 0x48
    s32 index58;          // 0x58
    f32 time5C;           // 0x5C
    u8 busy60;            // 0x60
    u8 pad61[3];          // 0x61
    f32 step64;           // 0x64
    u8 pad68[8];          // 0x68
    void* state70;        // 0x70
    u8 pad74[8];          // 0x74
    void* resolver7C;     // 0x7C
};

// Resolver: vtable slot 0 at +0x8 (retail calls it with flag 1 on release).
struct Resolver {
    virtual void release(s32 flags);
};

extern "C" {
extern f32 lbl_1_rodata_1C124;   // 1.0f
extern f32 lbl_1_rodata_1C108;   // 0.0f
extern char lbl_1_data_37C24;

s32 fn_1_2AA8D8(MainObj* self);
s32 fn_1_2AA8E0(MainObj* self, s32 index);
void fn_1_2AB768(MainObj* self);
void* fn_1_264330(u32);
void fn_1_265CB8(void*, void*);
double floor(double);
double ceil(double);

void fn_1_27B270(void* p);
void fn_1_27B204(void* p, s32 arg);
void* fn_1_27B30C(void* p);
void* fn_1_27B300(void* p);
void fn_1_2A52FC(void* a, void* b, f32 f);

void* fn_1_236D64(u32 size, s32 align);
void fn_1_2A519C(void* p);
void fn_1_2A4210(void* p);
void fn_1_2A5A9C(void* p);
void fn_1_2A1F60(void* p);
void fn_1_2AAD44(MainObj* self, void* resolver);
}

extern "C" void fn_1_2AAA98(MainObj* self, SampleArg* arg, s32 count) {
    self->step64 = (f32)(arg->index - self->index58) +
                   (arg->frac - self->time5C);
    for (s32 i = 0; i < fn_1_2AA8D8(self); i++) {
        fn_1_2AA8E0(self, i);
        fn_1_2AA8E0(self, i);
    }
    fn_1_265CB8(fn_1_264330((u32)count), (void*)0);
    self->step64 = self->step64 / (f32)count;
    for (s32 j = 0; j < count; j++) {
        f32 t = self->time5C + self->step64;
        s32 index = self->index58;
        if (fabsf(t) >= 1.0f) {
            double integral;
            if (0.0f < t) {
                integral = floor(t);
            } else {
                integral = ceil(t);
            }
            s32 n = (s32)integral;
            t -= (f32)integral;
            index += n;
        }
        SampleArg local;
        SampleResult result;
        local.index = index;
        local.frac = t;
        result.w8 = (u32)index;
        result = self->v30(local);
    }
    fn_1_2AB768(self);
}

extern "C" s32 fn_1_2AAC60(MainObj* self, s32 arg) {
    s32 result = 0;
    if (self->state70 != 0) {
        fn_1_27B270(self->state70);
        fn_1_27B204(self->state70, arg);
        result = *(u32*)((char*)fn_1_27B30C(self->state70) + 4) != 0u;
    }
    return result;
}

extern "C" void fn_1_2AACD0(MainObj* self) {
    if (self->resolver7C != 0 && self->state70 != 0) {
        f32 f = self->v20();
        fn_1_2A52FC(self->resolver7C, fn_1_27B300(self->state70), f);
    }
}

extern "C" void fn_1_2AADA4(MainObj* self, s32 kind) {
    void* object = 0;
    switch (kind) {
    case 0: {
        void* p = fn_1_236D64(0x28, 0xD);
        *(s32*)((char*)p + 4) = 0x28;
        if (p != 0) {
            fn_1_2A519C(p);
            *(void**)p = &lbl_1_data_37C24;
        }
        object = p;
        break;
    }
    case 1: {
        void* p = fn_1_236D64(0x38, 0xD);
        *(s32*)((char*)p + 4) = 0x38;
        if (p != 0) {
            fn_1_2A4210(p);
        }
        object = p;
        break;
    }
    case 2: {
        void* p = fn_1_236D64(0x44, 0xD);
        *(s32*)((char*)p + 4) = 0x44;
        if (p != 0) {
            fn_1_2A5A9C(p);
        }
        object = p;
        break;
    }
    case 3: {
        void* p = fn_1_236D64(0x34, 0xD);
        *(s32*)((char*)p + 4) = 0x34;
        if (p != 0) {
            fn_1_2A1F60(p);
        }
        object = p;
        break;
    }
    default:
        break;
    }
    fn_1_2AAD44(self, object);
}

extern "C" void fn_1_2AAD44(MainObj* self, void* resolver) {
    if (resolver != 0) {
        Resolver* old = (Resolver*)self->resolver7C;
        if (old != 0) {
            if (old != 0) {
                old->release(1);
            }
        }
        self->resolver7C = resolver;
    }
}
