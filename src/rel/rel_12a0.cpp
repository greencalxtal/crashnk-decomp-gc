// REL unit .text 0x12A0..0x2384: fn_1_12A0 (4324 bytes), the boot-state
// step called by fn_1_105C. It switches on the state word at
// lbl_1_bss_28B0+0x60 (cases 0..15; 1 and anything above 15 do nothing)
// and, per state, brings the boot singletons up or down in a fixed order,
// then queues the block at mgr+0x5C (or +0x7C/+0x168) through fn_1_9550
// with the next state (a word at lbl_1_data_488+0x114..., in case order)
// stored at mgr+0x64.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, arguments,
// vtable slots, field offsets and branch structure as retail; mwcc
// schedules and colours registers differently over the 16 cases.
//
// Every call argument was traced in the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_0012a0.s). Notes where m2c lost an
// argument to a leftover register:
// - the release helpers fn_1_10A24C/fn_1_230A30/fn_1_266EC/fn_1_AE338 are
//   called (handle, -1), then vtable slot +0x2C on *(handle) with the
//   handle again, then the global is nulled;
// - case 5's first fn_1_44EC still has arg0 in r3, and its fn_1_23F260
//   takes the return of fn_1_1D4450 (the address of lbl_1_bss_52858);
// - fn_1_102288/fn_1_AE06C take (allocation result, pool object);
// - fn_1_4CAB0 takes only the lbl_1_bss_11FC8 object;
// - case 9 really does test fn_1_23F260(buf, 0xBB8) twice.
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef signed int s32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define DATAOFF(off) ((char*)dat + (off))
#define V1C(obj, size) (((void* (*)(void*, unsigned int))(*(void***)(obj))[0x1C / 4])(obj, size))

extern "C" {
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_453FC;
extern void* lbl_1_bss_60E68;
extern void* lbl_1_bss_8904;
extern void* lbl_1_bss_2C318;
extern void* lbl_1_bss_950;
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_B834;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_7178;
extern void* lbl_1_bss_1E6F0;
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_48F78;
extern void* lbl_1_bss_53058;
extern void* lbl_1_bss_11FC8;
extern u8 lbl_1_bss_D270;
extern u8 lbl_1_bss_D271;
extern char lbl_1_data_488[];

void* fn_1_136A10(void* poolArray, s32 index);
void* fn_1_102288(void* mem, void* pool);
void* fn_1_AE06C(void* mem, void* pool);
void fn_1_10267C(void* obj);
void fn_1_10274C(void* obj);
void fn_1_102DA4(void* obj);
void fn_1_102E3C(void* obj);
void fn_1_105E4(void* obj);
void fn_1_106088(void* obj);
void fn_1_10A24C(void* handle, s32 flag);
void fn_1_10D200(void* handle, u8 flag);
void fn_1_230A30(void* handle, s32 flag);
void fn_1_266EC(void* handle, s32 flag);
void fn_1_AE338(void* handle, s32 flag);
void fn_1_13A2DC(char* dst, s32 size, const char* fmt, ...);
void* fn_1_14496C(void);
void fn_1_169420(void* obj);
void fn_1_1C8A20(void);
void fn_1_1C9B70(void);
void fn_1_1CE55C(void);
void fn_1_1D0BCC(void);
void* fn_1_1D4450(void);
void fn_1_1D47E8(void* obj);
void fn_1_207E4(void* obj);
void fn_1_20A8C(void* obj);
void fn_1_20AF8(void* obj);
u8 fn_1_2384(void);
void fn_1_23B30(void* obj);
void fn_1_23BA4(void* obj);
u8 fn_1_23F260(void* name, s32 limit);
void fn_1_26C48(void* obj);
void fn_1_26D74(void* obj);
void fn_1_271C(void* obj);
void fn_1_285C(void* obj);
void fn_1_2A68(void* obj);
void fn_1_2B954(void* obj);
void fn_1_2D1C(void* obj);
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
void fn_1_44EC(void* mgr, u8 mode, u8 flag, const char* name);
void fn_1_4CAB0(void* obj);
void fn_1_5028(void* obj);
void fn_1_5078(void* obj);
void fn_1_69060(void* obj, s32 flag);
void fn_1_69170(void* obj, s32 flag);
void fn_1_6F94(void* obj);
void fn_1_7D378(void* obj);
void fn_1_7F550(void* obj);
void fn_1_7F84C(void* obj);
u8 fn_1_860C(void* obj);
void fn_1_9214(void);
void fn_1_938C(s32 slot);
void fn_1_9550(void* queue, void* block);
void fn_1_AA124(void);
s32 fn_8003D81C(const char* s1, const char* s2);
void fn_80194FD4(void);
}

// Release one handle global: prep call with -1, vtable +0x2C on the
// pointee with the handle, then null the global.
#define RELEASE(handle, prep)                                       \
    do {                                                            \
        if ((handle) != 0) {                                        \
            void* obj = *(void**)(handle);                          \
            prep((handle), -1);                                     \
            ((void (*)(void*, void*))(*(void***)obj)[0x2C / 4])(obj, (handle)); \
            (handle) = 0;                                           \
        }                                                           \
    } while (0)

// Queue the mgr+0x5C block with the next state from the data table.
#define NEXT(off)                                                   \
    do {                                                            \
        S32(mgr, 0x64) = *(s32*)(dat + (off));                      \
        fn_1_9550(PTR(mgr, 0x6C), (u8*)mgr + 0x5C);                 \
    } while (0)

// Same, but retail reloads lbl_1_bss_28B0 for these stores.
#define NEXTG(off)                                                  \
    do {                                                            \
        void* g = lbl_1_bss_28B0;                                   \
        S32(g, 0x64) = *(s32*)(dat + (off));                        \
        fn_1_9550(PTR(g, 0x6C), (u8*)g + 0x5C);                     \
    } while (0)

// Queue the mgr+0x7C block after setting its +0x81 byte from the table.
#define QUEUE7C(off)                                                \
    do {                                                            \
        U8(mgr, 0x81) = *(u8*)(dat + (off));                        \
        fn_1_9550(PTR(mgr, 0x84), (u8*)mgr + 0x7C);                 \
    } while (0)

extern "C" void fn_1_12A0(void* arg0) {
    void* mgr = lbl_1_bss_28B0;
    void* e78 = lbl_1_bss_E78;
    u8* dat = (u8*)lbl_1_data_488;
    char buf[0x40];

    switch (S32(mgr, 0x60)) {
    case 0:
        if (U8(e78, 0x5DC8) == 0) {
            void* pool = fn_1_136A10(PTR(arg0, 0x54), 0);
            if (lbl_1_bss_43CDC == 0) {
                void* mem = V1C(pool, 0x300);
                void* made = mem;
                if (mem != 0)
                    made = fn_1_102288(mem, pool);
                lbl_1_bss_43CDC = made;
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
            {
                s32 count = S32(fn_1_14496C(), 0x10);
                s32 flag = 0;
                if (count > 2 &&
                    fn_8003D81C(DATAOFF(0x194),
                                 (const char*)PTR(PTR(fn_1_14496C(), 0xC), 8)) == 0)
                    flag = 1;
                U8(arg0, 0xA6C) = (u8)flag;
                if (count > 1 &&
                    fn_8003D81C(DATAOFF(0x1A0),
                                (const char*)PTR(PTR(fn_1_14496C(), 0xC), 4)) == 0) {
                    fn_1_2A68(arg0);
                    NEXT(0x114);
                    return;
                }
            }
            fn_1_271C(arg0);
            NEXT(0x118);
            return;
        }
        break;
    case 10:
        if (U8(e78, 0x5DC8) == 0) {
            fn_1_9214();
            fn_1_39374(lbl_1_bss_B834);
            NEXT(0x11C);
            fn_1_938C(0);
            fn_1_20A8C(lbl_1_bss_7178);
            return;
        }
        break;
    case 11:
        if (U8(mgr, 0x74) != 0) {
            NEXT(0x120);
            return;
        }
        break;
    case 12:
        if (U8(e78, 0x5DC8) == 0 && fn_1_860C(e78) != 0) {
            fn_1_6F94(e78);
            return;
        }
        if (U8(e78, 0x5DC8) == 0) {
            fn_1_102DA4(lbl_1_bss_43CDC);
            fn_1_9214();
            fn_1_3947C(lbl_1_bss_B834);
            fn_1_105E4(lbl_1_bss_4604);
            fn_1_44EC(arg0, 1, 0, DATAOFF(0x1AC));
            if (U8(mgr, 0x74) != 0) {
                fn_1_44EC(arg0, 1, 0, DATAOFF(0x1AC));
                fn_1_169420(lbl_1_bss_48F78);
                NEXT(0x124);
                return;
            }
            if (fn_1_2384() != 0) {
                fn_1_44EC(arg0, 1, 0, DATAOFF(0x1AC));
                fn_1_20AF8(lbl_1_bss_7178);
                fn_1_23F260(DATAOFF(0x1C4), 0x7FFFFFFF);
                fn_1_13A2DC(buf, 0x40, DATAOFF(0x1D0));
                if (fn_1_23F260(buf, 0x36B0) == 0) {
                    void* obj;
                    fn_1_44EC(arg0, 0, 0, DATAOFF(0x1AC));
                    obj = lbl_1_bss_11FC8;
                    U8(obj, 5) = 1;
                    U8(obj, 4) = 0;
                    fn_1_4CAB0(obj);
                    fn_1_2D1C(arg0);
                    NEXT(0x128);
                    return;
                }
                fn_1_23F260(DATAOFF(0x1D8), 0xBB8);
                fn_1_44EC(arg0, 1, 0, DATAOFF(0x1AC));
                fn_1_2A68(arg0);
                NEXT(0x12C);
                return;
            }
            fn_1_44EC(arg0, 0, 0, DATAOFF(0x1AC));
            fn_1_2D1C(arg0);
            NEXT(0x130);
            return;
        }
        break;
    case 13:
        if (U8(e78, 0x5DC8) == 0) {
            fn_1_106088(lbl_1_bss_43CDC);
            RELEASE(lbl_1_bss_453FC, fn_1_10A24C);
            fn_1_69060(lbl_1_bss_16CB0, 1);
            fn_1_10267C(lbl_1_bss_43CDC);
            fn_1_394B0(lbl_1_bss_B834);
            fn_1_10274C(lbl_1_bss_43CDC);
            NEXT(0x134);
            return;
        }
        fn_1_10D200(lbl_1_bss_453FC, 0);
        return;
    case 14:
        if (U8(mgr, 0x74) != 0) {
            NEXT(0x138);
            return;
        }
        break;
    case 15:
        fn_1_10267C(lbl_1_bss_43CDC);
        fn_1_39530(lbl_1_bss_B834);
        RELEASE(lbl_1_bss_60E68, fn_1_230A30);
        fn_1_69170(lbl_1_bss_16CB0, 1);
        fn_1_105E4(lbl_1_bss_4604);
        fn_1_44EC(arg0, 1, 0, DATAOFF(0x1E4));
        fn_1_7F84C(lbl_1_bss_1ED2C);
        fn_1_44EC(arg0, 0, 0, DATAOFF(0x1E4));
        if (U8(mgr, 0x74) != 0) {
            fn_1_169420(lbl_1_bss_48F78);
            NEXT(0x13C);
        } else {
            lbl_1_bss_D270 = 0;
            if (lbl_1_bss_D271 != 0) {
                fn_1_5028(lbl_1_bss_950);
                fn_1_3979C(lbl_1_bss_B834);
                if (U8(mgr, 0x80) != 0) {
                    RELEASE(lbl_1_bss_8904, fn_1_266EC);
                    QUEUE7C(0x140);
                }
                lbl_1_bss_D271 = 0;
                fn_1_44EC(arg0, 1, 0, DATAOFF(0x1E4));
                fn_1_2A68(arg0);
                NEXTG(0x144);
            } else {
                fn_1_2D1C(arg0);
                NEXT(0x148);
            }
        }
        fn_1_10274C(lbl_1_bss_43CDC);
        return;
    case 2:
        if (U8(e78, 0x5DC8) == 0) {
            fn_1_10267C(lbl_1_bss_43CDC);
            fn_1_9214();
            fn_1_69060(lbl_1_bss_16CB0, 1);
            fn_1_102E3C(lbl_1_bss_43CDC);
            RELEASE(lbl_1_bss_453FC, fn_1_10A24C);
            fn_1_395A0(lbl_1_bss_B834);
            U8(mgr, 0x16D) = *(u8*)(dat + 0x14C);
            fn_1_9550(PTR(mgr, 0x170), (u8*)mgr + 0x168);
            NEXT(0x150);
            fn_1_938C(0);
            fn_1_20AF8(lbl_1_bss_7178);
            fn_1_23B30((u8*)lbl_1_bss_7178 + 4);
            fn_1_10274C(lbl_1_bss_43CDC);
            return;
        }
        fn_1_10D200(lbl_1_bss_453FC, 0);
        return;
    case 3:
        if (U8(mgr, 0x74) != 0) {
            NEXT(0x154);
            return;
        }
        break;
    case 5:
        fn_1_44EC(arg0, 1, 1, DATAOFF(0x1FC));
        fn_1_20AF8(lbl_1_bss_7178);
        fn_1_23F260(fn_1_1D4450(), 0xBB8);
        fn_1_44EC(arg0, 1, 0, DATAOFF(0x1FC));
        fn_1_2A68(arg0);
        NEXT(0x158);
        return;
    case 4:
        fn_1_23BA4((u8*)lbl_1_bss_7178 + 4);
        fn_1_10267C(lbl_1_bss_43CDC);
        fn_1_396A8(lbl_1_bss_B834);
        fn_1_69170(lbl_1_bss_16CB0, 1);
        fn_1_105E4(lbl_1_bss_4604);
        if (U8(mgr, 0x74) != 0) {
            fn_1_44EC(arg0, 0, 0, DATAOFF(0x214));
            fn_1_169420(lbl_1_bss_48F78);
            if (U8(mgr, 0x80) != 0) {
                RELEASE(lbl_1_bss_8904, fn_1_266EC);
                QUEUE7C(0x15C);
            }
            NEXT(0x160);
        } else if (U8(mgr, 0x16C) != 0) {
            fn_1_44EC(arg0, 1, 0, DATAOFF(0x214));
            fn_1_44EC(arg0, 0, 0, DATAOFF(0x214));
            NEXT(0x164);
        } else {
            fn_1_44EC(arg0, 1, 0, DATAOFF(0x214));
            fn_1_7F84C(lbl_1_bss_1ED2C);
            fn_1_44EC(arg0, 0, 0, DATAOFF(0x214));
            fn_1_2D1C(arg0);
            NEXT(0x168);
        }
        fn_1_10274C(lbl_1_bss_43CDC);
        return;
    case 6:
        if (U8(e78, 0x5DC8) == 0) {
            void* pool;
            fn_1_9214();
            pool = fn_1_136A10(PTR(arg0, 0x54), 1);
            if (lbl_1_bss_2C318 == 0) {
                void* mem = V1C(pool, 8);
                void* made = mem;
                if (mem != 0)
                    made = fn_1_AE06C(mem, pool);
                lbl_1_bss_2C318 = made;
            }
            if (U8(mgr, 0x80) != 0)
                fn_1_26C48(lbl_1_bss_8904);
            fn_1_397B0(lbl_1_bss_B834);
            fn_1_396DC(lbl_1_bss_B834);
            RELEASE(lbl_1_bss_453FC, fn_1_10A24C);
            NEXT(0x16C);
            fn_1_938C(0);
            fn_1_AA124();
            fn_80194FD4();
            return;
        }
        fn_1_10D200(lbl_1_bss_453FC, 0);
        return;
    case 7:
        if (fn_1_38ABC(lbl_1_bss_B834) == 0 || fn_1_38ABC(lbl_1_bss_B834) == 1 ||
            U8(mgr, 0x74) != 0) {
            NEXT(0x170);
            return;
        }
        break;
    case 8:
        fn_1_10267C(lbl_1_bss_43CDC);
        fn_1_398B8(lbl_1_bss_B834);
        if (U8(mgr, 0x80) != 0)
            fn_1_26D74(lbl_1_bss_8904);
        fn_1_5078(lbl_1_bss_950);
        fn_1_10274C(lbl_1_bss_43CDC);
        RELEASE(lbl_1_bss_2C318, fn_1_AE338);
        if (lbl_1_bss_D270 == 0) {
            fn_1_44EC(arg0, 1, 1, DATAOFF(0x228));
            fn_1_7F84C(lbl_1_bss_1ED2C);
        }
        fn_1_44EC(arg0, lbl_1_bss_D270, 1, DATAOFF(0x228));
        if (lbl_1_bss_D270 != 0) {
            fn_1_285C(arg0);
            NEXT(0x174);
            return;
        }
        if (lbl_1_bss_D271 != 0) {
            fn_1_5028(lbl_1_bss_950);
            fn_1_3979C(lbl_1_bss_B834);
            if (U8(mgr, 0x80) != 0) {
                RELEASE(lbl_1_bss_8904, fn_1_266EC);
                QUEUE7C(0x178);
            }
            lbl_1_bss_D271 = 0;
            fn_1_44EC(arg0, 1, 0, DATAOFF(0x228));
            fn_1_2A68(arg0);
            NEXTG(0x17C);
            return;
        }
        fn_1_2D1C(arg0);
        NEXT(0x180);
        return;
    case 9:
        fn_1_10267C(lbl_1_bss_43CDC);
        fn_1_5078(lbl_1_bss_950);
        fn_1_398B8(lbl_1_bss_B834);
        if (U8(mgr, 0x80) != 0) {
            fn_1_2B954(lbl_1_bss_967C);
            fn_1_5078(lbl_1_bss_950);
            fn_1_26D74(lbl_1_bss_8904);
        }
        fn_1_10274C(lbl_1_bss_43CDC);
        fn_1_5028(lbl_1_bss_950);
        fn_1_3979C(lbl_1_bss_B834);
        if (U8(mgr, 0x80) != 0) {
            RELEASE(lbl_1_bss_8904, fn_1_266EC);
            QUEUE7C(0x184);
        }
        RELEASE(lbl_1_bss_2C318, fn_1_AE338);
        fn_1_44EC(arg0, 1, 0, DATAOFF(0x240));
        if (U8(mgr, 0x74) != 0) {
            NEXT(0x188);
            return;
        }
        fn_1_13A2DC(buf, 0x40, DATAOFF(0x258));
        if (U8(lbl_1_bss_11FC8, 5) != 0 && fn_1_23F260(buf, 0xBB8) == 0 &&
            fn_1_23F260(DATAOFF(0x1D8), 0xBB8) == 0 && fn_1_23F260(buf, 0xBB8) == 0) {
            void* obj;
            fn_1_44EC(arg0, 0, 0, DATAOFF(0x240));
            obj = lbl_1_bss_11FC8;
            U8(obj, 5) = 1;
            U8(obj, 4) = 0;
            fn_1_4CAB0(obj);
            fn_1_2D1C(arg0);
            NEXT(0x18C);
            return;
        }
        fn_1_2A68(arg0);
        NEXTG(0x190);
        return;
    case 1:
        break;
    default:
        break;
    }
}
