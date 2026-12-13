// REL unit .text 0x181B8C..0x181E70: element accessors over the
// container at +8 (count at its +8, items at its +0x10) and index at
// +0x10, with the fallback container at +0xC (items at its +0x10,
// 64-byte stride):
//   fn_1_181B8C: out of range -> fn_800A6E3C(arg1, &lbl_802399F0), 1;
//     null element -> fn_800A6E3C(arg1, fallback entry), 1; else the
//     element's slot 0x50 result.
//   fn_1_181C1C: same with fn_800AAAA8 in the null branch, slot 0x58,
//     and 0 when out of range.
//   fn_1_181C9C: slot 0x50 with a 64-byte stack buffer on the first
//     argument, then fn_800AAAA8(arg1, buffer); returns slot result.
//   fn_1_181CF0: out of range -> 0; null element -> fn_800AAAA8 and
//     fn_800A6EFC over the fallback entry, 1; else slot 0x60 result.
//   fn_1_181DA0: slot 0x50 with buffer and two extra arguments, then
//     fn_800AAAA8 and fn_800A6EFC with the third argument.
//   fn_1_181E14: slot 0x68 result, or 0 when out of range/null.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Container {
    u8 pad00[8];
    s32 count;        // +0x08
    u8 pad0C[4];
    void** items;     // +0x10
};

struct Obj {
    u8 pad00[8];
    Container* cont8;   // +0x08
    Container* contC;   // +0x0C
    s32 index;          // +0x10
};

struct Elem {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual s32 slot50(void* arg);                    // +0x50
    virtual void v19();
    virtual s32 slot58();                             // +0x58
    virtual void v21();
    virtual s32 slot60();                             // +0x60
    virtual void v23();
    virtual s32 slot68();                             // +0x68
};

struct Elem3 {
    virtual void w0();
    virtual void w1();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual s32 slot50(void* buf, s32 a, s32 b);      // +0x50
};

extern u8 lbl_802399F0[];
extern "C" void fn_800A6E3C(s32 arg, void* ptr);
extern "C" void fn_800AAAA8(s32 arg, void* ptr);
extern "C" void fn_800A6EFC(void* ptr, s32 arg);

extern "C" s32 fn_1_181B8C(Obj* obj, s32 arg1) {
    Container* cont = obj->cont8;
    s32 idx = obj->index;
    if (idx >= cont->count) {
        fn_800A6E3C(arg1, lbl_802399F0);
        return 1;
    }
    Elem* elem = (Elem*)cont->items[idx];
    if (elem == 0) {
        Container* fb = obj->contC;
        fn_800A6E3C(arg1, (char*)fb->items + (idx << 6));
        return 1;
    }
    return elem->slot50((void*)arg1);
}

extern "C" s32 fn_1_181C1C(Obj* obj, s32 arg1) {
    Container* cont = obj->cont8;
    s32 idx = obj->index;
    if (idx >= cont->count) {
        return 0;
    }
    Elem* elem = (Elem*)cont->items[idx];
    if (elem == 0) {
        Container* fb = obj->contC;
        fn_800AAAA8(arg1, (char*)fb->items + (idx << 6));
        return 1;
    }
    return elem->slot58();
}

extern "C" s32 fn_1_181C9C(Elem* obj, s32 arg1) {
    u8 buf[64];
    s32 result = obj->slot50(buf);
    fn_800AAAA8(arg1, buf);
    return result;
}

extern "C" s32 fn_1_181CF0(Obj* obj, s32 arg1, s32 arg2) {
    Container* cont = obj->cont8;
    s32 idx = obj->index;
    if (idx >= cont->count) {
        return 0;
    }
    Elem* elem = (Elem*)cont->items[idx];
    if (elem == 0) {
        Container* fb = obj->contC;
        char* entry = (char*)fb->items + (idx << 6);
        fn_800AAAA8(arg1, entry);
        fn_800A6EFC(entry, arg2);
        return 1;
    }
    return elem->slot60();
}

extern "C" s32 fn_1_181DA0(Elem3* obj, s32 arg1, s32 arg2, s32 unused, s32 arg4, s32 arg5) {
    u8 buf[64];
    s32 result = obj->slot50(buf, arg4, arg5);
    fn_800AAAA8(arg1, buf);
    fn_800A6EFC(buf, arg2);
    return result;
}

extern "C" s32 fn_1_181E14(Obj* obj) {
    Container* cont = obj->cont8;
    s32 idx = obj->index;
    void* elem = 0;
    if (idx < cont->count) {
        elem = cont->items[idx];
    }
    if (elem == 0) {
        return 0;
    }
    return ((Elem*)elem)->slot68();
}
