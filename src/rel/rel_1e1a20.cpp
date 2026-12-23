// REL unit .text 0x1E172C..0x1E1A90: list rebuild helpers and a one-time
// global init (fn_1_1E172C, fn_1_1E17E0, fn_1_1E18B4, fn_1_1E1A20).
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern "C" {
extern void* lbl_80239380;
extern int __float_epsilon[];
extern int __float_max[];
extern int __float_min[];
extern u8 lbl_1_bss_551A8[];
void fn_1_111B4(void* self);
void __register_global_object(void* obj, void* dtor, void* handle);
u8 fn_8005A5AC(void* p, void* meta);
void fn_800590E4(void* p);
void* fn_8005A8B4(void* self);
void* fn_1_1DFB34(void* p);
void fn_8005B9F8(void* list, void* value);
void* fn_8005A4DC(void* obj, s32 flag);
void fn_800281F0(void* self, s32 used, s32 size);
}

static inline void* fieldAt(void* o, s32 off) { return *(void**)((u8*)o + off); }
static inline void** dataOf(void* o) { return *(void***)((u8*)o + 0x10); }
static inline s32 countOf(void* o) { return *(s32*)((u8*)o + 8); }

static inline void igRelease(void* p) {
    if (p) {
        u32* rc = (u32*)((u8*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0) fn_800590E4(p);
    }
}
static inline void igAddRef(void* p) {
    if (p) ++*(u32*)((u8*)p + 4);
}
static inline void* keepIf(void* p, void* meta) {
    return (p != 0 && (fn_8005A5AC(p, meta) & 0xFF) != 0) ? p : 0;
}

extern "C" void fn_1_1E172C(void* self, s32 idx);

extern "C" void fn_1_1E17E0(void* self, s32 idx);

extern "C" void fn_1_1E18B4(void* self);

// Copies the float limits into the TU's bss block and registers the global object.
extern "C" void fn_1_1E1A20() {
    u8* b = lbl_1_bss_551A8;
    *(f32*)(b + 0x338) = *(f32*)__float_epsilon;
    *(f32*)(b + 0x33C) = *(f32*)__float_max;
    *(f32*)(b + 0x340) = *(f32*)__float_min;
    *(u32*)(b + 0x370) = 0;
    __register_global_object(b + 0x370, (void*)fn_1_111B4, b + 0x364);
}
