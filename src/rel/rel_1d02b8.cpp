// REL unit .text 0x1D02B8..0x1D0AB8 + .ctors 0x5F8..0x5FC (from tu_1d02b8).
//
// fn_1_1D02B8 (static initializer, .ctors entry): obj =
//   &lbl_1_bss_50790 (r31 kept), data = &lbl_1_data_26DB8 (r30 kept).
//   *(obj+0x31C) = __float_epsilon; *(obj+0x320) = __float_max;
//   *(obj+0x324) = __float_min; fn_80007024(obj+0x5CC,
//   &fn_1_1D0B80, 0, 0x94, 4) (five arguments: ptr, ctor, dtor,
//   size, count). Then four (store 0; __register_global_object(
//   obj+off, &dtor, obj+off-0xC)) groups at +0x834/+0x828 (dtor
//   fn_1_4120C), +0x844/+0x838 (fn_1_41198), +0x854/+0x848
//   (fn_1_111B4), +0x864/+0x858 (fn_1_12054). Then 16 blocks:
//   *(obj+0x928+k*8) = data+dataOff[k]; *(obj+0x928+k*8+4) = 0;
//   __register_global_object(obj+0x928+k*8, &fn_1_1D0B04,
//   obj+0x868+k*0xC), with dataOff = 368,370,378,380,38C,398,3A0,
//   3A8,3B0,3B8,3C0,3C8,3D0,3DC,3E4,3E8. Retail also stores each
//   data pointer and a null into adjacent stack slots and then
//   tests/releases the null slot (dead: the slot is initialized
//   to 0 and __register_global_object cannot write it); those
//   dead releases are omitted here, with identical observable
//   stores/calls. Tail: *(obj+0x9B4) = 0; __register_global_object
//   (obj+0x9B4, &fn_1_11974, obj+0x9A8); fn_80007024(obj+0x9C4,
//   &fn_1_1D0AF0, &fn_1_1D0170, 0xC, 8);
//   __register_global_object(0, &fn_1_1D0AB8, obj+0x9B8).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
extern char lbl_1_bss_50790[];
extern char lbl_1_data_26DB8[];
extern f32 __float_epsilon;
extern f32 __float_max;
extern f32 __float_min;
void fn_1_4120C(void);
void fn_1_41198(void);
void fn_1_111B4(void);
void fn_1_12054(void);
void fn_1_11974(void);
void fn_1_1D0B80(void);
void fn_1_1D0AF0(void);
void fn_1_1D0170(void);
void fn_1_1D0AB8(void);
void fn_1_1D0B04(void);
void fn_80007024(void* a, void* b, void* c, s32 d, s32 e);
void* __register_global_object(void* object, void* destructor, void* regmem);
void fn_1_1D02B8(void);
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1D02B8;
#pragma force_active off

static inline void reg02B8(char* obj, char* dataBase, s32 dataOff, s32 destOff,
                            s32 regOff) {
    char* slot = obj + 0x928 + destOff;

    *(void**)slot = dataBase + dataOff;
    *(void**)(slot + 4) = 0;
    __register_global_object(slot, (void*)&fn_1_1D0B04, obj + regOff);
}

extern "C" void fn_1_1D02B8(void) {
    char* obj = lbl_1_bss_50790;
    char* data = lbl_1_data_26DB8;

    *(f32*)(obj + 0x31C) = __float_epsilon;
    *(f32*)(obj + 0x320) = __float_max;
    *(f32*)(obj + 0x324) = __float_min;
    fn_80007024(obj + 0x5CC, (void*)&fn_1_1D0B80, 0, 0x94, 4);
    *(u32*)(obj + 0x834) = 0;
    __register_global_object(obj + 0x834, (void*)&fn_1_4120C, obj + 0x828);
    *(u32*)(obj + 0x844) = 0;
    __register_global_object(obj + 0x844, (void*)&fn_1_41198, obj + 0x838);
    *(u32*)(obj + 0x854) = 0;
    __register_global_object(obj + 0x854, (void*)&fn_1_111B4, obj + 0x848);
    *(u32*)(obj + 0x864) = 0;
    __register_global_object(obj + 0x864, (void*)&fn_1_12054, obj + 0x858);
    reg02B8(obj, data, 0x368, 0x00, 0x868);
    reg02B8(obj, data, 0x370, 0x08, 0x874);
    reg02B8(obj, data, 0x378, 0x10, 0x880);
    reg02B8(obj, data, 0x380, 0x18, 0x88C);
    reg02B8(obj, data, 0x38C, 0x20, 0x898);
    reg02B8(obj, data, 0x398, 0x28, 0x8A4);
    reg02B8(obj, data, 0x3A0, 0x30, 0x8B0);
    reg02B8(obj, data, 0x3A8, 0x38, 0x8BC);
    reg02B8(obj, data, 0x3B0, 0x40, 0x8C8);
    reg02B8(obj, data, 0x3B8, 0x48, 0x8D4);
    reg02B8(obj, data, 0x3C0, 0x50, 0x8E0);
    reg02B8(obj, data, 0x3C8, 0x58, 0x8EC);
    reg02B8(obj, data, 0x3D0, 0x60, 0x8F8);
    reg02B8(obj, data, 0x3DC, 0x68, 0x904);
    reg02B8(obj, data, 0x3E4, 0x70, 0x910);
    reg02B8(obj, data, 0x3E8, 0x78, 0x91C);
    *(u32*)(obj + 0x9B4) = 0;
    __register_global_object(obj + 0x9B4, (void*)&fn_1_11974, obj + 0x9A8);
    fn_80007024(obj + 0x9C4, (void*)&fn_1_1D0AF0, (void*)&fn_1_1D0170, 0xC, 8);
    __register_global_object(0, (void*)&fn_1_1D0AB8, obj + 0x9B8);
}
