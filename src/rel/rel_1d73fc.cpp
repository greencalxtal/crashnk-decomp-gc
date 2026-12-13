// REL unit .text 0x1D73FC..0x1D7844 (from tu_1d73fc).
//
// Both functions take an aligned stack frame in retail (clrlwi/
// subfic/stwux prologue, f31 saved as a double) for a 16-byte local.
//
// fn_1_1D73FC(vec3ptr, arg1): filtered = (arg1 && A5AC(arg1,
//   *lbl_1_bss_53290)) ? arg1 : 0; vec30 = {*(arg0+0), *(arg0+8),
//   *(arg0+4), w} with w never initialized in retail (stored from
//   the incoming f31 register -- left untouched here too);
//   for i < *lbl_1_bss_5361C (reloaded): entry =
//   *( *(filtered+0x1C)+0x10 + i*4 ); if !entry or
//   A5AC(entry, *lbl_1_bss_53260)==0: entry=0; if entry: if
//   *(entry+0x3C)==0: fn_1_1DA200(); tmp = *(entry+0x40); slot =
//   tmp; addref tmp if set; *(entry+0x3C) = fn_1_1D7844(&slot, 0);
//   release slot (reloaded); vec20 = {*172C0, *172C4, *172C4};
//   if fn_1_2BA3D4(*(entry+0x3C), &vec30, &vec20, 0) != 0
//   (four arguments; f1 at the call is the *172C0 load leftover):
//   return *(entry+0x20). Return -1 at the end.
// fn_1_1D75B0(arg0, arg1, arg2): filtered as above from arg1;
//   entry = 0; if arg2 != -1: entry = *( *(filtered+0x1C)+0x10 +
//   arg2*4 ), A5AC-filtered to 0; if entry==0 or *(entry+0x20)
//   != arg2: search loop over filtered->f1C list for the first
//   entry that is non-null, A5AC-passing and *(entry+0x20) !=
//   arg2 (null/filtered entries are skipped); if entry==0:
//   return -1; cur = A5AC(entry, *53260) ? entry : 0 (rechecked);
//   vec30 from arg0 as above; for (i2 = 0; ; i2++): if cur: lazy
//   init cur+0x3C as above; vec20 as above; if
//   fn_1_2BA3D4(*(cur+0x3C), &vec30, &vec20, 0): return
//   *(cur+0x20); children = *(entry+0x28) (the originally selected
//   entry, held in r30 throughout); if i2 < *(children+8): cur =
//   *(children->items + i2*4); continue; return -1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

struct Entry {
    char pad0[0x1C];
    void* f1C;  // 0x1C (list object)
};

extern "C" {
extern void* lbl_1_bss_53290;
extern void* lbl_1_bss_53260;
extern s32 lbl_1_bss_5361C;
extern f32 lbl_1_rodata_172C0;
extern f32 lbl_1_rodata_172C4;
u8 fn_8005A5AC(void* a, void* b);
void fn_800590E4(void* p);
void fn_1_1DA200(void);
u32 fn_1_1D7844(void** a, s32 b);
u8 fn_1_2BA3D4(void* self, void* p4, void* p5, u32 flag);
}

static inline void refAdd(void* p) {
    if (p != 0) {
        ((RefObj*)p)->refs = ((RefObj*)p)->refs + 1;
    }
}

static inline void refRelease(void* p) {
    if (p != 0) {
        RefObj* r = (RefObj*)p;
        r->refs = r->refs - 1;
        if ((r->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline void* filterA5AC(void* p, void* globalVal) {
    if (p != 0 && fn_8005A5AC(p, globalVal) != 0) {
        return p;
    }
    return 0;
}

static inline void lazyInit3C(void* entry) {
    if (*(s32*)((char*)entry + 0x3C) == 0) {
        void* slot;

        fn_1_1DA200();
        slot = *(void**)((char*)entry + 0x40);
        refAdd(slot);
        *(void**)((char*)entry + 0x3C) = (void*)fn_1_1D7844(&slot, 0);
        refRelease(slot);
    }
}

extern "C" s32 fn_1_1D73FC(f32* arg0, void* arg1) {
    void* filtered = filterA5AC(arg1, lbl_1_bss_53290);
    Vec4 vec30;
    s32 i;
    s32 off;

    vec30.x = arg0[0];
    vec30.y = arg0[2];
    vec30.z = arg0[1];
    off = 0;
    for (i = 0; i < lbl_1_bss_5361C; i++) {
        void* list = *(void**)((char*)filtered + 0x1C);
        void* items = *(void**)((char*)list + 0x10);
        void* entry = filterA5AC(*(void**)((char*)items + off),
                             lbl_1_bss_53260);
        if (entry != 0) {
            f32 vec20[3];

            lazyInit3C(entry);
            vec20[1] = lbl_1_rodata_172C4;
            vec20[0] = lbl_1_rodata_172C0;
            vec20[2] = lbl_1_rodata_172C4;
            if (fn_1_2BA3D4(*(void**)((char*)entry + 0x3C), &vec30, vec20, 0) != 0) {
                return *(s32*)((char*)entry + 0x20);
            }
        }
        off += 4;
    }
    return -1;
}

extern "C" s32 fn_1_1D75B0(f32* arg0, void* arg1, s32 arg2) {
    void* filtered = filterA5AC(arg1, lbl_1_bss_53290);
    void* entry = 0;
    void* cur;
    Vec4 vec30;
    s32 i2;
    s32 off2;

    if (arg2 != -1) {
        void* list = *(void**)((char*)filtered + 0x1C);
        void* items = *(void**)((char*)list + 0x10);
        entry = filterA5AC(*(void**)((char*)items + arg2 * 4),
                           lbl_1_bss_53260);
        if (entry != 0 && arg2 == *(s32*)((char*)entry + 0x20)) {
            goto found;
        }
    }
    {
        void* list = *(void**)((char*)filtered + 0x1C);
        s32 i;
        s32 off = 0;

        for (i = 0; i < *(s32*)((char*)list + 8); i++) {
            void* items = *(void**)((char*)list + 0x10);
            void* e = filterA5AC(*(void**)((char*)items + off),
                                 lbl_1_bss_53260);
            entry = e;
            if (e == 0 || arg2 == *(s32*)((char*)e + 0x20)) {
                off += 4;
                continue;
            }
            break;
        }
    }
found:
    if (entry == 0) {
        return -1;
    }
    cur = filterA5AC(entry, lbl_1_bss_53260);
    vec30.x = arg0[0];
    vec30.y = arg0[2];
    vec30.z = arg0[1];
    i2 = 0;
    off2 = 0;
    for (;;) {
        if (cur != 0) {
            f32 vec20[3];

            lazyInit3C(cur);
            vec20[1] = lbl_1_rodata_172C4;
            vec20[0] = lbl_1_rodata_172C0;
            vec20[2] = lbl_1_rodata_172C4;
            if (fn_1_2BA3D4(*(void**)((char*)cur + 0x3C), &vec30, vec20, 0) != 0) {
                return *(s32*)((char*)cur + 0x20);
            }
        }
        {
            void* children = *(void**)((char*)entry + 0x28);
            if (i2 < *(s32*)((char*)children + 8)) {
                void* items = *(void**)((char*)children + 0x10);
                i2++;
                cur = *(void**)((char*)items + off2);
                off2 += 4;
                continue;
            }
        }
        return -1;
    }
}
