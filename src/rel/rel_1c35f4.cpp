// REL unit .text 0x1C35F4..0x1C3838 (from tu_1c35f4).
//
// fn_1_1C35F4(owner, cb, arg): cb(owner, arg); count = fn_801433C0(owner);
//   for each i<count: item = fn_801433D0(owner, i); if any of
//   fn_8005A5AC(item, *4AB40/*4AB38/*4AB50/*4AB48) low byte != 0 -> cb(item, arg);
//   else if fn_8005A5AC(item, *4AA70) != 0 -> fn_1_1C371C(item, cb, arg).
// fn_1_1C371C(owner, cb, arg): cb(owner, arg); for each entry i:
//   cb(fn_801433D0(owner, i), arg).
// fn_1_1C37A0(self): fn_8001B5E0(self); self+0x90 = fn_80073644(0x40000);
//   memset(self+0x90, 0, 0x40000); self+0x94 = 0.
// fn_1_1C37F0(self): free(self+0x90); self+0x90 = 0; self+0x94 = -1;
//   fn_80058A3C(self).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct Self {
    char pad0[0x90];
    void* f90;  // 0x90
    s32 f94;    // 0x94
};

typedef void (*Callback)(void* self, void* arg);

extern "C" {
extern void* lbl_1_bss_4AA70;
extern void* lbl_1_bss_4AB38;
extern void* lbl_1_bss_4AB40;
extern void* lbl_1_bss_4AB48;
extern void* lbl_1_bss_4AB50;

void fn_8001B5E0(void* self);
void fn_80058A3C(void* self);
u8 fn_8005A5AC(void* a, void* b);
void* fn_80073644(u32 size);
s32 fn_801433C0(void* self);
void* fn_801433D0(void* self, s32 i);
void free(void* p);
void* memset(void* dst, s32 val, u32 n);

void fn_1_1C371C(void* self, Callback cb, void* arg);
}

extern "C" void fn_1_1C35F4(void* self, Callback cb, void* arg) {
    s32 i;
    s32 count;
    void* item;

    cb(self, arg);
    count = fn_801433C0(self);
    for (i = 0; i < count; i++) {
        item = fn_801433D0(self, i);
        if (fn_8005A5AC(item, lbl_1_bss_4AB40) != 0 ||
            fn_8005A5AC(item, lbl_1_bss_4AB38) != 0 ||
            fn_8005A5AC(item, lbl_1_bss_4AB50) != 0 ||
            fn_8005A5AC(item, lbl_1_bss_4AB48) != 0) {
            cb(item, arg);
        } else if (fn_8005A5AC(item, lbl_1_bss_4AA70) != 0) {
            fn_1_1C371C(item, cb, arg);
        }
    }
}

extern "C" void fn_1_1C371C(void* self, Callback cb, void* arg) {
    s32 i;
    s32 count;

    cb(self, arg);
    count = fn_801433C0(self);
    for (i = 0; i < count; i++) {
        cb(fn_801433D0(self, i), arg);
    }
}

extern "C" void fn_1_1C37A0(Self* self) {
    fn_8001B5E0(self);
    self->f90 = fn_80073644(0x40000);
    memset(self->f90, 0, 0x40000);
    self->f94 = 0;
}

extern "C" void fn_1_1C37F0(Self* self) {
    free(self->f90);
    self->f90 = 0;
    self->f94 = -1;
    fn_80058A3C(self);
}
