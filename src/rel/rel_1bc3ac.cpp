// REL unit .text 0x1BC3AC..0x1BC588:
//   fn_1_1BC3AC(arg0): when the word at arg0+0x10 is nonzero and
//     fn_1_1A7140() returns 0, calls fn_1_1BBF64(arg0).
//   fn_1_1BC3F4(arg0, arg1, arg2, arg3): holder = fn_1_1A2CC4() (null
//     holder returns 1); scans fn_1_1C022C(holder, i) entries for the
//     first whose +0x60 mask contains bit arg1, installs it into
//     holder+0x3C (igRef assign + fn_1_1BE8E4). Then the current entry:
//     null or vtable slot 23 (+0x5C) byte result nonzero returns 1;
//     else picks the word at +0x68, or +0x6C+arg1*4 when the +0x8C
//     byte is set (0 when arg1 out of [0,4)); when selected nonzero,
//     calls fn_8014B264(arg0+0xC), returns
//     fn_8014B8F4(arg0, arg1, arg2, arg3) after fn_1_1A7054(); else 1.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// register allocation/scheduling differs (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
void* fn_1_1A2CC4();
void* fn_1_1C022C(void* holder, s32 idx);
void fn_1_1BE8E4(void* a);
void fn_800590E4(void* a);
void fn_1_1BBF64(void* a);
u8 fn_1_1A7140(u32 arg);
void fn_1_1A7054();
void fn_8014B264(void* a, u32 b);
s32 fn_8014B8F4(void* a, s32 b, s32 c, s32 d);
}

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Entry {
    u32 pad0;
    u32 refs;      // 0x04
    u8 pad8[0x58];
    u32 mask;      // 0x60
};

struct Holder {
    u8 pad0[0x3C];
    Entry* f3C;  // 0x3C
};

struct Cur {
    void** vt;        // 0x00
    u8 pad4[0x64];
    u32 f68;          // 0x68
    u32 f6C[4];       // 0x6C
    u8 pad7C[0x10];
    u8 b8C;           // 0x8C
};

#ifdef PORT
extern "C" void fn_1_1BC3AC(char* arg0) {
    if (arg0 == 0) {
        return;
    }
    if ((*(u32*)(arg0 + 0x10) != 0) && (fn_1_1A7140(*(u32*)(arg0 + 0x10)) == 0)) {
        fn_1_1BBF64(arg0);
    }
}
#else
extern "C" void fn_1_1BC3AC(char* arg0) {
    if ((*(u32*)(arg0 + 0x10) != 0) && (fn_1_1A7140(*(u32*)(arg0 + 0x10)) == 0)) {
        fn_1_1BBF64(arg0);
    }
}
#endif

extern "C" s32 fn_1_1BC3F4(void* arg0, s32 arg1, s32 arg2, s32 arg3) {
    Holder* holder = (Holder*)fn_1_1A2CC4();
    if (holder != 0) {
        for (s32 i = 0; ; i++) {
            Entry* e = (Entry*)fn_1_1C022C(holder, i);
            if (e == 0) {
                break;
            }
            if ((e->mask != 0) && (((1 << arg1) & e->mask) != 0)) {
                if (e != 0) {
                    e->refs = e->refs + 1;
                }
                RefObj* old = (RefObj*)holder->f3C;
                if (old != 0) {
                    old->refs = old->refs - 1;
                    if ((old->refs & 0x7FFFFF) == 0) {
                        fn_800590E4(old);
                    }
                }
                holder->f3C = e;
                fn_1_1BE8E4(e);
                break;
            }
        }
        Cur* cur = (Cur*)holder->f3C;
        if (cur != 0) {
            if (((u8 (*)(Cur*, s32, s32, s32))cur->vt[0x5C / 4])(cur, arg1, arg2, arg3) != 0) {
                return 1;
            }
            u32 sel;
            if (cur->b8C != 0) {
                if ((arg1 >= 0) && ((u32)arg1 < 4U)) {
                    sel = cur->f6C[arg1];
                } else {
                    sel = 0;
                }
            } else {
                sel = cur->f68;
            }
            if (sel != 0) {
                fn_8014B264(*(void**)((char*)arg0 + 0xC), sel);
                s32 r = fn_8014B8F4(arg0, arg1, arg2, arg3);
                fn_1_1A7054();
                return r;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
