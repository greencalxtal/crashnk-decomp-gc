// REL unit .text 0x48BC4..0x4918C (hot census function, front end): the
// per-frame update of the menu/selection state held in lbl_1_bss_FA88. It
// maintains the four selection slots at +0x51C through fn_1_208DC (the slot
// objects' vtable 0x2C/0x34/0x38/0x3C), moves the active slot (+0x534) into
// the armed one (+0x538), starts and stops the slot transitions, builds the
// option table at +0x548 through fn_1_4B4AC/fn_1_4B37C/fn_1_4B730 and drives
// the sound/state flags of lbl_1_data_98D0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_48BC4: same calls, vtable slots, field offsets and branch structure
//   as retail; mwcc schedules the long selection update differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_048b60.s).

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define VFN(o, slot) ((*(void***)(o))[(slot) / 4])

extern "C" u8 lbl_1_bss_FA88[];
extern "C" u8 lbl_1_data_98D0[];
extern "C" s32 lbl_1_data_9C1C[];
extern "C" s32 lbl_1_rodata_143C8[];
extern "C" void* lbl_1_bss_7178;
extern "C" void* lbl_1_bss_4FD8C;
extern "C" void* lbl_1_bss_84C0;
extern "C" s32 lbl_1_bss_D26C;

extern "C" void* fn_1_208DC(void*, s32);
extern "C" void fn_1_49268(s32);
extern "C" void fn_1_1B1A94(s32);
extern "C" s32 fn_1_1A2C54(void*);
extern "C" void fn_1_1A2E6C(void*, s32);
extern "C" u32 fn_1_1B1AA0(void);
extern "C" void fn_1_416D8(s32, s32);
extern "C" s32 fn_1_4B4AC(void*, s32);
extern "C" s32 fn_1_4B37C(void*, s32);
extern "C" void fn_1_4B730(void*, void*);
extern "C" void fn_1_4B8D4(void*, s32);

extern "C" void fn_1_48BC4(u8 arg0) {
    void* list = lbl_1_bss_7178;
    s32 temp_r23;
    u8 prev;
    s32 i;
    u8 flag;

    U8(lbl_1_bss_FA88, 0x52C) = U8(lbl_1_bss_FA88, 0x52D);
    if (U8(lbl_1_bss_FA88, 0x530) != 0) {
        u8 alive;
        if (lbl_1_bss_4FD8C != 0)
            alive = PTR(lbl_1_bss_4FD8C, 4) != 0;
        else
            alive = 0;
        U8(lbl_1_bss_FA88, 0x530) = alive;
    }

    if (arg0 == 0) {
        int any = 0;
        for (i = 0; i < 4; i++) {
            s32 v = S32(lbl_1_bss_FA88, 0x51C + i * 4);
            if (v != 4) {
                if (v < 4) {
                    if (v >= 2)
                        any = 1;
                }
            } else {
                void* obj = fn_1_208DC(list, i);
                if (((s32 (*)(void*))VFN(obj, 0x2C))(obj) != 0)
                    S32(lbl_1_bss_FA88, 0x51C + i * 4) = 1;
            }
        }
        if (any == 0)
            return;
    } else {
        if (U8(lbl_1_bss_FA88, 0x52D) != 0) {
            if (U8(lbl_1_bss_FA88, 0x56C) != 0) {
                temp_r23 = S32(lbl_1_bss_FA88, 0x534);
                U8(lbl_1_bss_FA88, 0x56C) = 0;
                fn_1_49268(0);
                if (S32(lbl_1_bss_FA88, 0x538) != temp_r23) {
                    S32(lbl_1_bss_FA88, 0x51C + temp_r23 * 4) = 4;
                    if (S32(lbl_1_data_98D0, 0xC0) == 1)
                        fn_1_1B1A94(0xF);
                }
            }
            {
                void* obj = fn_1_208DC(list, S32(lbl_1_bss_FA88, 0x534));
                if (((s32 (*)(void*))VFN(obj, 0x2C))(obj) != 0) {
                    s32 vec[2];
                    int k;
                    vec[0] = S32(lbl_1_rodata_143C8, 0);
                    vec[1] = S32(lbl_1_rodata_143C8, 4);
                    for (k = 0; k < 2; k++) {
                        s32 handle = -1;
                        s32 elem = vec[k];
                        ((void (*)(void*, s32, s32*, s32, s32))VFN(obj, 0x38))(
                            obj, elem, &handle, 0, 0);
                        if (handle != -1) {
                            u32 ret = ((u32 (*)(void*, s32))VFN(obj, 0x34))(
                                obj, elem);
                            if ((s32)ret > 0) {
                                int j;
                                S32(lbl_1_bss_FA88, 0x538) =
                                    S32(lbl_1_bss_FA88, 0x534);
                                for (j = 0; j < 4; j++) {
                                    if (obj == fn_1_208DC(list, j))
                                        S32(lbl_1_bss_FA88, 0x538) = j;
                                }
                                U8(lbl_1_bss_FA88, 0x56C) = 1;
                                return;
                            }
                            break;
                        }
                    }
                }
            }
        }
    }

    {
        int found = 0;
        for (i = 0; i < 4; i++) {
            void* obj = fn_1_208DC(list, i);
            if (((f32 (*)(void*))VFN(obj, 0x3C))(obj) == 0.0f) {
                S32(lbl_1_data_98D0, 0xC4) = i;
                found = 1;
                break;
            }
        }
        (void)found;
    }

    if (U8(lbl_1_bss_FA88, 0x52D) == 0 && S32(lbl_1_data_98D0, 0xC0) == 0) {
        if (fn_1_1A2C54(lbl_1_data_98D0 + 0x16C) != 0) {
            for (i = 0; i < 4; i++)
                S32(lbl_1_bss_FA88, 0x51C + i * 4) = 0;
        } else if (U8(lbl_1_bss_FA88, 0x519) == 0 &&
                   S32(lbl_1_data_98D0, 0xC4) != -1) {
            s32 n = 0;
            for (i = 0; i < 4; i++) {
                s32 v = S32(lbl_1_data_98D0, 0xC4) - n;
                n++;
                S32(lbl_1_bss_FA88, 0x51C + i * 4) = (v == 0);
            }
        }
    }

    prev = U8(lbl_1_bss_FA88, 0x52D);
    for (i = 0; i < 4; i++) {
        s32 v;
        fn_1_208DC(list, i);
        v = S32(lbl_1_bss_FA88, 0x51C + i * 4);
        switch (v) {
        case 4:
            S32(lbl_1_bss_FA88, 0x51C + i * 4) = 1;
            break;
        case 2:
            if (prev == 0)
                S32(lbl_1_bss_FA88, 0x51C + i * 4) = 1;
            break;
        case 3:
            S32(lbl_1_bss_FA88, 0x51C + i * 4) = 1;
            break;
        }
    }

    if (U8(lbl_1_bss_FA88, 0x52D) != 0 && prev != U8(lbl_1_bss_FA88, 0x52D)) {
        if (S32(lbl_1_data_98D0, 0xC0) != 2) {
            U8(lbl_1_bss_FA88, 0x56E) = fn_1_1A2C54(lbl_1_data_98D0 + 0x174);
            S32(lbl_1_bss_FA88, 0x548) = fn_1_4B4AC(lbl_1_data_98D0 + 0x180, 0);
            S32(lbl_1_bss_FA88, 0x54C) = fn_1_4B4AC(lbl_1_data_98D0 + 0x190, 0);
            S32(lbl_1_bss_FA88, 0x550) = fn_1_4B4AC(lbl_1_data_98D0 + 0x1A0, 0);
            S32(lbl_1_bss_FA88, 0x554) = fn_1_4B4AC(lbl_1_data_98D0 + 0x1B0, 0);
            S32(lbl_1_bss_FA88, 0x558) = fn_1_4B4AC(lbl_1_data_98D0 + 0x1C0, 0);
            S32(lbl_1_bss_FA88, 0x560) = fn_1_4B4AC(lbl_1_data_98D0 + 0x1D0, 0);
            S32(lbl_1_bss_FA88, 0x564) = fn_1_4B4AC(lbl_1_data_98D0 + 0x1DC, 0);
            S32(lbl_1_bss_FA88, 0x55C) = fn_1_4B37C(lbl_1_data_98D0 + 0x1EC, 0);
            S32(lbl_1_bss_FA88, 0x568) = S32(lbl_1_data_9C1C, 0);
            fn_1_4B730(lbl_1_data_98D0 + 0x180, lbl_1_data_98D0 + 0x1FC);
            fn_1_4B730(lbl_1_data_98D0 + 0x190, lbl_1_data_98D0 + 0x1FC);
            fn_1_4B730(lbl_1_data_98D0 + 0x1A0, lbl_1_data_98D0 + 0x1FC);
            fn_1_4B730(lbl_1_data_98D0 + 0x1B0, lbl_1_data_98D0 + 0x1FC);
            fn_1_4B730(lbl_1_data_98D0 + 0x1C0, lbl_1_data_98D0 + 0x1FC);
            fn_1_4B8D4(lbl_1_data_98D0 + 0x1EC, 1);
            fn_1_4B730(lbl_1_data_98D0 + 0x1D0, lbl_1_data_98D0 + 0x200);
            fn_1_4B730(lbl_1_data_98D0 + 0x1DC, lbl_1_data_98D0 + 0x20C);
            fn_1_1A2E6C(lbl_1_data_98D0 + 0x174, 0);
            U8(lbl_1_bss_FA88, 0x52E) = 1;
            if (S32(lbl_1_bss_FA88, 0x544) != 0) {
                S32(lbl_1_bss_FA88, 0x53C) = S32(lbl_1_bss_FA88, 0x544);
                S32(lbl_1_bss_FA88, 0x544) = 0;
            } else {
                S32(lbl_1_bss_FA88, 0x53C) = fn_1_1B1AA0();
            }
            if (S32(lbl_1_data_98D0, 0xC0) != 1) {
                fn_1_1B1A94(0);
                U8(lbl_1_bss_FA88, 0x52F) = 0;
            } else {
                fn_1_1B1A94(0);
            }
        } else {
            fn_1_416D8(lbl_1_bss_D26C, -1);
        }
        if (S32(lbl_1_data_98D0, 0xC0) != 0) {
            U8(lbl_1_bss_FA88, 0x52F) =
                (U8(PTR(lbl_1_bss_84C0, 4), 0x3C) == 0);
            U8(PTR(lbl_1_bss_84C0, 4), 0x3C) = 1;
        }
        S32(lbl_1_bss_FA88, 0x534) = -1;
        if (S32(lbl_1_data_98D0, 0xC0) == 0 &&
            U8(lbl_1_bss_FA88, 0x519) != 0)
            U8(lbl_1_bss_FA88, 0x541) = 1;
    }
}
