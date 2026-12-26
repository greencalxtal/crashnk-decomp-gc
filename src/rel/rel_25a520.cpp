// REL unit .text 0x25A520..0x25ACF4: fn_1_25A520 and
// fn_1_25A6E4 deleting dtors (stamp chains, slot-3 /
// slot-2 calls, fn_1_25AED4 + fn_1_236D24 buffer frees
// under addic tests, base stamp chain 33EE0/33EC4/
// 33E84 with fn_1_2A6B1C and fn_1_2321F8, fn_1_236F64
// free of *(+4)/0x11 when arg1 > 0); fn_1_25A82C
// register (fn_1_23A1C8 append, slot-7 call,
// fn_1_2A6C20-gated fn_1_231E50, two refcount bumps
// via fn_1_25ADA4 with fn_1_25ACF4/fn_1_25B38C/
// fn_1_287CB8 on miss); fn_1_25A9A0 unregister
// (fn_1_97CE0 erase loop, slot-8 call, fn_1_25AE08,
// two refcount drops via fn_1_25B3D0/fn_1_287CB8/
// fn_1_25AF34); fn_1_25AB1C bounds set (fn_1_2AA680,
// fn_1_25B76C gate, fn_1_2A0A28 with computed params).

typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern char lbl_1_data_33E84[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_33EE0[];
extern char lbl_1_data_341F0[];
extern char lbl_1_data_35884[];
extern char lbl_1_data_358B4[];
extern char lbl_1_data_359B4[];
extern char lbl_1_data_3CF0[];
extern f32 lbl_1_rodata_19E18;

typedef void (*Slot3Fn)(void* self);
typedef void (*Slot2Fn)(void* self, int one);
typedef void* (*Slot7Fn)(void* self, void* arg);
typedef void (*Slot8Fn)(void* self);

extern "C" {
void* fn_1_25A520(void* arg0, s16 arg1);
void* fn_1_25A6E4(void* arg0, s16 arg1);
void fn_1_25A82C(void* arg0, void* arg1);
void fn_1_25A9A0(void* arg0, void* arg1);
void fn_1_25AB1C(void* arg0, void* arg1);
void fn_1_2A6B1C(void* self, int one);
void fn_1_2321F8(void* self, int zero);
void fn_1_236D24(void* ptr);
void* fn_1_236F64(void* ptr, s32 size, int align);
void fn_1_25AED4(void* self, void* node);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
void fn_1_231E50(void* self, void* end, int one, void** item);
s32 fn_1_2A6C20(void* item, void* key);
void fn_1_25ADA4(void** slot, void* container, void** saved);
void* fn_1_25ACF4(void* tree, void** saved);
void fn_1_25B38C(void* self, void* item);
void fn_1_287CB8(void* self, int one);
void fn_1_25B3D0(void* self, void* item);
void fn_1_25AF34(void* container, void** saved);
void* fn_1_25AE08(void* list, void* elem);
u32* fn_1_97CE0(void* self, u32* elem);
void fn_1_2AA680(void* self, void* arg);
u8 fn_1_25B76C(void* arg);
void fn_1_2A0A28(void* self, void* params, s32 zero);
}

extern "C" void* fn_1_25A520(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_35884;
        ((Slot3Fn*)(*(char**)arg0_))[3](arg0_);
        fn_1_2A6B1C(arg0_, 1);
        char* body2 = *(char**)(arg0 + 0x1C);
        if (body2 != 0) {
            void* o1 = *(void**)(body2 + 0);
            if (o1 != 0) {
                ((Slot2Fn*)(*(char**)o1))[2](o1, 1);
            }
            void* o2 = *(void**)(body2 + 4);
            if (o2 != 0) {
                ((Slot2Fn*)(*(char**)o2))[2](o2, 1);
            }
            if (body2 + 8 != 0) {
                if (body2 + 8 != 0) {
                    if (body2 + 8 != 0) {
                        if (*(u32*)(body2 + 0xC) != 0) {
                            fn_1_25AED4(body2 + 8,
                                          *(void**)(body2 + 0xC));
                        }
                    }
                }
            }
            fn_1_236F64(body2, 0x1C, 0x11);
        }
        if (arg0 + 0x20 != 0) {
            if (arg0 + 0x20 != 0) {
                if (arg0 + 0x20 != 0) {
                    if (arg0 + 0x20 != 0) {
                        if (*(void**)(arg0 + 0x28) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x28));
                        }
                    }
                }
            }
        }
        if (arg0 != 0) {
            *(void**)(arg0 + 0) = lbl_1_data_358B4;
            if (arg0 != 0) {
                *(void**)(arg0 + 0) = lbl_1_data_33EE0;
                if (arg0 != 0) {
                    *(void**)(arg0 + 0) = lbl_1_data_33EC4;
                    if (arg0 != 0) {
                        *(void**)(arg0 + 0) = lbl_1_data_33E84;
                        fn_1_2A6B1C(arg0_, 1);
                        if (arg0 + 8 != 0) {
                            if (arg0 + 8 != 0) {
                                if (arg0 + 8 != 0) {
                                    fn_1_2321F8(arg0 + 8, 0);
                                }
                            }
                        }
                        if (arg0 != 0) {
                            *(void**)(arg0 + 0) = lbl_1_data_3CF0;
                        }
                    }
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(s32*)(arg0 + 4), 0x11);
        }
    }
    return arg0_;
}

extern "C" void* fn_1_25A6E4(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_359B4;
        if (arg0 + 0x38 != 0) {
            if (arg0 + 0x38 != 0) {
                if (arg0 + 0x38 != 0) {
                    if (arg0 + 0x38 != 0) {
                        if (*(void**)(arg0 + 0x40) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x40));
                        }
                    }
                }
            }
        }
        if (arg0 + 0x2C != 0) {
            if (arg0 + 0x2C != 0) {
                if (arg0 + 0x2C != 0) {
                    if (arg0 + 0x2C != 0) {
                        if (*(void**)(arg0 + 0x34) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x34));
                        }
                    }
                }
            }
        }
        if (arg0 != 0) {
            *(void**)(arg0 + 0) = lbl_1_data_341F0;
            if (arg0 != 0) {
                *(void**)(arg0 + 0) = lbl_1_data_33EE0;
                if (arg0 != 0) {
                    *(void**)(arg0 + 0) = lbl_1_data_33EC4;
                    if (arg0 != 0) {
                        *(void**)(arg0 + 0) = lbl_1_data_33E84;
                        fn_1_2A6B1C(arg0_, 1);
                        if (arg0 + 8 != 0) {
                            if (arg0 + 8 != 0) {
                                if (arg0 + 8 != 0) {
                                    fn_1_2321F8(arg0 + 8, 0);
                                }
                            }
                        }
                        if (arg0 != 0) {
                            *(void**)(arg0 + 0) = lbl_1_data_3CF0;
                        }
                    }
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(s32*)(arg0 + 4), 0x11);
        }
    }
    return arg0_;
}

extern "C" void fn_1_25A82C(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    void* saved = arg1_;
    fn_1_23A1C8(arg0 + 0x20,
                *(char**)(arg0 + 0x28) + *(s32*)(arg0 + 0x24) * 4, 1,
                &saved);
    ((Slot7Fn*)(*(char**)saved))[7](saved,
                                     *(void**)(*(char**)(arg0 + 0x1C)));
    if (fn_1_2A6C20(saved, arg0_) == 0) {
        void* pair[2];
        pair[0] = arg0_;
        pair[1] = 0;
        fn_1_231E50(arg1 + 8,
                    *(char**)(arg1 + 0x10) + *(s32*)(arg1 + 0xC) * 8, 1,
                    pair);
    }
    for (s32 i = 0; i < 2; i++) {
        char* item = *(char**)(arg1 + 0x1C + i * 4);
        if (item != 0 && (*(u8*)(item + 0x18) & 0x80) == 0) {
            void* slot;
            void* savedItem = item;
            fn_1_25ADA4(&slot, *(char**)(arg0 + 0x1C) + 8, &savedItem);
            if (slot != (void*)(*(char**)(arg0 + 0x1C) + 8 + 4)) {
                *(s32*)((char*)slot + 0x10) =
                    *(s32*)((char*)slot + 0x10) + 1;
            } else {
                *(s32*)((char*)fn_1_25ACF4(*(char**)(arg0 + 0x1C) + 8, &savedItem) + 4) = 1;
                fn_1_25B38C(*(void**)(*(char**)(arg0 + 0x1C) + 4),
                            savedItem);
                fn_1_287CB8(savedItem, 1);
            }
        }
    }
}

extern "C" void fn_1_25A9A0(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    u32* p = *(u32**)(arg0 + 0x28);
    u32* end = p + *(u32*)(arg0 + 0x24);
    while (p != end && *p != (u32)arg1_) {
        p++;
    }
    if (p != end) {
        u32* e = *(u32**)(arg1 + 0x10);
        u32* eend = e + *(s32*)(arg1 + 0xC) * 2;
        while (e < eend) {
            if (*e == (u32)arg0_) {
                e = fn_1_97CE0(arg1 + 8, e);
            } else {
                e += 2;
            }
        }
        ((Slot8Fn*)(*(char**)arg1_))[8](arg1_);
        fn_1_25AE08(arg0 + 0x20, p);
        for (s32 i = 0; i < 2; i++) {
            char* item = *(char**)(arg1 + 0x1C + i * 4);
            if (item != 0 && (*(u8*)(item + 0x18) & 0x80) == 0) {
                void* slot;
                void* savedItem = item;
                fn_1_25ADA4(&slot, *(char**)(arg0 + 0x1C) + 8, &savedItem);
                s32 counter = *(s32*)((char*)slot + 0x10);
                void* savedSlot = slot;
                if (counter != 1) {
                    *(s32*)((char*)slot + 0x10) = counter - 1;
                } else {
                    fn_1_25B3D0(*(void**)(*(char**)(arg0 + 0x1C) + 4),
                                savedItem);
                    fn_1_287CB8(savedItem, 0);
                    fn_1_25AF34(*(char**)(arg0 + 0x1C) + 8, &savedSlot);
                }
            }
        }
    }
}

extern "C" void fn_1_25AB1C(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* container = *(char**)(arg0 + 0x1C);
    if (*(u8*)(container + 0x18) == 0) {
        fn_1_2AA680(arg1_, *(void**)(container + 4));
        *(u8*)((*(char**)(arg0 + 0x1C)) + 0x18) = 1;
    }
    if (fn_1_25B76C(*(void**)(container + 4)) != 0) {
        s32 int58 = *(s32*)(arg1 + 0x58);
        f32 f5C = *(f32*)(arg1 + 0x5C);
        f32 f64v = *(f32*)(arg1 + 0x64);
        f32 div = lbl_1_rodata_19E18 / f64v;
        f32 y = (f32)((f64)int58 + (f64)f5C);
        char buf[0x20];
        *(s32*)(buf + 0x00) = int58;
        *(f32*)(buf + 0x04) = f5C;
        *(s32*)(buf + 0x08) = 0;
        *(f32*)(buf + 0x0C) = f64v;
        *(f32*)(buf + 0x10) = div;
        *(f32*)(buf + 0x14) = y;
        *(f32*)(buf + 0x18) = y + f64v;
        fn_1_2A0A28(*(char**)*(char**)(arg0 + 0x1C), buf + 8, 0);
    }
}
