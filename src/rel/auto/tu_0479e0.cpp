// main_rel unit .text 0x479E0-0x486D8

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define NULL 0

// Menu widgets: the value is stored, then the widget is queued for refresh
// (fn_1_9550 is Queue16::push).
extern "C" void fn_1_9550(void* queue, void* item);

struct Toggle {
    u8 unk0[4];
    u8 on;       // 0x04
    u8 value;    // 0x05
    u8 unk6[2];
    void* queue;  // 0x08
    void set(u8 v) {
        value = v;
        fn_1_9550(queue, this);
    }
};

struct Number {
    u8 unk0[8];
    s32 value;    // 0x08
    s32 unkC;
    void* queue;  // 0x10
    void set(s32 v) {
        value = v;
        fn_1_9550(queue, this);
    }
};

#define AT(p, T, off) (*(T*)((u8*)(p) + (off)))

struct Allocator {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(u32 size);  // 0x1C
};

struct Address {
    u32 host;  // 0x00
    u16 port;  // 0x04
};

// Front-end state block in .bss.
struct MenuState {
    u8 unk0[0x570];
    char text[4][0x40];  // 0x570
    s32 message;         // 0x670
    u8 unk674[0x948 - 0x674];
    s32 state;           // 0x948
    s32 step;            // 0x94C
};

extern "C" u8 lbl_1_data_9210[];
extern "C" u8 lbl_1_data_95D8[];
extern "C" u8 lbl_1_data_9680[];
extern "C" u8 lbl_1_data_9704[];
extern "C" u8 lbl_1_data_974C[];
extern "C" u8 lbl_1_data_9754[];
extern "C" u8 lbl_1_data_976C;
extern "C" u8 lbl_1_data_976D;
extern "C" u8 lbl_1_data_976E;
extern "C" u8 lbl_1_bss_F130[];
extern "C" char lbl_1_bss_FA28[];
extern "C" char lbl_1_bss_FA68[];
extern "C" u32 lbl_1_bss_F7A0;
extern "C" void* lbl_1_bss_730[];
extern "C" u8* lbl_1_bss_28B0[];
extern "C" u8* lbl_1_bss_950[];
extern "C" void* lbl_1_bss_8904;
extern "C" void* lbl_1_bss_B834[];
extern "C" void* lbl_1_bss_48F78[];
extern "C" u8* lbl_1_bss_1E11C[];
extern "C" void* lbl_1_bss_84C0[];
extern "C" u8* lbl_1_bss_4FD8C[];

extern "C" u8* fn_1_AE730(s32 a);
extern "C" u8* fn_1_AE760(s32 a);
extern "C" char* fn_1_9F9C(void* a, void* b);
extern "C" void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
extern "C" void fn_1_13A368(char* dst, const char* src, s32 size);
extern "C" void* fn_1_136A10(void* a, s32 b);
extern "C" void* fn_1_26394(void* self, Allocator* allocator);
extern "C" void fn_1_4E88(void* self, u8 mode, u8 flag, void* value);
extern "C" s32 fn_1_4B37C(void* msg, s32 a);
extern "C" void fn_1_4B730(void* msg, void* str);
extern "C" void fn_1_4B8D4(void* msg, s32 a);
extern "C" void fn_1_44230(s32 a);
extern "C" void fn_1_26EC0(void* self, s32 value);
extern "C" void fn_1_26E98(void* obj, const char* src);
extern "C" void fn_1_38AE8(void* obj, const char* name);
extern "C" void fn_1_389E8(void* obj);
extern "C" void fn_1_38A2C(void* obj, void* server);
extern "C" void fn_1_38A70(void* obj);
extern "C" s32 fn_1_38ABC(void* obj);
extern "C" void fn_1_396DC(void* obj);
extern "C" void fn_1_5028(void* obj);
extern "C" void fn_1_1789D0(Address* addr);
extern "C" u8 fn_1_178A00(Address* addr);
extern "C" void fn_1_178A08(Address* addr, char* dst, s32 size);
extern "C" void fn_1_138D9C(u32 arg);
extern "C" void fn_1_25868(void* timing);
extern "C" u8 fn_1_67F0(void* obj);
extern "C" void fn_1_67F8(void* obj);
extern "C" u8* fn_1_5B90(void* a, s32 b);
extern "C" void fn_1_1A2EDC(u8 a, u8 b, u8 c);
extern "C" void fn_1_1A3020(void);
extern "C" void* fn_1_1697EC(void* manager, s32 index);
extern "C" s32 fn_1_1699E8(void* self);
extern "C" void fn_1_49ED0(void* a0, void* a1, void* a2, void* a3, void* a4, s32 a5);

extern "C" char* fn_1_47FEC(u32 host, char* dst, s32 size);

extern "C" void fn_1_479E0(s32 a, s32 b) {
    if (a == -1 || b == -1) {
        lbl_1_bss_FA28[0] = 0;
    } else {
        char* second = fn_1_9F9C(lbl_1_data_9680, fn_1_AE760(b));
        fn_1_13A2DC(lbl_1_bss_FA28, 0x40, (const char*)lbl_1_data_974C,
                    fn_1_9F9C(lbl_1_data_9680, fn_1_AE730(a)), second);
    }
}

// The network lobby object, created on first use.
static inline void create_session(void) {
    Allocator* allocator = (Allocator*)fn_1_136A10(AT(lbl_1_bss_730[0], void*, 0x54), 0);
    if (lbl_1_bss_8904 == NULL) {
        void* p = allocator->alloc(0x3F4);
        if (p != NULL) {
            p = fn_1_26394(p, allocator);
        }
        lbl_1_bss_8904 = p;
    }
}

extern "C" s32 fn_1_47A88(s32 arg) {
    u8* data = lbl_1_data_9210;
    create_session();
    fn_1_4E88(lbl_1_bss_950[0], 1, 1, fn_1_136A10(AT(lbl_1_bss_730[0], void*, 0x54), 3));
    AT(lbl_1_bss_28B0[0], Toggle, 0x7C).set(data[0x542]);
    s32 value = fn_1_4B37C(data + 0x544, 0);
    AT(lbl_1_bss_28B0[0], Number, 0x48).set(value);
    fn_1_44230(arg);
    void* session = lbl_1_bss_8904;
    fn_1_26EC0(session, fn_1_4B37C(data + 0x550, 0));
    fn_1_26E98(lbl_1_bss_8904, lbl_1_bss_FA68);
    fn_1_38AE8(lbl_1_bss_B834[0], lbl_1_bss_FA68);
    fn_1_389E8(lbl_1_bss_B834[0]);
    return 0;
}

extern "C" s32 fn_1_47C04(s32 arg) {
    create_session();
    fn_1_4E88(lbl_1_bss_950[0], 1, 0, fn_1_136A10(AT(lbl_1_bss_730[0], void*, 0x54), 3));
    s32 value = fn_1_4B37C(lbl_1_data_9754, 0);
    AT(lbl_1_bss_28B0[0], Toggle, 0x7C).set(lbl_1_data_976C);
    AT(lbl_1_bss_28B0[0], Number, 0x48).set(value);
    fn_1_44230(arg);
    fn_1_26EC0(lbl_1_bss_8904, value);
    fn_1_389E8(lbl_1_bss_B834[0]);
    return 0;
}

extern "C" s32 fn_1_47D48(void) {
    fn_1_4E88(lbl_1_bss_950[0], 0, 1, fn_1_136A10(AT(lbl_1_bss_730[0], void*, 0x54), 3));
    AT(lbl_1_bss_28B0[0], Toggle, 0x7C).set(lbl_1_data_976D);
    s32 value = fn_1_4B37C(lbl_1_data_9754, 0);
    AT(lbl_1_bss_28B0[0], Number, 0x48).set(value);
    return 0;
}

extern "C" s32 fn_1_47DEC(void) {
    Toggle* toggle = &AT(lbl_1_bss_28B0[0], Toggle, 0x7C);
    if (toggle->on) {
        toggle->set(lbl_1_data_976E);
    }
    fn_1_38A70(lbl_1_bss_B834[0]);
    fn_1_5028(lbl_1_bss_950[0]);
    return 0;
}

extern "C" s32 fn_1_47E5C(void) {
    u8* data = lbl_1_data_9210;
    MenuState* state = (MenuState*)lbl_1_bss_F130;
    char name[0x20];
    char* str;

    str = fn_1_47FEC(AT(lbl_1_bss_1E11C[0], u32, 0x58), name, 0x20);
    fn_1_13A2DC(state->text[0], 0x40, (const char*)(data + 0x560),
                fn_1_9F9C(data + 0x470, data + 0x568), str);
    fn_1_4B730(data + 0x57C, state->text[0]);
    str = fn_1_47FEC(AT(lbl_1_bss_1E11C[0], u32, 0x5C), name, 0x20);
    fn_1_13A2DC(state->text[1], 0x40, (const char*)(data + 0x560),
                fn_1_9F9C(data + 0x470, data + 0x588), str);
    fn_1_4B730(data + 0x598, state->text[1]);
    str = fn_1_47FEC(AT(lbl_1_bss_1E11C[0], u32, 0x60), name, 0x20);
    fn_1_13A2DC(state->text[2], 0x40, (const char*)(data + 0x560),
                fn_1_9F9C(data + 0x470, data + 0x5A8), str);
    fn_1_4B730(data + 0x5B8, state->text[2]);
    str = fn_1_47FEC(AT(lbl_1_bss_1E11C[0], u32, 0x64), name, 0x20);
    fn_1_13A2DC(state->text[3], 0x40, (const char*)(data + 0x560),
                fn_1_9F9C(data + 0x470, data + 0x5C4), str);
    fn_1_4B730(data + 0x5D0, state->text[3]);
    return 0;
}

// Formats an IP address setting for display.
extern "C" char* fn_1_47FEC(u32 host, char* dst, s32 size) {
    u8* data = lbl_1_data_9210;
    u8 isOne = fn_1_4B37C(data + 0x5DC, 0) == 1;
    u8 isTwo = fn_1_4B37C(data + 0x5DC, 0) == 2;
    if (isTwo) {
        Address addr;
        fn_1_1789D0(&addr);
        addr.host = host;
        if (fn_1_178A00(&addr)) {
            fn_1_178A08(&addr, dst, size);
        } else {
            fn_1_13A368(dst, fn_1_9F9C(data + 0x470, data + 0x5E8), size);
        }
    } else if (isOne) {
        fn_1_13A368(dst, fn_1_9F9C(data + 0x470, data + 0x5F8), size);
    } else {
        fn_1_13A368(dst, fn_1_9F9C(data + 0x470, data + 0x5E8), size);
    }
    return dst;
}

extern "C" s32 fn_1_480F8(void) {
    while (!fn_1_67F0(lbl_1_bss_950[0])) {
        fn_1_138D9C(0x10);
        fn_1_25868(lbl_1_bss_84C0[0]);
        fn_1_67F8(lbl_1_bss_950[0]);
    }
    fn_1_138D9C(0x10);
    return 0;
}

extern "C" s32 fn_1_4816C(void) {
    s32 index = fn_1_4B37C(lbl_1_data_9704, 0);
    u8* entry = fn_1_5B90(lbl_1_bss_950[0], index);
    if (entry == NULL) {
        return 0;
    }
    if (AT(entry, s32, 0x14) - AT(entry, s32, 0x10) < AT(lbl_1_bss_28B0[0], s32, 0x4C)) {
        fn_1_1A2EDC(0, 0, 0);
        return 1;
    }
    void* server = fn_1_1697EC(lbl_1_bss_48F78[0], index);
    if (server != NULL) {
        fn_1_38A2C(lbl_1_bss_B834[0], server);
        fn_1_1A2EDC(0, 0, 0);
    }
    return 1;
}

extern "C" s32 fn_1_48240(void) {
    u8* data = lbl_1_data_9210;
    MenuState* menu = (MenuState*)lbl_1_bss_F130;
    if (AT(lbl_1_bss_4FD8C[0], s32, 4) != 0) {
        return 1;
    }
    s32 state = fn_1_38ABC(lbl_1_bss_B834[0]);
    if (state == menu->state && state != 4) {
        return 1;
    }
    switch (state) {
    case 2:
    case 3:
        fn_1_49ED0(data + 0x608, data + 0x618, data + 0x1D4, 0, 0, -1);
        break;
    case 4:
        switch (menu->step) {
        case 0:
            fn_1_396DC(lbl_1_bss_B834[0]);
            menu->step = 1;
            break;
        case 1:
            break;
        case 2:
            fn_1_1A2EDC(0, 0, 0);
            fn_1_4B8D4(data + 0x3C8, 0);
            menu->step = 0;
            menu->message = -1;
            break;
        }
        break;
    default:
        switch (fn_1_1699E8(lbl_1_bss_48F78[0])) {
        case 0:
            fn_1_49ED0(data + 0x608, data + 0x630, data + 0x240, 0, 0, -1);
            break;
        case 1:
            fn_1_49ED0(data + 0x608, data + 0x648, data + 0x240, 0, 0, -1);
            break;
        case 2:
            fn_1_49ED0(data + 0x608, data + 0x664, data + 0x240, 0, 0, -1);
            break;
        case 0x7F:
            fn_1_49ED0(data + 0x608, data + 0x680, data + 0x240, 0, 0, -1);
            break;
        default:
            fn_1_49ED0(data + 0x608, data + 0x69C, data + 0x240, 0, 0, -1);
            break;
        }
        break;
    }
    menu->state = state;
    return 1;
}

static inline void reset_to_title(MenuState* menu) {
    fn_1_1A2EDC(0, 0, 0);
    fn_1_4B8D4(lbl_1_data_95D8, 1);
    menu->step = 0;
    menu->state = 0;
    menu->message = -1;
}

extern "C" s32 fn_1_4845C(s32 arg) {
    MenuState* menu = (MenuState*)lbl_1_bss_F130;
    switch (menu->state) {
    case 2:
    case 3:
        fn_1_38A70(lbl_1_bss_B834[0]);
        reset_to_title(menu);
        break;
    case 4:
        break;
    default:
        fn_1_38A70(lbl_1_bss_B834[0]);
        reset_to_title(menu);
        break;
    }
    return 1;
}

extern "C" s32 fn_1_48534(void) {
    u8* data = lbl_1_data_9210;
    u32 message = AT(lbl_1_bss_950[0], u32, 8);
    if (message == lbl_1_bss_F7A0) {
        return 1;
    }
    switch ((s32)message) {
    case 0x68:
        fn_1_49ED0(data + 0x1A8, data + 0x2A4, 0, 0, 0, -1);
        break;
    case 0x69:
        fn_1_49ED0(data + 0x1A8, data + 0x2B8, data + 0x240, 0, 0, -1);
        break;
    default:
        if (lbl_1_bss_F7A0 == 0x68 && AT(lbl_1_bss_28B0[0], s32, 0x60) == 3) {
            fn_1_1A3020();
        } else {
            fn_1_1A2EDC(0, 0, 0);
        }
        break;
    }
    lbl_1_bss_F7A0 = message;
    return 1;
}

extern "C" s32 fn_1_48624(s32 arg) {
    MenuState* menu = (MenuState*)lbl_1_bss_F130;
    switch (menu->message) {
    case 0x69:
        AT(lbl_1_bss_950[0], s32, 0xC) = 1;
        fn_1_38A70(lbl_1_bss_B834[0]);
        if (AT(lbl_1_bss_28B0[0], s32, 0x60) == 3) {
            reset_to_title(menu);
        }
        break;
    }
    return 1;
}
