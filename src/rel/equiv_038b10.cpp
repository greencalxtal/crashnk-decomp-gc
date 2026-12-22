// REL unit .text 0x38B10..0x39218 (main_rel auto/tu_038b10): five functions,
// 1800 bytes in total.
//   fn_1_38B10  per-frame state dispatch on the state word at lbl_28B0+0x60,
//               then the active-object walk (same iterator and vtable slots
//               0x10/0x14 as fn_1_26EC8)
//   fn_1_38D74  latches a 3-float vector into lbl_B83C once (flag lbl_B838)
//   fn_1_38DC4  when the flag is set: formats a value from a vtable query into
//               a name and calls fn_1_1031B8 with the latched vector, then
//               clears the flag
//   fn_1_38E74  builds a 0x94-byte parameter block (constants from rodata,
//               the table entries and fn_1_38D74 itself), fills its float and
//               int fields from a record read through fn_1_6EE4 and
//               fn_1_1796E8/fn_1_179734/fn_1_179780/fn_1_1798B0, releases the
//               record, then hands the block to fn_1_1F6E48
//   fn_1_391D8  calls fn_1_1F6EE4 with its argument and stores the argument's
//               low byte at self+0x160
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same call sequence, argument
// values, field offsets, branch conditions and vtable slots, read from the
// retail disassembly build/GCNE7D/main_rel/asm/auto/tu_038b10.s. Register
// allocation, the frame layout and the order of independent stores differ.
// Retail's dead intermediate stores (block+0x8 gets a table pointer and then
// its final value; block+0x90 gets 0 and then fn_1_38D74) are not reproduced:
// every final block word is.
//
// fn_1_38E74 passes only r3 to fn_1_6EE4 in retail; the other argument
// registers it loads before the call are not read by the callee (rel_6ee4.cpp
// reads r3 only), so they are not passed here.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

template <typename T> static inline T& A(void* p, u32 off) { return *(T*)((u8*)p + off); }

extern "C" {
// data and bss words of the module and the retail DOL
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_E78;
extern u32 lbl_1_bss_D26C;
extern u8 lbl_1_bss_B838;
extern f32 lbl_1_bss_B83C[3];
extern s32 lbl_1_data_3DE0;
extern char lbl_1_data_3E14[];
extern char lbl_1_data_3D20[];
extern f32 lbl_1_rodata_142B8;
extern f32 lbl_1_rodata_142BC;
extern f32 lbl_1_rodata_142C0;
extern f32 lbl_1_rodata_142C4;
extern f32 lbl_1_rodata_142C8;
extern f32 lbl_1_rodata_142CC;
extern f32 lbl_1_rodata_142D0;
extern f32 lbl_1_rodata_142D4;
extern f32 lbl_1_rodata_142D8;
extern f32 lbl_1_rodata_142DC;
extern f32 lbl_1_rodata_142E0;
extern f32 lbl_1_rodata_142E4;
extern f32 lbl_1_rodata_142E8;
extern f32 lbl_1_rodata_142EC;
extern f32 lbl_1_rodata_142F0;
extern f32 lbl_1_rodata_142F4;

// callees
void fn_1_3ADDC(void* a);
void fn_1_3F620(void* a);
void fn_1_3FEF4(u32 a);
void fn_1_4EAF4(void* a);
void fn_1_9550(void* a, void* b);
void fn_1_10476C(void* a);
void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
s32 fn_1_1031B8(void* mgr, char* event, f32* pos, s32 a, s32 b, f32 c, f32 d);
void fn_1_1F6E48(void* pool, void* p);
void fn_1_1F6EE4(void* a);
void fn_1_26B3C(void* out, void* container, s32 mask, s32 kind);
void fn_1_269A0(void* out, void* container);
void fn_1_269AC(void* container, void* it);
s32 fn_1_6EE4(void* self, const char* name);
u32 fn_1_1796E8(void* r);
u32 fn_1_179734(void* r);
s32 fn_1_179780(void* r, s32 row, s32 col);
f64 fn_1_1798B0(void* r, s32 row, s32 col);
void fn_1_179630(void* r, s32 flags);
void* fn_8005A8B4(void* self);

void fn_1_38DC4(void* self);
void fn_1_38D74(f32* v);
void fn_1_38B10(void* self);
void fn_1_38E74(void* self, s32 arg1);
void fn_1_391D8(void* self, void* arg);
}

// fn_1_38B10 (0x38B10, 612 bytes): state dispatch, then the active-object walk.
extern "C" void fn_1_38B10(void* self_) {
    u8* self = (u8*)self_;
    u8* st = (u8*)lbl_1_bss_28B0;

    // case order follows the retail jump table targets (0x38B58, 0x38B64,
    // 0x38B70, 0x38B8C): states 11, 3, 14, 7
    switch (A<s32>(st, 0x60)) {
    case 11:
        fn_1_3F620(A<void*>(self, 0x18));
        break;
    case 3:
        fn_1_3ADDC(A<void*>(self, 0x14));
        break;
    case 14:
        fn_1_3FEF4(lbl_1_bss_D26C);
        fn_1_38DC4(self);
        break;
    case 7:
        fn_1_4EAF4(A<void*>(self, 0x15C));
        fn_1_38DC4(self);
        if (A<u8>(st, 0x260) == 0) {
            A<s32>(st, 0x64) = lbl_1_data_3DE0;
            fn_1_9550(A<void*>(st, 0x6C), st + 0x5C);
        }
        break;
    default:
        // 4, 5, 6, 8, 9, 10, 12, 13 and the out-of-table values: nothing
        break;
    }

    if (A<s32>(st, 0x60) == 7) {
        if (A<s32>(st, 0x180) == 5 ||
            (A<s32>(st, 0x180) == 0 && A<s32>(st, 0x184) == 0)) {
            u32 n = A<u32>(A<void*>(lbl_1_bss_84C0, 0x10), 0xC);
            if (n > 0x3E8 && n < 0x44C) {
                fn_1_10476C(lbl_1_bss_43CDC);
            }
            if (n > 0x7D0 && n < 0x834) {
                fn_1_10476C(lbl_1_bss_43CDC);
            }
        }
    }

    lbl_1_bss_B838 = 0;

    // iterator: container, node cursor, filter word, kind byte (fn_1_26B3C)
    u8 q[0x10];
    fn_1_26B3C(q, A<void*>(self, 0x164), -1, 0xFF);
    u8 it[0x10];
    A<u32>(it, 0) = A<u32>(q, 0);
    A<u32>(it, 4) = A<u32>(q, 4);
    A<u32>(it, 8) = A<u32>(q, 8);
    A<u8>(it, 0xC) = A<u8>(q, 0xC);

    for (;;) {
        void* end;
        fn_1_269A0(&end, A<void*>(it, 0));
        if (A<void*>(it, 4) == end) {
            break;
        }
        void* obj = A<void*>(A<void*>(it, 4), 8);
        void** vt = (void**)A<void*>(obj, 4);
        if (((u8 (*)(void*))vt[0x10 / 4])(obj) != 0) {
            void* obj2 = A<void*>(A<void*>(it, 4), 8);
            void** vt2 = (void**)A<void*>(obj2, 4);
            ((void (*)(void*))vt2[0x14 / 4])(obj2);
            fn_1_269AC(A<void*>(self, 0x164), it);
            continue;
        }
        A<void*>(it, 4) = A<void*>(A<void*>(it, 4), 0);
        for (;;) {
            void* end2;
            fn_1_269A0(&end2, A<void*>(it, 0));
            if (A<void*>(it, 4) == end2) {
                break;
            }
            void* obj3 = A<void*>(A<void*>(it, 4), 8);
            u32 filter = A<u32>(it, 8);
            if (filter == 0xFFFFFFFFu) {
                break;
            }
            if ((filter & A<u32>(obj3, 0xC)) != 0) {
                break;
            }
            if (A<u8>(it, 0xC) == A<u8>(obj3, 8)) {
                break;
            }
            A<void*>(it, 4) = A<void*>(A<void*>(it, 4), 0);
        }
    }
}

// fn_1_38D74 (0x38D74, 80 bytes): latch the vector once.
extern "C" void fn_1_38D74(f32* v) {
    if (lbl_1_bss_B838 == 0) {
        lbl_1_bss_B83C[0] = v[0];
        lbl_1_bss_B83C[1] = v[1];
        lbl_1_bss_B83C[2] = v[2];
        lbl_1_bss_B838 = 1;
    }
}

// fn_1_38DC4 (0x38DC4, 176 bytes): flush the latched vector when it is set.
extern "C" void fn_1_38DC4(void* self) {
    (void)self;
    if (lbl_1_bss_B838 != 0) {
        char buf[0x20];
        u8* sub = (u8*)lbl_1_bss_730 + 0x98;
        void** vt = *(void***)sub;
        u32 value = ((u32 (*)(void*, s32))vt[0x14 / 4])(sub, 3);
        fn_1_13A2DC((u8*)buf, 0x20, lbl_1_data_3E14, value);
        fn_1_1031B8(lbl_1_bss_43CDC, buf, lbl_1_bss_B83C, 0, 0,
                    lbl_1_rodata_142B8, lbl_1_rodata_142BC);
        lbl_1_bss_B838 = 0;
    }
}

// fn_1_38E74 (0x38E74, 868 bytes). blk is the retail frame at r1+0x8, 0x94
// bytes: fn_1_1F6E48 takes its address. Offsets below are block offsets
// (retail stack offset - 8); each word holds the value retail leaves there.
extern "C" void fn_1_38E74(void* self, s32 arg1) {
    u8 blk[0x94];
    A<s32>(blk, 0x00) = arg1;
    A<u32>(blk, 0x04) = 0;
    A<void*>(blk, 0x08) = lbl_1_data_3D20 + 0x114;
    A<u8>(blk, 0x0C) = 1;
    A<s32>(blk, 0x10) = 2;
    A<f32>(blk, 0x14) = lbl_1_rodata_142C0;
    A<f32>(blk, 0x18) = lbl_1_rodata_142BC;
    A<f32>(blk, 0x1C) = lbl_1_rodata_142C0;
    A<s32>(blk, 0x20 + 4) = 10;
    A<f32>(blk, 0x20) = lbl_1_rodata_142C4;
    A<s32>(blk, 0x28) = 20;
    A<f32>(blk, 0x2C) = lbl_1_rodata_142C8;
    A<f32>(blk, 0x30) = lbl_1_rodata_142CC;
    A<f32>(blk, 0x34) = lbl_1_rodata_142D0;
    A<f32>(blk, 0x38) = lbl_1_rodata_142D0;
    A<f32>(blk, 0x3C) = lbl_1_rodata_142D4;
    A<f32>(blk, 0x40) = lbl_1_rodata_142D8;
    A<f32>(blk, 0x44) = lbl_1_rodata_142D4;
    A<f32>(blk, 0x48) = lbl_1_rodata_142D8;
    A<f32>(blk, 0x4C) = lbl_1_rodata_142DC;
    A<f32>(blk, 0x50) = lbl_1_rodata_142E0;
    A<f32>(blk, 0x54) = lbl_1_rodata_142E4;
    A<f32>(blk, 0x58) = lbl_1_rodata_142E8;
    A<s32>(blk, 0x5C) = 20;
    A<s32>(blk, 0x60) = 5;
    A<f32>(blk, 0x74) = lbl_1_rodata_142EC;
    A<f32>(blk, 0x78) = lbl_1_rodata_142C8;
    A<f32>(blk, 0x80) = lbl_1_rodata_142F0;
    A<f32>(blk, 0x84) = lbl_1_rodata_142F4;
    A<f32>(blk, 0x88) = lbl_1_rodata_142E0;
    A<f32>(blk, 0x8C) = lbl_1_rodata_142C0;
    A<void*>(blk, 0x90) = (void*)fn_1_38D74;

    void*** reader = (void***)(u32)fn_1_6EE4(lbl_1_bss_E78, (const char*)lbl_1_data_3D20 + 0x128);
    if (reader != 0) {
        u32 kindA = fn_1_1796E8(reader);
        u32 kindB = fn_1_179734(reader);
        if (kindA == 0x11 && kindB == 3) {
            A<s32>(blk, 0x24) = fn_1_179780(reader, 1, 1);
            A<s32>(blk, 0x28) = fn_1_179780(reader, 2, 1);
            A<f32>(blk, 0x2C) = (f32)fn_1_1798B0(reader, 3, 1);
            A<f32>(blk, 0x30) = (f32)fn_1_1798B0(reader, 3, 2);
            A<f32>(blk, 0x34) = (f32)fn_1_1798B0(reader, 4, 1);
            A<f32>(blk, 0x38) = (f32)fn_1_1798B0(reader, 4, 2);
            A<f32>(blk, 0x4C) = (f32)fn_1_1798B0(reader, 5, 1);
            A<f32>(blk, 0x3C) = (f32)fn_1_1798B0(reader, 6, 1);
            f32 six2 = (f32)fn_1_1798B0(reader, 6, 2);
            A<f32>(blk, 0x40) = six2;
            A<f32>(blk, 0x44) = A<f32>(blk, 0x3C);
            A<f32>(blk, 0x48) = six2;
            A<f32>(blk, 0x50) = (f32)fn_1_1798B0(reader, 7, 1);
            A<f32>(blk, 0x54) = (f32)fn_1_1798B0(reader, 8, 1);
            A<s32>(blk, 0x5C) = fn_1_179780(reader, 0xB, 1);
            A<s32>(blk, 0x60) = fn_1_179780(reader, 0xC, 1);
            A<f32>(blk, 0x74) = (f32)fn_1_1798B0(reader, 0xD, 1);
            A<f32>(blk, 0x78) = (f32)fn_1_1798B0(reader, 0xD, 2);
            A<f32>(blk, 0x80) = (f32)fn_1_1798B0(reader, 0xE, 1);
            A<f32>(blk, 0x84) = (f32)fn_1_1798B0(reader, 0xF, 1);
            A<f32>(blk, 0x88) = (f32)fn_1_1798B0(reader, 0x10, 1);
        }
        fn_1_179630(reader, -1);
        void** obj = *(void***)reader;
        void** vt = (void**)obj[0];
        ((void (*)(void*, void*))vt[0x2C / 4])(obj, reader);
    }
    fn_1_1F6E48(fn_8005A8B4((void*)(u32)A<s32>(blk, 0x00)), blk);
}

// fn_1_391D8 (0x391D8, 64 bytes): arm the flag byte at self+0x160.
extern "C" void fn_1_391D8(void* self, void* arg) {
    fn_1_1F6EE4(arg);
    A<u8>(self, 0x160) = (u8)(u32)arg;
}
