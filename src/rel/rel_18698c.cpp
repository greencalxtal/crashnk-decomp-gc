// REL unit .text 0x18698C..0x186A98:
//   fn_1_18698C: when either cached word at +0x68/+0x6C differs from
//     the new arguments, recomputes the sub-object at +0x70 through
//     fn_801329B4 and updates the cache; then calls fn_800A6E3C with
//     the second argument and the sub-object. Returns the recompute
//     result, or 1 when unchanged.
//   fn_1_186A08: same pattern at +0xB0/+0xB4 with the float sub-object
//     at +0xB8 through fn_80133494, then copies its four floats to the
//     output struct. Returns the recompute result, or 1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Obj {
    u8 pad00[0x68];
    s32 f68;          // +0x68 cached
    s32 f6C;          // +0x6C cached
    u8 sub70[0xB0 - 0x70];  // +0x70 sub-object
    s32 fB0;          // +0xB0 cached
    s32 fB4;          // +0xB4 cached
    float vB8[4];     // +0xB8 floats
};

struct Vec4 {
    float x, y, z, w;
};

extern "C" s32 fn_801329B4(void* obj, void* sub, s32 valueHi, s32 valueLo);
extern "C" s32 fn_80133494(void* obj, void* sub, long long time);
extern "C" void fn_800A6E3C(s32 arg, void* sub);

extern "C" s32 fn_1_18698C(Obj* obj, s32 arg1, s32 arg2, s32 arg3) {
    s32 result = 1;
    if (((arg3 ^ obj->f6C) | (arg2 ^ obj->f68)) != 0) {
        result = fn_801329B4(obj, obj->sub70, arg2, arg3);
        obj->f6C = arg3;
        obj->f68 = arg2;
    }
    fn_800A6E3C(arg1, obj->sub70);
    return result;
}

extern "C" s32 fn_1_186A08(Obj* obj, Vec4* out, s32 arg2, s32 arg3) {
    s32 result = 1;
    if (((arg3 ^ obj->fB4) | (arg2 ^ obj->fB0)) != 0) {
        result = fn_80133494(obj, obj->vB8, ((long long)arg2 << 32) | (unsigned int)arg3);
        obj->fB4 = arg3;
        obj->fB0 = arg2;
    }
    out->x = obj->vB8[0];
    out->y = obj->vB8[1];
    out->z = obj->vB8[2];
    out->w = obj->vB8[3];
    return result;
}
