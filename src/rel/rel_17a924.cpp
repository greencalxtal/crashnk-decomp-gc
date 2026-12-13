// REL unit .text 0x17A924..0x17ABEC:
//   fn_1_17A924 maps its third argument (8 remaps to 4; out-of-range
//     unsigned >6 writes lbl_802339DC to *out and returns) through a
//     fixed table to a code, resolves the object at +0xC of the second
//     argument through the global inner object at lbl_1_bss_49184
//     (slot 0x14) or fn_1_13B96C over lbl_1_bss_49180, stores the
//     result at +0x18, and writes lbl_802339D8/lbl_802339DC to *out
//     by whether it is null. Retail disperses via a jump table in
//     another unit's .data; written as an if-chain here.
//   fn_1_17AA3C calls slot 0x38 on the holder's inner object when
//     present through the holder at +0x18, then clears that holder.
//   fn_1_17AA94 calls fn_80039250, maps a two-byte name ("r\0"->0,
//     "rb"->4, "w\0"->1, "wb"->5, "a\0"->2, "ab"->6, "rw"->3, else
//     returns 0) to a code, calls vtable slot 0x50 of the first
//     argument with (&local, arg, code), and returns the argument
//     when the local equals lbl_802339D8, else 0.
//
// EQUIVALENT: same calls, arguments and stores; the code mapping uses
// an if-chain instead of the retail jump table, and GC/2.7 register
// choices differ in the slot calls.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed long s32;

struct Base {
    void* f0;         // +0x00 (vtable pointer follows at +0x04)
};

struct Inner : Base {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 slot14(void* a, s32 code);            // +0x14
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void slot38(void* holder);                // +0x38
};

typedef void (*Slot50Fn)(void* buf, void* self, s32 code);

struct Obj {
    u8 pad00[0x0C];
    void* f0C;        // +0x0C
    u8 pad10[8];
    void* f18;        // +0x18
};

extern Inner* lbl_1_bss_49184;
extern void* lbl_1_bss_49180;
extern u32 lbl_802339D8;
extern u32 lbl_802339DC;
extern "C" void* fn_1_13B96C(void* a, void* b, s32 code);
extern "C" void fn_80039250(void* a, void* b);

extern "C" void fn_1_17A924(s32* out, Obj* obj, s32 code) {
    if (code == 8) {
        code = 4;
    }
    if ((u32)code > 6) {
        *out = (s32)lbl_802339DC;
        return;
    }
    s32 mapped;
    if (code == 0) {
        mapped = 0x21;
    } else if (code == 1) {
        mapped = 0x31;
    } else if (code == 2) {
        mapped = 6;
    } else if (code == 3) {
        mapped = 0x16;
    } else if (code == 4) {
        mapped = 0x0A;
    } else if (code == 5) {
        mapped = 0x1A;
    } else {
        mapped = 0x23;
    }
    Inner* inner = lbl_1_bss_49184;
    void* result;
    if (inner != 0) {
        result = (void*)inner->slot14(obj->f0C, mapped);
    } else {
        result = fn_1_13B96C(lbl_1_bss_49180, obj->f0C, mapped);
    }
    obj->f18 = result;
    *out = obj->f18 != 0 ? (s32)lbl_802339D8 : (s32)lbl_802339DC;
}

extern "C" void fn_1_17AA3C(Obj* obj) {
    void** holder = (void**)obj->f18;
    if (holder != 0) {
        Inner* inner = (Inner*)*holder;
        if (inner != 0) {
            inner->slot38((void*)holder);
        }
        obj->f18 = 0;
    }
}

extern "C" void* fn_1_17AA94(void* out, void* ctx, const char* name) {
    fn_80039250(out, ctx);
    s32 code;
    if ((s8)name[0] == 0x72 && (s8)name[1] == 0) {
        code = 0;
    } else if ((s8)name[0] == 0x72 && (s8)name[1] == 0x62) {
        code = 4;
    } else if ((s8)name[0] == 0x77 && (s8)name[1] == 0) {
        code = 1;
    } else if ((s8)name[0] == 0x77 && (s8)name[1] == 0x62) {
        code = 5;
    } else if ((s8)name[0] == 0x61 && (s8)name[1] == 0) {
        code = 2;
    } else if ((s8)name[0] == 0x61 && (s8)name[1] == 0x62) {
        code = 6;
    } else if ((s8)name[0] == 0x72 && (s8)name[1] == 0x77) {
        code = 3;
    } else {
        return 0;
    }
    s32 local;
    ((Slot50Fn*)((void**)out)[0])[0x50 / 4](&local, out, code);
    if (local == (s32)lbl_802339D8) {
        return out;
    }
    return 0;
}
