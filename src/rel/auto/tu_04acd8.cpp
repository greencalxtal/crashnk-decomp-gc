// main_rel unit .text 0x4ACD8-0x4B34C
// Option/skb string helpers: fn_1_4ACD8 and fn_1_4AD98 (the menu state word at
// lbl_1_data_9ED0 selects a row), fn_1_4B074/fn_1_4B0F8 (clear or edit the buffer
// lbl_1_bss_1153C), fn_1_4B218/fn_1_4B284/fn_1_4B2C8 (check, load and append).
// Byte offsets into the table and callee argument lists come from the retail asm.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

#define NULL 0

extern "C" u8 lbl_1_data_9ED0[];
extern "C" char lbl_1_data_A000[];
extern "C" char lbl_1_data_A00C[];
extern "C" char lbl_1_data_A044[];
extern "C" char lbl_1_data_A0AC[];
extern "C" u8 lbl_1_bss_1153C[];
extern "C" u8 lbl_1_bss_FA68[];
extern "C" void* lbl_1_bss_1E11C;
extern "C" s32 lbl_1_bss_1ED2C;
extern "C" s32 lbl_1_bss_53058;
extern "C" s32 lbl_1_bss_950;
extern "C" s32 lbl_1_bss_B834;

extern "C" u8 fn_1_4B5BC(void* a, s32 b);
extern "C" void fn_1_4BA9C(void* a, s32 b);
extern "C" void* fn_1_4B4AC(void* table, s32 a);
extern "C" void* fn_1_4C084(void* msg);
extern "C" void fn_1_4B730(void* msg, void* str);
extern "C" void fn_1_4B8D4(void* msg, s32 a);
extern "C" s32 fn_1_4B37C(void* msg, s32 a);
extern "C" s32 fn_8003D81C(void* a, void* b);
extern "C" void fn_1_13A368(u8* dst, u8* src, s32 n);
extern "C" void fn_1_1789E8(s32* out, u8* src);
extern "C" void fn_1_1A3020(void);
extern "C" void fn_1_1D4960(s32 a, u8* b, s32* c);
extern "C" void fn_1_38AE8(s32 a, u8* b, s32* c);
extern "C" void fn_1_4889C(u8* a);
extern "C" void fn_1_50B0(s32 a, u8* b, s32* c);
extern "C" void fn_1_83180(s32 a, u8* b, s32* c);
extern "C" u32 strlen(const u8* s);

extern "C" s32 fn_1_4B074(s32 unused);
extern "C" s32 fn_1_4B2C8(s8 arg0);

// 0x4ACD8: refresh the state rows of the table from the current string.
#ifdef PORT
extern "C" s32 fn_1_4ACD8(s32 arg0) {
    u8* base = lbl_1_data_9ED0;
    void* temp_r31;

    if (fn_1_4B5BC(base + 0x11C, 0) != 0) {
        fn_1_4B074(arg0);
        fn_1_4BA9C(base + 0x11C, 0);
    }
    {
        u8* p = (u8*)fn_1_4B4AC(base + 0x128, 0);
        if (p != 0) {
            fn_1_4B2C8((s8)*p);
        }
    }
    fn_1_4B730(base + 0x130, lbl_1_bss_1153C);
    temp_r31 = fn_1_4C084(base + 0x148);
    void* temp_r3 = fn_1_4B4AC(base + 0x13C, 0);
    if (temp_r3 != 0 && fn_8003D81C(temp_r3, temp_r31) == 0) {
        fn_1_4B8D4(base + 0x158, 1);
    }
    return 1;
}
#else
extern "C" s32 fn_1_4ACD8(s32 arg0) {
    u8* base = lbl_1_data_9ED0;
    void* temp_r31;

    if (fn_1_4B5BC(base + 0x11C, 0) != 0) {
        fn_1_4B074(arg0);
        fn_1_4BA9C(base + 0x11C, 0);
    }
    fn_1_4B2C8((s8)*(u8*)fn_1_4B4AC(base + 0x128, 0));
    fn_1_4B730(base + 0x130, lbl_1_bss_1153C);
    temp_r31 = fn_1_4C084(base + 0x148);
    void* temp_r3 = fn_1_4B4AC(base + 0x13C, 0);
    if (fn_8003D81C(temp_r3, temp_r31) == 0) {
        fn_1_4B8D4(base + 0x158, 1);
    }
    return 1;
}
#endif

// 0x4AD98: dispatch on the table row and hand the buffer to the matching parser.
#ifdef PORT
extern "C" s32 fn_1_4AD98(void) {
    u8* base = lbl_1_data_9ED0;
    s32 sp20[2], sp18[2], sp10[2], sp8[2];  // {value; u16}
    void* temp_r30;

    temp_r30 = fn_1_4B4AC(base + 0x13C, 0);
    if (temp_r30 == 0) {
        return 1;
    }
    if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x164)) == 0) {
        if ((s8)lbl_1_bss_1153C[0] == 0) {
            fn_1_13A368(lbl_1_bss_1153C, base + 0x170, 0x40);
        }
        fn_1_83180(lbl_1_bss_1ED2C, lbl_1_bss_1153C, &lbl_1_bss_1ED2C);
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x174)) == 0) {
        if ((s8)lbl_1_bss_1153C[0] == 0) {
            fn_1_13A368(lbl_1_bss_1153C, base + 0x170, 0x40);
        }
        fn_1_1D4960(lbl_1_bss_53058, lbl_1_bss_1153C, &lbl_1_bss_53058);
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x184)) == 0) {
        fn_1_50B0(lbl_1_bss_950, lbl_1_bss_1153C, &lbl_1_bss_950);
        fn_1_4B730(base + 0x190, (void*)(lbl_1_bss_950 + 0x14));
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x148)) == 0) {
        fn_1_4889C(lbl_1_bss_1153C);
        fn_1_4B730(base + 0x1A0, lbl_1_bss_FA68);
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x1B4)) == 0) {
        fn_1_38AE8(lbl_1_bss_B834, lbl_1_bss_1153C, &lbl_1_bss_B834);
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x1C4)) == 0) {
        fn_1_1789E8(sp20, lbl_1_bss_1153C);
        *(s32*)((u8*)lbl_1_bss_1E11C + 0x58) = sp20[0];
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x1C8)) == 0) {
        fn_1_1789E8(sp18, lbl_1_bss_1153C);
        *(s32*)((u8*)lbl_1_bss_1E11C + 0x5C) = sp18[0];
        *(u8*)((u8*)lbl_1_bss_1E11C + 0x68) = 1;
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x1D0)) == 0) {
        fn_1_1789E8(sp10, lbl_1_bss_1153C);
        *(s32*)((u8*)lbl_1_bss_1E11C + 0x60) = sp10[0];
        *(u8*)((u8*)lbl_1_bss_1E11C + 0x68) = 1;
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x1D8)) == 0) {
        fn_1_1789E8(sp8, lbl_1_bss_1153C);
        *(s32*)((u8*)lbl_1_bss_1E11C + 0x64) = sp8[0];
        *(u8*)((u8*)lbl_1_bss_1E11C + 0x68) = 1;
    }
    return 1;
}
#else
extern "C" s32 fn_1_4AD98(void) {
    u8* base = lbl_1_data_9ED0;
    s32 sp20[2], sp18[2], sp10[2], sp8[2];  // {value; u16}
    void* temp_r30;

    temp_r30 = fn_1_4B4AC(base + 0x13C, 0);
    if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x164)) == 0) {
        if ((s8)lbl_1_bss_1153C[0] == 0) {
            fn_1_13A368(lbl_1_bss_1153C, base + 0x170, 0x40);
        }
        fn_1_83180(lbl_1_bss_1ED2C, lbl_1_bss_1153C, &lbl_1_bss_1ED2C);
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x174)) == 0) {
        if ((s8)lbl_1_bss_1153C[0] == 0) {
            fn_1_13A368(lbl_1_bss_1153C, base + 0x170, 0x40);
        }
        fn_1_1D4960(lbl_1_bss_53058, lbl_1_bss_1153C, &lbl_1_bss_53058);
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x184)) == 0) {
        fn_1_50B0(lbl_1_bss_950, lbl_1_bss_1153C, &lbl_1_bss_950);
        fn_1_4B730(base + 0x190, (void*)(lbl_1_bss_950 + 0x14));
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x148)) == 0) {
        fn_1_4889C(lbl_1_bss_1153C);
        fn_1_4B730(base + 0x1A0, lbl_1_bss_FA68);
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x1B4)) == 0) {
        fn_1_38AE8(lbl_1_bss_B834, lbl_1_bss_1153C, &lbl_1_bss_B834);
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x1C4)) == 0) {
        fn_1_1789E8(sp20, lbl_1_bss_1153C);
        *(s32*)((u8*)lbl_1_bss_1E11C + 0x58) = sp20[0];
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x1C8)) == 0) {
        fn_1_1789E8(sp18, lbl_1_bss_1153C);
        *(s32*)((u8*)lbl_1_bss_1E11C + 0x5C) = sp18[0];
        *(u8*)((u8*)lbl_1_bss_1E11C + 0x68) = 1;
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x1D0)) == 0) {
        fn_1_1789E8(sp10, lbl_1_bss_1153C);
        *(s32*)((u8*)lbl_1_bss_1E11C + 0x60) = sp10[0];
        *(u8*)((u8*)lbl_1_bss_1E11C + 0x68) = 1;
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(base + 0x1D8)) == 0) {
        fn_1_1789E8(sp8, lbl_1_bss_1153C);
        *(s32*)((u8*)lbl_1_bss_1E11C + 0x64) = sp8[0];
        *(u8*)((u8*)lbl_1_bss_1E11C + 0x68) = 1;
    }
    return 1;
}
#endif

// 0x4B074: clear the buffer and refresh row 0x158 (flag 0).
extern "C" s32 fn_1_4B074(s32 unused) {
    u8* base = lbl_1_data_9ED0;
    void* temp_r31;

    lbl_1_bss_1153C[0] = 0;
    fn_1_4B730(base + 0x130, lbl_1_bss_1153C);
    temp_r31 = fn_1_4C084(base + 0x148);
    void* temp_r3 = fn_1_4B4AC(base + 0x13C, 0);
    if (fn_8003D81C(temp_r3, temp_r31) == 0) {
        fn_1_4B8D4(base + 0x158, 0);
    }
    return 1;
}

// 0x4B0F8: when the row at 0x11C is set, clear the buffer; otherwise drop its last
// character and refresh the row (flag set only for a one-character buffer).
extern "C" s32 fn_1_4B0F8(void) {
    u8* base = lbl_1_data_9ED0;
    s32 n;
    void* temp_r30;
    void* temp_r31;

    if (fn_1_4B5BC(base + 0x11C, 0) != 0) {
        fn_1_4BA9C(base + 0x11C, 0);
        lbl_1_bss_1153C[0] = 0;
        fn_1_4B730(base + 0x130, lbl_1_bss_1153C);
        temp_r30 = fn_1_4C084(base + 0x148);
        void* t = fn_1_4B4AC(base + 0x13C, 0);
        if (fn_8003D81C(t, temp_r30) == 0) {
            fn_1_4B8D4(base + 0x158, 0);
        }
        return 1;
    }
    n = (s32)strlen(lbl_1_bss_1153C);
    if (n > 0) {
        lbl_1_bss_1153C[n - 1] = 0;
    }
    fn_1_4B730(base + 0x130, lbl_1_bss_1153C);
    temp_r31 = fn_1_4C084(base + 0x148);
    void* t2 = fn_1_4B4AC(base + 0x13C, 0);
    if (fn_8003D81C(t2, temp_r31) == 0 && n == 1) {
        fn_1_4B8D4(base + 0x158, 0);
    }
    return 1;
}

// 0x4B218: call fn_1_1A3020 unless the entry at A00C matches the key at A044.
extern "C" s32 fn_1_4B218(void) {
    void* temp_r31 = fn_1_4B4AC(lbl_1_data_A00C, 0);
    if (fn_8003D81C(temp_r31, fn_1_4C084(lbl_1_data_A044)) == 0) {
        return 1;
    }
    fn_1_1A3020();
    return 1;
}

// 0x4B284: load the "skb_string" value into the buffer.
#ifdef PORT
extern "C" s32 fn_1_4B284(void) {
    u8* p = (u8*)fn_1_4B4AC(lbl_1_data_A000, 0);
    if (p != 0) {
        fn_1_13A368(lbl_1_bss_1153C, p, 0x40);
    }
    return 1;
}
#else
extern "C" s32 fn_1_4B284(void) {
    fn_1_13A368(lbl_1_bss_1153C, (u8*)fn_1_4B4AC(lbl_1_data_A000, 0), 0x40);
    return 1;
}
#endif

// 0x4B2C8: append one character, refused when the buffer is full or at the "skb_limit".
extern "C" s32 fn_1_4B2C8(s8 arg0) {
    s32 n = (s32)strlen(lbl_1_bss_1153C);
    if (n >= 0x40) {
        return 0;
    }
    if (n >= fn_1_4B37C(lbl_1_data_A0AC, 0)) {
        return 0;
    }
    lbl_1_bss_1153C[n] = (u8)arg0;
    lbl_1_bss_1153C[n + 1] = 0;
    return 1;
}
