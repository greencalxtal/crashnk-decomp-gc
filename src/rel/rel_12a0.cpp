// REL unit .text 0x12A0..0x2384 (carved from auto/tu_0012a0.cpp):
// fn_1_12A0, the boot-mode step machine. It switches on the mode word at
// lbl_1_bss_28B0+0x60 (0..15) and, per mode, runs the boot services in
// order, tears down the pool holders, re-arms the memory pools through
// fn_1_44EC, and queues the next mode byte from lbl_1_data_488 through
// fn_1_9550.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/rel/rel_12a0.s); every call's arguments were
// traced in the asm. Names are local placeholders: only offsets and call
// targets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern void* lbl_1_bss_28B0; /* boot manager object */
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_43CDC;
extern void** lbl_1_bss_2C318;
extern void** lbl_1_bss_453FC;
extern void** lbl_1_bss_60E68;
extern void** lbl_1_bss_8904;
extern void* lbl_1_bss_11FC8;
extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_1E6F0;
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_48F78;
extern void* lbl_1_bss_53058;
extern void* lbl_1_bss_7178;
extern void* lbl_1_bss_950;
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_B834;
extern u8 lbl_1_bss_D270;
extern u8 lbl_1_bss_D271;
extern char lbl_1_data_488[];

void* fn_1_102288(void* obj);
void fn_1_10267C(void* obj);
void fn_1_10274C(void* obj);
void fn_1_102DA4(void* obj);
void fn_1_102E3C(void* obj);
void fn_1_105E4(void* obj);
void fn_1_106088(void* obj);
void fn_1_10A24C(void* holder, s32 value);
void fn_1_10D200(void* holder, s32 value);
void* fn_1_136A10(void* pool, s32 index);
void fn_1_13A2DC(char* dst, s32 size, const char* fmt, ...);
void* fn_1_14496C();
void fn_1_169420(void* obj);
void fn_1_1C8A20();
void fn_1_1C9B70();
void fn_1_1CE55C();
void fn_1_1D0BCC();
void* fn_1_1D4450();
void fn_1_1D47E8(void* obj);
void fn_1_207E4(void* obj);
void fn_1_20A8C(void* obj);
void fn_1_20AF8(void* obj);
void fn_1_230A30(void* holder, s32 value);
u8 fn_1_2384();
void fn_1_23B30(void* obj);
void fn_1_23BA4(void* obj);
u8 fn_1_23F260(void* obj, s32 ms);
void fn_1_266EC(void* holder, s32 value);
void fn_1_26C48(void* holder);
void fn_1_26D74(void* holder);
void fn_1_271C(void* mgr);
void fn_1_285C(void* mgr);
void fn_1_2A68(void* mgr);
void fn_1_2B954(void* obj);
void fn_1_2D1C(void* mgr);
s32 fn_1_38ABC(void* obj);
void fn_1_39374(void* obj);
void fn_1_3947C(void* obj);
void fn_1_394B0(void* obj);
void fn_1_39530(void* obj);
void fn_1_395A0(void* obj);
void fn_1_396A8(void* obj);
void fn_1_396DC(void* obj);
void fn_1_3979C(void* obj);
void fn_1_397B0(void* obj);
void fn_1_398B8(void* obj);
void fn_1_44EC(void* mgr, s32 mode, s32 flag, const char* name);
void fn_1_4CAB0(void* stream);
void fn_1_5028(void* obj);
void fn_1_5078(void* obj);
void fn_1_69060(void* obj, s32 value);
void fn_1_69170(void* obj, s32 value);
void fn_1_6F94(void* obj);
void fn_1_7D378(void* obj);
void fn_1_7F550(void* obj);
void fn_1_7F84C(void* obj);
u8 fn_1_860C(void* obj);
void fn_1_9214();
void fn_1_938C(s32 value);
void fn_1_9550(void* handle, void* block);
void fn_1_AA124();
void fn_80194FD4();
void* fn_1_AE06C(void* obj);
void fn_1_AE338(void* holder, s32 value);
s32 fn_8003D81C(const char* a, const char* b);

/* Queue the next mode word from the data table on the boot object. */
#define TAIL(off)                                                              \
    do {                                                                       \
        *(s32*)((char*)boot + 0x64) = *(s32*)(lbl_1_data_488 + (off));         \
        fn_1_9550(*(void**)((char*)boot + 0x6C), (char*)boot + 0x5C);          \
    } while (0)

/* Same, but retail reloads the boot global instead of the cached local. */
#define TAIL_RELOAD(off)                                                       \
    do {                                                                       \
        *(s32*)((char*)lbl_1_bss_28B0 + 0x64) =                                \
            *(s32*)(lbl_1_data_488 + (off));                                   \
        fn_1_9550(*(void**)((char*)lbl_1_bss_28B0 + 0x6C),                     \
                  (char*)lbl_1_bss_28B0 + 0x5C);                               \
    } while (0)

/* Queue the secondary byte (offset 0x81) on the boot object. */
#define TAIL_BYTE(off)                                                         \
    do {                                                                       \
        *(u8*)((char*)boot + 0x81) = *(u8*)(lbl_1_data_488 + (off));           \
        fn_1_9550(*(void**)((char*)boot + 0x84), (char*)boot + 0x7C);          \
    } while (0)

/* Release a holder slot: run the release step, free through vtable
 * +0x2C, clear the slot. */
#define DESTROY(slot, fn)                                                      \
    do {                                                                       \
        if ((slot) != NULL) {                                                  \
            void* holder = (slot);                                             \
            void* obj = *(void**)holder;                                       \
            fn(holder, -1);                                                    \
            ((void (*)(void*, void*))(*(void***)obj)[0x2C / 4])(obj, holder);  \
            (slot) = NULL;                                                     \
        }                                                                      \
    } while (0)

void fn_1_12A0(void* mgr) {
    void* boot = lbl_1_bss_28B0;
    void* e78 = lbl_1_bss_E78;

    switch (*(u32*)((char*)boot + 0x60)) {
    case 0:
        if (*(u8*)((char*)e78 + 0x5DC8) == 0) {
            void* pool = fn_1_136A10(*(void**)((char*)mgr + 0x54), 0);
            if (lbl_1_bss_43CDC == NULL) {
                void* made = ((void* (*)(void*, s32))(*(void***)pool)[0x1C / 4])(
                    pool, 0x300);
                lbl_1_bss_43CDC = made != NULL ? fn_1_102288(pool) : made;
            }
            fn_1_1CE55C();
            fn_1_1D0BCC();
            fn_1_1D47E8(lbl_1_bss_53058);
            fn_1_1C8A20();
            fn_1_9214();
            fn_1_69060(lbl_1_bss_16CB0, 0);
            fn_1_207E4(lbl_1_bss_7178);
            fn_1_7D378(lbl_1_bss_1E6F0);
            fn_1_7F550(lbl_1_bss_1ED2C);
            fn_1_1C9B70();
            s32 count = *(s32*)((char*)fn_1_14496C() + 0x10);
            s32 var = 0;
            if ((count > 2) &&
                (fn_8003D81C(lbl_1_data_488 + 0x194,
                              *(char**)(*(char**)((char*)fn_1_14496C() + 0xC) +
                                        0x8)) == 0)) {
                var = 1;
            }
            *(u8*)((char*)mgr + 0xA6C) = (u8)var;
            if ((count > 1) &&
                (fn_8003D81C(lbl_1_data_488 + 0x1A0,
                             *(char**)(*(char**)((char*)fn_1_14496C() + 0xC) +
                                       0x4)) == 0)) {
                fn_1_2A68(mgr);
                TAIL(0x114);
                return;
            }
            fn_1_271C(mgr);
            TAIL(0x118);
            return;
        }
        break;
    case 2:
        if (*(u8*)((char*)e78 + 0x5DC8) == 0) {
            fn_1_10267C(lbl_1_bss_43CDC);
            fn_1_9214();
            fn_1_69060(lbl_1_bss_16CB0, 1);
            fn_1_102E3C(lbl_1_bss_43CDC);
            DESTROY(lbl_1_bss_453FC, fn_1_10A24C);
            fn_1_395A0(lbl_1_bss_B834);
            *(u8*)((char*)boot + 0x16D) = *(u8*)(lbl_1_data_488 + 0x14C);
            fn_1_9550(*(void**)((char*)boot + 0x170), (char*)boot + 0x168);
            TAIL(0x150);
            fn_1_938C(0);
            fn_1_20AF8(lbl_1_bss_7178);
            fn_1_23B30((char*)lbl_1_bss_7178 + 4);
            fn_1_10274C(lbl_1_bss_43CDC);
            return;
        }
        fn_1_10D200(lbl_1_bss_453FC, 0);
        return;
    case 3:
        if (*(u8*)((char*)boot + 0x74) != 0) {
            TAIL(0x154);
            return;
        }
        break;
    case 4:
        fn_1_23BA4((char*)lbl_1_bss_7178 + 4);
        fn_1_10267C(lbl_1_bss_43CDC);
        fn_1_396A8(lbl_1_bss_B834);
        fn_1_69170(lbl_1_bss_16CB0, 1);
        fn_1_105E4(lbl_1_bss_4604);
        if (*(u8*)((char*)boot + 0x74) != 0) {
            fn_1_44EC(mgr, 0, 0, lbl_1_data_488 + 0x214);
            fn_1_169420(lbl_1_bss_48F78);
            if (*(u8*)((char*)boot + 0x80) != 0) {
                DESTROY(lbl_1_bss_8904, fn_1_266EC);
                TAIL_BYTE(0x15C);
            }
            TAIL(0x160);
        } else if (*(u8*)((char*)boot + 0x16C) != 0) {
            fn_1_44EC(mgr, 1, 0, lbl_1_data_488 + 0x214);
            fn_1_44EC(mgr, 0, 0, lbl_1_data_488 + 0x214);
            TAIL(0x164);
        } else {
            fn_1_44EC(mgr, 1, 0, lbl_1_data_488 + 0x214);
            fn_1_7F84C(lbl_1_bss_1ED2C);
            fn_1_44EC(mgr, 0, 0, lbl_1_data_488 + 0x214);
            fn_1_2D1C(mgr);
            TAIL(0x168);
        }
        fn_1_10274C(lbl_1_bss_43CDC);
        return;
    case 5:
        fn_1_44EC(mgr, 1, 1, lbl_1_data_488 + 0x1FC);
        fn_1_20AF8(lbl_1_bss_7178);
        fn_1_23F260(fn_1_1D4450(), 0xBB8);
        fn_1_44EC(mgr, 1, 0, lbl_1_data_488 + 0x1FC);
        fn_1_2A68(mgr);
        TAIL(0x158);
        return;
    case 6:
        if (*(u8*)((char*)e78 + 0x5DC8) == 0) {
            fn_1_9214();
            void* pool = fn_1_136A10(*(void**)((char*)mgr + 0x54), 1);
            if (lbl_1_bss_2C318 == NULL) {
                void* made = ((void* (*)(void*, s32))(*(void***)pool)[0x1C / 4])(
                    pool, 8);
                lbl_1_bss_2C318 = made != NULL ? fn_1_AE06C(pool) : made;
            }
            if (*(u8*)((char*)boot + 0x80) != 0) {
                fn_1_26C48(lbl_1_bss_8904);
            }
            fn_1_397B0(lbl_1_bss_B834);
            fn_1_396DC(lbl_1_bss_B834);
            DESTROY(lbl_1_bss_453FC, fn_1_10A24C);
            TAIL(0x16C);
            fn_1_938C(0);
            fn_1_AA124();
            fn_80194FD4();
            return;
        }
        fn_1_10D200(lbl_1_bss_453FC, 0);
        return;
    case 7:
        if ((fn_1_38ABC(lbl_1_bss_B834) == 0) ||
            (fn_1_38ABC(lbl_1_bss_B834) == 1) ||
            (*(u8*)((char*)boot + 0x74) != 0)) {
            TAIL(0x170);
            return;
        }
        break;
    case 8:
        fn_1_10267C(lbl_1_bss_43CDC);
        fn_1_398B8(lbl_1_bss_B834);
        if (*(u8*)((char*)boot + 0x80) != 0) {
            fn_1_26D74(lbl_1_bss_8904);
        }
        fn_1_5078(lbl_1_bss_950);
        fn_1_10274C(lbl_1_bss_43CDC);
        DESTROY(lbl_1_bss_2C318, fn_1_AE338);
        if (lbl_1_bss_D270 == 0) {
            fn_1_44EC(mgr, 1, 1, lbl_1_data_488 + 0x228);
            fn_1_7F84C(lbl_1_bss_1ED2C);
        }
        fn_1_44EC(mgr, lbl_1_bss_D270, 1, lbl_1_data_488 + 0x228);
        if (lbl_1_bss_D270 != 0) {
            fn_1_285C(mgr);
            TAIL(0x174);
            return;
        }
        if (lbl_1_bss_D271 != 0) {
            fn_1_5028(lbl_1_bss_950);
            fn_1_3979C(lbl_1_bss_B834);
            if (*(u8*)((char*)boot + 0x80) != 0) {
                DESTROY(lbl_1_bss_8904, fn_1_266EC);
                TAIL_BYTE(0x178);
            }
            lbl_1_bss_D271 = 0;
            fn_1_44EC(mgr, 1, 0, lbl_1_data_488 + 0x228);
            fn_1_2A68(mgr);
            TAIL_RELOAD(0x17C);
            return;
        }
        fn_1_2D1C(mgr);
        TAIL(0x180);
        return;
    case 9: {
        fn_1_10267C(lbl_1_bss_43CDC);
        fn_1_5078(lbl_1_bss_950);
        fn_1_398B8(lbl_1_bss_B834);
        if (*(u8*)((char*)boot + 0x80) != 0) {
            fn_1_2B954(lbl_1_bss_967C);
            fn_1_5078(lbl_1_bss_950);
            fn_1_26D74(lbl_1_bss_8904);
        }
        fn_1_10274C(lbl_1_bss_43CDC);
        fn_1_5028(lbl_1_bss_950);
        fn_1_3979C(lbl_1_bss_B834);
        if (*(u8*)((char*)boot + 0x80) != 0) {
            DESTROY(lbl_1_bss_8904, fn_1_266EC);
            TAIL_BYTE(0x184);
        }
        DESTROY(lbl_1_bss_2C318, fn_1_AE338);
        fn_1_44EC(mgr, 1, 0, lbl_1_data_488 + 0x240);
        if (*(u8*)((char*)boot + 0x74) != 0) {
            TAIL(0x188);
            return;
        }
        char buf[0x40];
        fn_1_13A2DC(buf, 0x40, lbl_1_data_488 + 0x258);
        if ((*(u8*)((char*)lbl_1_bss_11FC8 + 5) != 0) &&
            (fn_1_23F260(buf, 0xBB8) == 0) &&
            (fn_1_23F260(lbl_1_data_488 + 0x1D8, 0xBB8) == 0) &&
            (fn_1_23F260(buf, 0xBB8) == 0)) {
            fn_1_44EC(mgr, 0, 0, lbl_1_data_488 + 0x240);
            void* stream = lbl_1_bss_11FC8;
            *(u8*)((char*)stream + 5) = 1;
            *(u8*)((char*)stream + 4) = 0;
            fn_1_4CAB0(stream);
            fn_1_2D1C(mgr);
            TAIL(0x18C);
            return;
        }
        fn_1_2A68(mgr);
        TAIL_RELOAD(0x190);
        return;
    }
    case 10:
        if (*(u8*)((char*)e78 + 0x5DC8) == 0) {
            fn_1_9214();
            fn_1_39374(lbl_1_bss_B834);
            TAIL(0x11C);
            fn_1_938C(0);
            fn_1_20A8C(lbl_1_bss_7178);
            return;
        }
        break;
    case 11:
        if (*(u8*)((char*)boot + 0x74) != 0) {
            TAIL(0x120);
            return;
        }
        break;
    case 12: {
        if ((*(u8*)((char*)e78 + 0x5DC8) == 0) && (fn_1_860C(e78) != 0)) {
            fn_1_6F94(e78);
            return;
        }
        if (*(u8*)((char*)e78 + 0x5DC8) == 0) {
            fn_1_102DA4(lbl_1_bss_43CDC);
            fn_1_9214();
            fn_1_3947C(lbl_1_bss_B834);
            fn_1_105E4(lbl_1_bss_4604);
            fn_1_44EC(mgr, 1, 0, lbl_1_data_488 + 0x1AC);
            if (*(u8*)((char*)boot + 0x74) != 0) {
                fn_1_44EC(mgr, 1, 0, lbl_1_data_488 + 0x1AC);
                fn_1_169420(lbl_1_bss_48F78);
                TAIL(0x124);
                return;
            }
            if (fn_1_2384() != 0) {
                fn_1_44EC(mgr, 1, 0, lbl_1_data_488 + 0x1AC);
                fn_1_20AF8(lbl_1_bss_7178);
                fn_1_23F260(lbl_1_data_488 + 0x1C4, 0x7FFFFFFF);
                char buf[0x40];
                fn_1_13A2DC(buf, 0x40, lbl_1_data_488 + 0x1D0);
                if (fn_1_23F260(buf, 0x36B0) == 0) {
                    fn_1_44EC(mgr, 0, 0, lbl_1_data_488 + 0x1AC);
                    void* stream = lbl_1_bss_11FC8;
                    *(u8*)((char*)stream + 5) = 1;
                    *(u8*)((char*)stream + 4) = 0;
                    fn_1_4CAB0(stream);
                    fn_1_2D1C(mgr);
                    TAIL(0x128);
                    return;
                }
                fn_1_23F260(lbl_1_data_488 + 0x1D8, 0xBB8);
                fn_1_44EC(mgr, 1, 0, lbl_1_data_488 + 0x1AC);
                fn_1_2A68(mgr);
                TAIL(0x12C);
                return;
            }
            fn_1_44EC(mgr, 0, 0, lbl_1_data_488 + 0x1AC);
            fn_1_2D1C(mgr);
            TAIL(0x130);
            return;
        }
        break;
    }
    case 13:
        if (*(u8*)((char*)e78 + 0x5DC8) == 0) {
            fn_1_106088(lbl_1_bss_43CDC);
            DESTROY(lbl_1_bss_453FC, fn_1_10A24C);
            fn_1_69060(lbl_1_bss_16CB0, 1);
            fn_1_10267C(lbl_1_bss_43CDC);
            fn_1_394B0(lbl_1_bss_B834);
            fn_1_10274C(lbl_1_bss_43CDC);
            TAIL(0x134);
            return;
        }
        fn_1_10D200(lbl_1_bss_453FC, 0);
        return;
    case 14:
        if (*(u8*)((char*)boot + 0x74) != 0) {
            TAIL(0x138);
            return;
        }
        break;
    case 15:
        fn_1_10267C(lbl_1_bss_43CDC);
        fn_1_39530(lbl_1_bss_B834);
        DESTROY(lbl_1_bss_60E68, fn_1_230A30);
        fn_1_69170(lbl_1_bss_16CB0, 1);
        fn_1_105E4(lbl_1_bss_4604);
        fn_1_44EC(mgr, 1, 0, lbl_1_data_488 + 0x1E4);
        fn_1_7F84C(lbl_1_bss_1ED2C);
        fn_1_44EC(mgr, 0, 0, lbl_1_data_488 + 0x1E4);
        if (*(u8*)((char*)boot + 0x74) != 0) {
            fn_1_169420(lbl_1_bss_48F78);
            TAIL(0x13C);
        } else {
            lbl_1_bss_D270 = 0;
            if (lbl_1_bss_D271 != 0) {
                fn_1_5028(lbl_1_bss_950);
                fn_1_3979C(lbl_1_bss_B834);
                if (*(u8*)((char*)boot + 0x80) != 0) {
                    DESTROY(lbl_1_bss_8904, fn_1_266EC);
                    TAIL_BYTE(0x140);
                }
                lbl_1_bss_D271 = 0;
                fn_1_44EC(mgr, 1, 0, lbl_1_data_488 + 0x1E4);
                fn_1_2A68(mgr);
                TAIL_RELOAD(0x144);
            } else {
                fn_1_2D1C(mgr);
                TAIL(0x148);
            }
        }
        fn_1_10274C(lbl_1_bss_43CDC);
        return;
    default:
        break;
    }
}
}
