// REL unit .text 0x1CC97C..0x1CD178 (auto/tu_1cabd0): the control-value
// animation (fn_1_1CCA28 steps a float at +8 and eases it toward the target
// in fn_1_1CCBD8), the render-record emitters (fn_1_1CCD08 / fn_1_1CD0A4),
// the static constructor (fn_1_1CD0EC, .ctors at 0x5EC).
//
// Offsets: +4 is a step counter, +8 the float value, +0x14 a sub-object
// (+0x30/+0x34 are record pools), +0x24..+0x30 are vec3 sources.
// lbl_1_bss_4FD90 is the shared tuning block: +0 int, +4/+8/+0xC vec3, +0x14 gain.
// lbl_1_bss_4FD8C is the record pool (+0x2C array, +0x34 next index).
// lbl_1_rodata_17198 is 0.0f; the magic 2^52+2^31 is the int-to-float trick.

typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef unsigned char u8;

extern "C" {
void fn_800590E4(void* p);
void fn_80006E00(void* p);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_800A6EFC(void* m, void* out);
void fn_800A6EE0(void* m, const void* t);
void __register_global_object(void* obj, void* dtor, void* handle);
void fn_1_4C430(void);
void fn_1_1BDF74(void* self);

extern void* lbl_1_bss_84C0;
extern char lbl_1_bss_4FD90[];
extern void* lbl_1_bss_4FD8C;
extern void* lbl_1_bss_4AB40;
extern void* lbl_1_bss_4AACC;
extern void* lbl_1_bss_4AB50;
extern void* lbl_1_bss_4AB48;
extern void* lbl_1_bss_4AA70;
extern char lbl_1_bss_4F7D8[];
extern char lbl_1_data_C10[];
extern char lbl_1_data_BE0[];
extern char lbl_1_data_AAC0[];
extern float __float_epsilon;
extern float __float_max;
extern float __float_min;
}

#define S32(p, o) (*(s32*)((char*)(p) + (o)))
#define U32(p, o) (*(u32*)((char*)(p) + (o)))
#define F32(p, o) (*(f32*)((char*)(p) + (o)))
#define PTR(p, o) (*(void**)((char*)(p) + (o)))

// Release of one reference (count at +4, low 23 bits).
static void release(void* obj) {
    if (obj) {
        S32(obj, 4) -= 1;
        if (!(S32(obj, 4) & 0x7FFFFF)) fn_800590E4(obj);
    }
}

// Fills the next record of the pool with id and the vec3 of src (+0xC..+0x14).
static void push(u32 id, void* src) {
    void* pool = lbl_1_bss_4FD8C;
    s32 index = S32(pool, 0x34);
    void** items = (void**)PTR(pool, 0x2C);
    S32(pool, 0x34) = index + 1;
    void* item = items[index];
    U32(item, 0) = id;
    F32(item, 4) = F32(src, 0xC);
    F32(item, 8) = F32(src, 0x10);
    F32(item, 0xC) = F32(src, 0x14);
}

// Eases the value at +8 toward the target through the shared block (CCBD8 slot 0x74).
#pragma dont_inline on
extern "C" void fn_1_1CCBD8(void* self, f32 value) {
    f32 vec[4];
    void* c = PTR(PTR(PTR(self, 0), 0x20), 0x10);
    vec[0] = F32(lbl_1_bss_4FD90, 4);
    vec[1] = F32(lbl_1_bss_4FD90, 8);
    vec[2] = F32(lbl_1_bss_4FD90, 0xC);
    vec[3] = value;
    void* obj = PTR(c, 0);
    ((void (*)(void*, f32*))(*(void**)((char*)*(void**)obj + 0x74)))(obj, vec);
}
#pragma dont_inline off

// Steps the value at +8 by the time delta, then picks the target (a gain times the value).
extern "C" void fn_1_1CCA28(void* self) {
    if (S32(self, 4) == 0) return;
    void* holder = lbl_1_bss_84C0;
    s32 now = S32(PTR(holder, 8), 8);
    F32(self, 8) = F32(self, 8) - (f32)now;
    if (F32(self, 8) < 0.0f) {
        S32(self, 4) += 1;
        F32(self, 8) = F32(self, 8) + (f32)S32(lbl_1_bss_4FD90, 0);
        if (S32(self, 4) == 3 || F32(self, 8) < 0.0f) {
            S32(self, 4) = 0;
            fn_1_1CCBD8(self, 0.0f);
            return;
        }
    }
    if (S32(self, 4) == 1) {
        f32 d = (f32)S32(lbl_1_bss_4FD90, 0) - F32(self, 8);
        fn_1_1CCBD8(self, F32(lbl_1_bss_4FD90, 0x14) * d);
    } else {
        fn_1_1CCBD8(self, F32(lbl_1_bss_4FD90, 0x14) * F32(self, 8));
    }
}

extern "C" void fn_1_1CCB74(void* self) {
    S32(self, 4) = 1;
    F32(self, 8) = (f32)S32(lbl_1_bss_4FD90, 0);
    fn_1_1CCBD8(self, 0.0f);
}

// Drops the object at +0 (release, then cleared); flag > 0 frees self through fn_80006E00.
extern "C" void* fn_1_1CC97C(void* self, s32 flag) {
    if (self) {
        release(PTR(self, 0));
        PTR(self, 0) = 0;
        if (self) release(PTR(self, 0));
        if ((short)flag > 0) fn_80006E00(self);
    }
    return self;
}

extern "C" void fn_1_1CCC3C(void* self) {
    if (PTR(self, 0)) PTR(self, 0) = 0;
}

// Moves the vec3 at +4..+0xC by the scaled offset from the matrix at +0x20.
#pragma fp_contract off
extern "C" void fn_1_1CCC54(void* self, s32 flag) {
    f32 v[3];
    void* m = (char*)PTR(self, 0) + 0x20;
    fn_800A6EFC(m, v);
    f32 t = (f32)flag;
    v[0] = v[0] + F32(self, 4) * t;
    v[1] = v[1] + F32(self, 8) * t;
    v[2] = v[2] + F32(self, 0xC) * t;
    fn_800A6EE0(m, v);
}
#pragma fp_contract on

// Emits a record for each present source of the object and of its four slots.
extern "C" void fn_1_1CCD08(void* self) {
    if (fn_8005A5AC(self, lbl_1_bss_4AB40)) {
        push(U32(PTR(PTR(self, 0x14), 0x34), 0x10), PTR(self, 0x24));
        return;
    }
    if (fn_8005A5AC(self, lbl_1_bss_4AACC)) {
        if (PTR(self, 0x30)) return;
        if (PTR(self, 0x2C)) push(U32(PTR(PTR(self, 0x14), 0x34), 0x10), PTR(self, 0x2C));
        if (PTR(self, 0x28)) push(U32(PTR(PTR(self, 0x14), 0x30), 0x10), PTR(self, 0x28));
        return;
    }
    if (fn_8005A5AC(self, lbl_1_bss_4AB50)) {
        push(U32(PTR(PTR(self, 0x14), 0x30), 0x10), PTR(self, 0x24));
        return;
    }
    if (fn_8005A5AC(self, lbl_1_bss_4AB48)) {
        push(U32(PTR(self, 0x24), 0x20), PTR(self, 0x24));
        return;
    }
    if (fn_8005A5AC(self, lbl_1_bss_4AA70)) {
        for (s32 i = 0; i < 4; i++) {
            void* slot = PTR(self, 0x7C + i * 4);
            if (!slot) continue;
            if (PTR(slot, 0x2C)) push(U32(PTR(PTR(slot, 0x14), 0x34), 0x10), PTR(slot, 0x2C));
            if (PTR(slot, 0x28)) push(U32(PTR(PTR(slot, 0x14), 0x30), 0x10), PTR(slot, 0x28));
            if (PTR(slot, 0x30)) push(U32(PTR(slot, 0x30), 0x20), PTR(slot, 0x30));
        }
    }
}

extern "C" void fn_1_1CD0A4(void* self) {
    if (fn_8005A5AC(self, lbl_1_bss_4AA70)) fn_1_1BDF74(self);
}

// Static constructor: vtable pointers for the three-level class at +0x5DC,
// the float limits at +0x188..+0x190, then __register_global_object.
extern "C" void fn_1_1CD0EC(void) {
    char* g = lbl_1_bss_4F7D8;
    PTR(g, 0x5DC) = lbl_1_data_C10;
    PTR(g, 0x5DC) = lbl_1_data_BE0;
    F32(g, 0x188) = __float_epsilon;
    F32(g, 0x18C) = __float_max;
    F32(g, 0x190) = __float_min;
    PTR(g, 0x5DC) = lbl_1_data_AAC0;
    S32(g, 0x5E0) = 1;
    S32(g, 0x5E4) = 1;
    __register_global_object(g + 0x5DC, (void*)fn_1_4C430, g + 0x5D0);
}
