// REL unit .text 0x1C9658..0x1C9874 + .ctors 0x5E8..0x5EC (from tu_1c9658).
//
// fn_1_1C9658(arg0): result=0; for outer in 0..1 (byte offset 0/4):
//   result = search(lbl_1_data_2642C[outer], arg0); if result!=0 break;
//   result = search(lbl_1_data_26434[outer], arg0); if result!=0 break.
//   search(p, arg0): if !p return 0; count = *(p+0x10) (cached);
//   for j<count: entry = (j>=0 && j<*(p+0x10)) ? *(p+4)+j*0x14 : NULL
//   (bounds check reloads +0x10 each iteration; entry+4 is passed
//   even when entry is NULL, i.e. address 4, exactly as retail);
//   if fn_8003D81C(entry+4, arg0) == 0: return *entry (u32 at +0);
//   return 0.
// fn_1_1C97A8(unused, a, b): a/b arrive in r4/r5 (r3 unused);
//   return (*a==*b || strcmp((char*)a+4, (char*)b+4)==0) ? 1 : 0.
// fn_1_1C97FC (static initializer, .ctors entry): obj =
//   &lbl_1_bss_4F1B8; obj+0x278=__float_epsilon, +0x27C=__float_max,
//   +0x280=__float_min; *(u32*)(obj+0x610)=0; __register_global_object
//   (obj+0x610, &fn_1_E6C80, obj+0x604).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
extern void* lbl_1_data_2642C[];
extern void* lbl_1_data_26434[];
extern char lbl_1_bss_4F1B8[];
extern f32 __float_epsilon;
extern f32 __float_max;
extern f32 __float_min;
void fn_1_E6C80(void);
void* __register_global_object(void* object, void* destructor, void* regmem);
s32 fn_8003D81C(void* a, void* b);
s32 strcmp(const char* a, const char* b);
void fn_1_1C97FC(void);
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1C97FC;
#pragma force_active off

static inline u32 search9658(void* p, void* arg0) {
    s32 count;
    s32 j;
    s32 off = 0;

    if (p == 0) {
        return 0;
    }
    count = *(s32*)((char*)p + 0x10);
    for (j = 0; j < count; j++) {
        u32* entry;
        if (j >= 0 && j < *(s32*)((char*)p + 0x10)) {
            entry = (u32*)((char*)*(void**)((char*)p + 4) + off);
        } else {
            entry = 0;
        }
        if (fn_8003D81C((char*)entry + 4, arg0) == 0) {
            return *entry;
        }
        off += 0x14;
    }
    return 0;
}

extern "C" u32 fn_1_1C9658(void* arg0) {
    u32 result = 0;
    s32 outer;

    for (outer = 0; outer < 2; outer++) {
        result = search9658(lbl_1_data_2642C[outer], arg0);
        if (result != 0) {
            break;
        }
        result = search9658(lbl_1_data_26434[outer], arg0);
        if (result != 0) {
            break;
        }
    }
    return result;
}

extern "C" s32 fn_1_1C97A8(s32 unused, u32* a, u32* b) {
    s32 result = 0;

    if (*a == *b || strcmp((char*)a + 4, (char*)b + 4) == 0) {
        result = 1;
    }
    return result;
}

extern "C" void fn_1_1C97FC(void) {
    char* obj = lbl_1_bss_4F1B8;

    *(f32*)(obj + 0x278) = __float_epsilon;
    *(f32*)(obj + 0x27C) = __float_max;
    *(f32*)(obj + 0x280) = __float_min;
    *(u32*)(obj + 0x610) = 0;
    __register_global_object(obj + 0x610, (void*)&fn_1_E6C80, obj + 0x604);
}
