// REL unit .text 0x1B98F0..0x1B99C0 (fn_1_1B98F0): lazily creates the
// 0x14-byte singleton object (vtable chain lbl_1_data_25488/2547C/25470
// at its +8, capacity 0x18 at +0, kind 1 at +0xC selecting the
// fn_1_1B8D58(0xC0) array allocation at +4, -1 at +0x10), stores it in
// lbl_1_bss_4DA90 and returns 1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed int s32;

extern "C" {
extern char lbl_1_data_25470[];
extern char lbl_1_data_2547C[];
extern char lbl_1_data_25488[];
extern void* lbl_1_bss_4DA90;
void* fn_1_1B8D58(s32 size);
void* fn_1_1B8D78(s32 size);
void* fn_1_1B8E40(s32 size);
}

struct Obj {
    s32 f0;     // 0x00
    void* f4;   // 0x04
    void* f8;   // 0x08
    s32 fC;     // 0x0C
    s32 f10;    // 0x10
};

extern "C" s32 fn_1_1B98F0() {
    Obj* obj = (Obj*)fn_1_1B8D58(0x14);
    if (obj != 0) {
        obj->f8 = lbl_1_data_25488;
        obj->f0 = 0x18;
        obj->fC = 1;
        switch (obj->fC) {
        case 0: obj->f4 = fn_1_1B8D78(0xC0); break;
        case 1: obj->f4 = fn_1_1B8D58(0xC0); break;
        case 2: obj->f4 = fn_1_1B8E40(0xC0); break;
        }
        obj->f8 = lbl_1_data_2547C;
        obj->f10 = -1;
        obj->f8 = lbl_1_data_25470;
    }
    lbl_1_bss_4DA90 = obj;
    return 1;
}
