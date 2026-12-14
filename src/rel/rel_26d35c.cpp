// REL unit .text 0x26D35C..0x26F81C region:
// fn_1_26D35C tri-list contact test (slot-10 fill,
// fn_1_280FF4 distance, fn_1_26B18C gate, record
// append); fn_1_26D928 two-branch mesh contact
// (fn_1_276294 pair register, fn_1_27E040 tests,
// fn_1_26E7A4 records); fn_1_26E7A4 record builder;
// fn_1_26E8AC list deleting dtor.

typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_3616C[];
extern char lbl_1_data_3CF0[];
extern char lbl_1_data_3D14[];
extern f32 lbl_1_bss_68C50[];

struct List3 {
    s32 f0;
    s32 count;
    void* data;
};

typedef u8 (*UserFn)(void* a, void* b, int zero);
typedef void (*Slot10Fn)(void* self, void* buf, void* listA, void* listB);

extern "C" {
void fn_1_26D35C(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4,
                 void* arg5);
void fn_1_26D928(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4,
                 void* arg5);
void fn_1_26E7A4(void* rec, void* pair, void* vec);
void* fn_1_26E8AC(void* arg0, s16 arg1);
void fn_1_1DAA48(void* list, int zero);
void fn_1_236D24(void* ptr);
void fn_1_236F64(void* ptr, s32 size, int align);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
void fn_1_23C304(void* obj, int zero);
void fn_1_262018(void* arg0, void* arg1, f32 ambient);
void fn_1_2632EC(void* list, void* end, int one, void** item);
u8 fn_1_26B18C(void* arg0, void* arg1, void* arg2, f32* vec, f32 f1, f32 f2,
               f32 f3, f32 f4, f32 f5);
void fn_1_26C818(void* obj, void* vec);
void* fn_1_26CA0C(void* out, s32 zero, u16 idx, f32 a, f32 b);
void fn_1_26CAFC(void* arg0, void* arg1, void* arg2);
void fn_1_26E990(void* out, void* mat);
void fn_1_272E38(void* desc, void* countArg, void* mat, void* list,
                 f32 radius);
void fn_1_27329C(void);
void fn_1_274AA0(void* list, void* end, s32 one, void* rec, u8 byte,
                 void* stamp, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5,
                 f32 f6, f32 f7, f32 f8, f32 f9, f32 f10, f32 f11,
                 f32 f12, f32 f13);
void fn_1_2759A4(void* handle, int zero);
void* fn_1_276294(void* desc, u8* flag, void* key, void* arg2, u16 idx);
f32 fn_1_27E040(void* a, void* b, f32* c, void* d, f32 f1, f32 f2, f32 f3,
                f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f9, f32 f10,
                f32 f11, f32 f12);
f32 fn_1_280FF4(void* a, f32* b, void* c, u32* d, f32 e, f32 f, f32 g);
void fn_1_282794(void* out, void* src, void* mat, f32 f);
void fn_1_284264(void* src, void* out, void* list, void* arg);
void fn_1_28EE64(void* self);
void fn_1_2AEAE4(void* out, void* a, void* mat, void* b, void* c, void* list);
void* fn_1_2F1758(void* self);
void fn_1_2F1884(f32* out, void* src);
void fn_1_2F1DAC(f32* out, void* transform, void* point);
void fn_1_2F1E90(void* a, f32* b);
void fn_1_2F1F24(f32* out, void* a, void* b);
void fn_80006E00(void* ptr);
void fn_80007024(void* ptr, void* ctor, void* dtor, s32 size, s32 count);
extern void fn_1_2493F0(void);
}

static inline void appendPair(void* list4, void* list3, void* a, void* b) {
    void* p[2];
    p[0] = a;
    p[1] = b;
    fn_1_2632EC(list4,
                *(char**)((char*)list4 + 8) +
                    *(s32*)((char*)list4 + 4) * 8,
                1, p);
}

static inline void appendRec(void* arg5, char* rec) {
    fn_1_274AA0(arg5,
                *(char**)((char*)arg5 + 8) +
                    *(s32*)((char*)arg5 + 4) * 0x80,
                1, rec, *(u8*)(rec + 0x50), &lbl_1_data_3D14,
                *(f32*)(rec + 0x54), *(f32*)(rec + 0x58),
                *(f32*)(rec + 0x5C), *(f32*)(rec + 0x60),
                *(f32*)(rec + 0x64), *(f32*)(rec + 0x68),
                *(f32*)(rec + 0x6C), *(f32*)(rec + 0x70),
                *(f32*)(rec + 0x74), *(f32*)(rec + 0x78),
                *(f32*)(rec + 0x7C), *(f32*)(rec + 0x80),
                *(f32*)(rec + 0x84));
}

static inline u8 degenerateCheck(s32 type, s32* f) {
    u8 var4 = 0;
    if (type != 2) {
        if (type < 2) {
            var4 = 0;
        } else if (type < 4) {
            if ((f[0] == f[1] && f[0] == f[2]) ||
                (f[4] == f[5] && f[4] == f[6]) ||
                ((f[0] == f[1] || f[0] == f[2] || f[1] == f[2]) &&
                 (f[4] == f[5] || f[4] == f[6] || f[5] == f[6]))) {
                var4 = 1;
            }
        }
    } else {
        if (f[0] != f[1] || f[4] != f[5]) {
            var4 = 1;
        }
    }
    return var4;
}

extern "C" void fn_1_26D35C(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    f32 buf70[8];
    for (s32 i = 0; i < 8; i++) {
        buf70[i] = *(f32*)(arg1 + 0x20 + i * 4);
    }
    void* chunk = *(void**)(arg2 + 0x1E0);
    fn_1_28EE64(arg2_);
    fn_1_262018(buf70, arg2 + 0x190, 0.0f);
    List3 listA;
    List3 listB;
    listA.f0 = 0;
    listA.count = 0;
    listA.data = 0;
    listB.f0 = 0;
    listB.count = 0;
    listB.data = 0;
    ((Slot10Fn*)(*(char**)chunk))[10](chunk, buf70, &listA, &listB);
    fn_1_28EE64(arg2_);
    {
        u32 idx = 0;
        s32 off = 0;
        while (idx < (u32)listB.count) {
            fn_1_2F1E90(arg2 + 0x150, (f32*)((char*)listB.data + off));
            off += 0x10;
            idx += 1;
        }
    }
    if (listA.count == 0) {
        fn_1_1DAA48(&listB, 0);
        fn_1_23C304(&listA, 0);
        return;
    }
    char* item = (char*)listA.data;
    char* itemEnd = item + listA.count * 6;
    f32 tri[12];
    fn_80007024(tri, (void*)&fn_1_2493F0, 0, 0x10, 3);
    List3 list40;
    list40.f0 = 0;
    list40.count = 0;
    list40.data = 0;
    {
        char* p = item;
        while (p != itemEnd) {
            fn_1_23A1C8(&list40, (char*)list40.data + list40.count * 4, 1,
                        &p);
            p += 6;
        }
    }
    char* p = item;
    for (;;) {
        if (p == itemEnd) {
            if (list40.data != 0) {
                fn_1_236D24(list40.data);
            }
            fn_1_1DAA48(&listB, 0);
            fn_1_23C304(&listA, 0);
            return;
        }
        char* srcB = (char*)listB.data;
        s16 i0 = *(s16*)(p + 0);
        s16 i2 = *(s16*)(p + 2);
        s16 i4 = *(s16*)(p + 4);
        for (s32 w = 0; w < 4; w++) {
            tri[w] = *(f32*)(srcB + ((i0 * 0x10) & 0xFFFF0) + w * 4);
            tri[4 + w] = *(f32*)(srcB + ((i2 * 0x10) & 0xFFFF0) + w * 4);
            tri[8 + w] = *(f32*)(srcB + ((i4 * 0x10) & 0xFFFF0) + w * 4);
        }
        char outBuf[0x60];
        *(u8*)(outBuf + 0x40) = 0;
        *(s32*)(outBuf + 0x58) = -1;
        *(s32*)(outBuf + 0x5C) = -1;
        fn_1_28EE64(arg1_);
        f32 vec30[4];
        vec30[0] = *(f32*)(arg1 + 0x174);
        vec30[1] = *(f32*)(arg1 + 0x178);
        vec30[2] = *(f32*)(arg1 + 0x17C);
        vec30[3] = *(f32*)(arg1 + 0x180);
        u32 distSlot = 0;
        f32 dist = fn_1_280FF4(tri, vec30, (f32*)outBuf, &distSlot,
                              *(f32*)(arg1 + 0x1E0), *(f32*)(arg0 + 0x14),
                              *(f32*)(arg1 + 0x180));
        if (dist < 0.0f) {
            UserFn fn = *(UserFn*)(arg0 + 0xAC);
            if (fn == 0 || fn(arg1_, arg2_, 0) != 0) {
                if (*(u8*)(arg1 + 0x58) != 0 || *(u8*)(arg2 + 0x58) != 0) {
                    appendPair(arg4_, arg3_, arg1_, arg2_);
                } else {
                    appendPair(arg3_, arg4_, arg1_, arg2_);
                }
            }
            if (list40.data != 0) {
                fn_1_236D24(list40.data);
            }
            fn_1_1DAA48(&listB, 0);
            fn_1_23C304(&listA, 0);
            return;
        }
        if (*(u8*)(arg1 + 0x58) == 0 && *(u8*)(arg2 + 0x58) == 0 &&
            dist < *(f32*)(arg0 + 0x14) &&
            fn_1_26B18C(arg0_, arg1_, arg2_, (f32*)outBuf, 0.0f, 0.0f, 0.0f,
                        0.0f, 0.0f) != 0) {
            char rec[0x90];
            *(void**)(rec + 0) = lbl_1_data_3CF0;
            *(void**)(rec + 8) = 0;
            *(void**)(rec + 0xC) = 0;
            *(void**)(rec + 0) = lbl_1_data_3D14;
            *(void**)(rec + 8) = arg1_;
            *(void**)(rec + 0xC) = arg2_;
            for (s32 w = 0; w < 16; w++) {
                *(f32*)(rec + 0x10 + w * 4) = *(f32*)(outBuf + w * 4);
            }
            *(u8*)(rec + 0x50) = *(u8*)(outBuf + 0x40);
            for (s32 w = 0; w < 5; w++) {
                *(f32*)(rec + 0x54 + w * 4) = *(f32*)(outBuf + 0x44 + w * 4);
            }
            *(s32*)(rec + 0x68) = *(s32*)(outBuf + 0x58);
            *(s32*)(rec + 0x6C) = *(s32*)(outBuf + 0x5C);
            fn_1_2F1758(rec + 0x20);
            appendRec(arg5_, rec);
            *(void**)(rec + 0) = lbl_1_data_3D14;
            *(void**)(rec + 0) = lbl_1_data_3CF0;
        }
        p += 6;
    }
}

extern "C" void fn_1_26E7A4(void* rec_, void* pair_, void* vec_) {
    char* rec = (char*)rec_;
    char* pair = (char*)pair_;
    char* vec = (char*)vec_;
    *(void**)(rec + 0) = lbl_1_data_3CF0;
    *(void**)(rec + 0) = lbl_1_data_3D14;
    *(void**)(rec + 8) = 0;
    *(void**)(rec + 0xC) = 0;
    *(u8*)(rec + 0x50) = 0;
    *(s32*)(rec + 0x68) = -1;
    *(s32*)(rec + 0x6C) = -1;
    *(void**)(rec + 8) = *(void**)(pair + 0);
    *(void**)(rec + 0xC) = *(void**)(pair + 4);
    for (s32 w = 0; w < 16; w++) {
        *(f32*)(rec + 0x10 + w * 4) = *(f32*)(vec + w * 4);
    }
    *(u8*)(rec + 0x50) = (u8)*(f32*)(vec + 0x40);
    *(f32*)(rec + 0x54) = *(f32*)(vec + 0x44);
    *(f32*)(rec + 0x58) = *(f32*)(vec + 0x48);
    *(f32*)(rec + 0x5C) = *(f32*)(vec + 0x4C);
    *(f32*)(rec + 0x60) = *(f32*)(vec + 0x50);
    *(f32*)(rec + 0x64) = *(f32*)(vec + 0x54);
    *(s32*)(rec + 0x68) = *(s32*)(vec + 0x58);
    *(s32*)(rec + 0x6C) = *(s32*)(vec + 0x5C);
}

extern "C" void* fn_1_26E8AC(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        s32 t = *(s32*)(arg0 + 8);
        if ((t & 0x80000000) == 0) {
            fn_1_236F64(*(void**)(arg0 + 0), t * 8, 4);
        }
        if (arg1 > 0) {
            fn_80006E00(arg0_);
        }
    }
    return arg0_;
}

struct PairKey {
    u32 lo;
    u32 hi;
};

struct PairObj {
    void* a;
    void* b;
    void* c;
    u16 idx;
};

struct List860 {
    void* data;
    s32 count;
    s32 cap;
    s32 tail;
};

static inline void makeKey(PairKey* key, void* arg1_, void* arg2_) {
    s32 sgn = (s32)arg2_ >> 31;
    u32 hi = (u32)arg2_ + (u32)(sgn & 1);
    u32 carry = (hi < (u32)arg2_) ? 1u : 0u;
    key->lo = (u32)arg1_ + (u32)sgn + carry;
    key->hi = hi;
}

extern "C" void fn_1_26D928(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    List3 listE0;
    listE0.f0 = 0;
    listE0.count = 0;
    listE0.data = 0;
    if (*(void**)(arg2 + 0x1E8) != 0 || *(u32*)(arg2 + 0x1EC) != 0 ||
        *(u32*)(arg2 + 0x1E4) != 0) {
        u32 r15 = *(u32*)(arg2 + 0x1E4);
        if (r15 != 0) {
            fn_1_28EE64(arg1_);
            fn_1_28EE64(arg1_);
            fn_1_28EE64(arg2_);
            f32 mat270[16];
            f32 mat4B0[16];
            f32 mat230[16];
            f32 mat470[16];
            fn_1_2F1F24(mat270, arg2 + 0x190, arg1 + 0x150);
            fn_1_26E990(mat4B0, mat270);
            List860 list860;
            list860.data = &list860.tail;
            list860.count = 0;
            list860.cap = (s32)0x80000080;
            list860.tail = 0;
            fn_1_2F1F24(mat230, mat4B0, *(char**)(arg1 + 0x1F0) + 0x20);
            fn_1_26E990(mat470, mat230);
            char list810[0x20];
            fn_1_2AEAE4(list810, (void*)r15, mat470,
                       *(char**)(arg1 + 0x1F0) + 0x10, arg0 + 0x14, &list860);
            char* chunk24 =
                *(char**)(*(char**)(arg2 + 0x1E0) + 0x24);
            if (list860.count == 0) {
                if ((list860.cap & 0x80000000) == 0) {
                    fn_1_236F64(list860.data, list860.cap * 8, 4);
                }
                if (listE0.data != 0) {
                    fn_1_236D24(listE0.data);
                }
                return;
            }
            PairObj pair60;
            u16 idx7 =
                *(u16*)(*(char**)(*(char**)(arg1 + 0x1E0) + 0x24));
            pair60.a = arg1_;
            pair60.b = arg2_;
            pair60.c = arg1_;
            pair60.idx = idx7;
            PairKey key48;
            makeKey(&key48, arg1_, arg2_);
            u8 flag10 = 0;
            char* contact =
                (char*)fn_1_276294(arg0 + 0x23C, &flag10, &key48, arg2_, idx7);
            if (flag10 == 0) {
                f32 t = *(f32*)(arg0 + 0x14);
                *(f32*)(contact + 0x10) = t * t;
                *(s32*)(contact + 0xC) = 1;
                fn_1_27329C();
            }
            char buf430[0x40];
            fn_1_2F1758(buf430);
            fn_1_28EE64(arg2_);
            fn_1_28EE64(arg1_);
            fn_1_26CAFC(contact, arg1 + 0x150, arg2 + 0x150);
            {
                s32 vi = 0;
                s32 voff = 0;
                while (vi < list860.count) {
                    u32 w = *(u32*)((char*)list860.data + voff);
                    char* triIdx = chunk24 + w * 6;
                    char* chunk18 = *(char**)(arg2 + 0x1E0);
                    char* base18 = *(char**)(chunk18 + 0x18);
                    fn_1_28EE64(arg2_);
                    char out400[0x40];
                    fn_1_26CA0C(out400, 0, 0, 0.0f, 0.0f);
                    f32 tri[12];
                    fn_80007024(tri, (void*)&fn_1_2493F0, 0, 0x10, 3);
                    f32 bufB0[4];
                    f32 bufC0[4];
                    f32 bufD0[4];
                    s16 t4 = *(s16*)(triIdx + 4);
                    s16 t2 = *(s16*)(triIdx + 2);
                    s16 t0 = *(s16*)(triIdx + 0);
                    fn_1_2F1DAC(bufB0, arg2 + 0x150,
                                base18 + ((t4 * 0x10) & 0xFFFF0));
                    fn_1_2F1DAC(bufC0, arg2 + 0x150,
                                base18 + ((t2 * 0x10) & 0xFFFF0));
                    fn_1_2F1DAC(bufD0, arg2 + 0x150,
                                base18 + ((t0 * 0x10) & 0xFFFF0));
                    tri[0] = bufD0[0];
                    tri[1] = bufD0[1];
                    tri[2] = bufD0[2];
                    tri[3] = bufD0[3];
                    tri[4] = bufC0[0];
                    tri[5] = bufC0[1];
                    tri[6] = bufC0[2];
                    tri[7] = bufC0[3];
                    tri[8] = bufB0[0];
                    tri[9] = bufB0[1];
                    tri[10] = bufB0[2];
                    tri[11] = bufB0[3];
                    s32* out400i = (s32*)out400;
                    f32 out7B0[24];
                    *(u8*)((char*)out7B0 + 0x40) = 0;
                    *(s32*)((char*)out7B0 + 0x58) = -1;
                    *(s32*)((char*)out7B0 + 0x5C) = -1;
                    f32* triPtr = tri;
                    f32 dist = fn_1_27E040(&pair60.c, &triPtr, out7B0, out400,
                                          0.0f, bufB0[2], bufB0[1], bufB0[0],
                                          bufC0[3], bufC0[2], bufC0[1],
                                          bufC0[0], bufD0[3], bufD0[2],
                                          bufD0[1], bufD0[0]);
                    fn_1_28EE64(arg2_);
                    f32 out7E0[4];
                    fn_1_2F1E90(arg2 + 0x190, out7E0);
                    if (dist < 0.0f) {
                        UserFn fn = *(UserFn*)(arg0 + 0xAC);
                        if (fn == 0 || fn(arg1_, arg2_, 0) != 0) {
                            if (*(u8*)(arg1 + 0x58) != 0 ||
                                *(u8*)(arg2 + 0x58) != 0) {
                                appendPair(arg4_, arg3_, arg1_, arg2_);
                            } else {
                                appendPair(arg3_, arg4_, arg1_, arg2_);
                            }
                        }
                        fn_1_2759A4(buf430, 0);
                        if ((list860.cap & 0x80000000) == 0) {
                            fn_1_236F64(list860.data, list860.cap * 8, 4);
                        }
                        if (listE0.data != 0) {
                            fn_1_236D24(listE0.data);
                        }
                        return;
                    }
                    if (*(u8*)(arg1 + 0x58) != 0 ||
                        *(u8*)(arg2 + 0x58) != 0) {
                        fn_1_2759A4(buf430, 0);
                    } else {
                        if (dist < *(f32*)(arg0 + 0x14) &&
                            fn_1_26B18C(arg0_, arg1_, arg2_, out7B0, 0.0f,
                                        0.0f, 0.0f, 0.0f, 0.0f) != 0) {
                            *(s32*)((char*)out7B0 + 0x5C) = (s32)w;
                            s32* flds = (s32*)(out400);
                            u8 var4 = degenerateCheck(out400i[8], flds);
                            if (var4 != 0) {
                                fn_1_26C818(contact, out7B0);
                            } else {
                                char rec[0x90];
                                fn_1_26E7A4(rec, &pair60, out7B0);
                                appendRec(arg5_, rec);
                                *(void**)(rec + 0) = lbl_1_data_3D14;
                                *(void**)(rec + 0) = lbl_1_data_3CF0;
                            }
                        }
                        fn_1_2759A4(buf430, 0);
                    }
                    voff += 8;
                    vi += 1;
                }
                if (*(u8*)(arg1 + 0x58) != 0 || *(u8*)(arg2 + 0x58) != 0) {
                    if ((list860.cap & 0x80000000) == 0) {
                        fn_1_236F64(list860.data, list860.cap * 8, 4);
                    }
                    if (listE0.data != 0) {
                        fn_1_236D24(listE0.data);
                    }
                } else {
                    char* cdata = *(char**)(contact + 8);
                    char* cend = cdata + *(s32*)(contact + 4) * 0x60;
                    char* recp = cdata;
                    while (recp != cend) {
                        char rec[0x90];
                        fn_1_26E7A4(rec, &pair60, recp);
                        appendRec(arg5_, rec);
                        *(void**)(rec + 0) = lbl_1_data_3D14;
                        recp += 0x60;
                        *(void**)(rec + 0) = lbl_1_data_3CF0;
                    }
                    if ((list860.cap & 0x80000000) == 0) {
                        fn_1_236F64(list860.data, list860.cap * 8, 4);
                    }
                    if (listE0.data != 0) {
                        fn_1_236D24(listE0.data);
                    }
                }
            }
        } else {
            void* src1E8 = *(void**)(arg2 + 0x1E8);
            if (src1E8 != 0) {
                fn_1_28EE64(arg1_);
                fn_1_28EE64(arg2_);
                f32 mat1F0[16];
                f32 mat390[16];
                fn_1_2F1F24(mat1F0, arg2 + 0x190, arg1 + 0x150);
                fn_1_282794(mat390, *(void**)(arg1 + 0x1F0), mat1F0,
                            *(f32*)(arg0 + 0x14));
                fn_1_284264(src1E8, mat390, &listE0, *(void**)src1E8);
            } else {
                void* desc1F0 = *(void**)(arg1 + 0x1F0);
                void* cnt1EC = *(void**)(arg2 + 0x1EC);
                if (desc1F0 == 0) {
                    char rec750[0x90];
                    *(void**)(rec750 + 0) = lbl_1_data_3CF0;
                    *(void**)(rec750 + 0) = lbl_1_data_3616C;
                    *(f32*)(rec750 + 0x10) = lbl_1_bss_68C50[0];
                    *(f32*)(rec750 + 0x14) = lbl_1_bss_68C50[1];
                    *(f32*)(rec750 + 0x18) = lbl_1_bss_68C50[2];
                    *(f32*)(rec750 + 0x1C) = lbl_1_bss_68C50[3];
                    fn_1_2F1758(rec750 + 0x20);
                    f32 f5 = *(f32*)(arg1 + 0x38) - *(f32*)(arg1 + 0x28);
                    f32 f4 = *(f32*)(arg1 + 0x34) - *(f32*)(arg1 + 0x24);
                    f32 f3 = *(f32*)(arg1 + 0x30) - *(f32*)(arg1 + 0x20);
                    f32 vecA0[4];
                    vecA0[0] = f3;
                    vecA0[1] = f4;
                    vecA0[2] = f5;
                    *(f32*)(rec750 + 0x10) = 0.5f * f3;
                    *(f32*)(rec750 + 0x14) = 0.5f * f4;
                    *(f32*)(rec750 + 0x18) = 0.5f * f5;
                    fn_1_28EE64(arg2_);
                    fn_1_28EE64(arg1_);
                    f32 mat1B0[16];
                    f32 mat350[16];
                    fn_1_2F1F24(mat1B0, arg1 + 0x190, arg2 + 0x150);
                    fn_1_26E990(mat350, mat1B0);
                    fn_1_272E38(rec750, cnt1EC, mat350, &listE0,
                                *(f32*)(arg0 + 0x14));
                    *(void**)(rec750 + 0) = lbl_1_data_3616C;
                    *(void**)(rec750 + 0) = lbl_1_data_3CF0;
                } else {
                    fn_1_28EE64(arg2_);
                    fn_1_28EE64(arg1_);
                    f32 matF0[16];
                    f32 mat130[16];
                    f32 mat170[16];
                    f32 mat310[16];
                    fn_1_2F1884(matF0, (char*)desc1F0 + 0x20);
                    fn_1_2F1F24(mat130, matF0, arg1 + 0x190);
                    fn_1_2F1F24(mat170, mat130, arg2 + 0x150);
                    fn_1_26E990(mat310, mat170);
                    fn_1_272E38(desc1F0, cnt1EC, mat310, &listE0,
                                *(f32*)(arg0 + 0x14));
                }
            }
            if (listE0.count == 0) {
                if (listE0.data != 0) {
                    fn_1_236D24(listE0.data);
                }
                return;
            }
            PairObj pair50;
            u16 idx7 =
                *(u16*)(*(char**)(*(char**)(arg1 + 0x1E0) + 0x24));
            pair50.a = arg1_;
            pair50.b = arg2_;
            pair50.c = arg1_;
            pair50.idx = idx7;
            PairKey key40;
            makeKey(&key40, arg1_, arg2_);
            u8 flag10 = 0;
            char* contact2 =
                (char*)fn_1_276294(arg0 + 0x23C, &flag10, &key40, arg2_,
                                   idx7);
            if (flag10 == 0) {
                f32 t = *(f32*)(arg0 + 0x14);
                *(f32*)(contact2 + 0x10) = t * t;
                *(s32*)(contact2 + 0xC) = 1;
                fn_1_27329C();
            }
            fn_1_28EE64(arg2_);
            fn_1_28EE64(arg1_);
            fn_1_26CAFC(contact2, arg1 + 0x150, arg2 + 0x150);
            char* chunk24 =
                *(char**)(*(char**)(arg2 + 0x1E0) + 0x24);
            char* itemPtr = (char*)listE0.data;
            char* itemEnd = itemPtr + listE0.count * 4;
            char buf304[0x40];
            while (itemPtr != itemEnd) {
                char* chunk18 = *(char**)(arg2 + 0x1E0);
                char* base18 = *(char**)(chunk18 + 0x18);
                fn_1_28EE64(arg2_);
                char out2E0[0x40];
                fn_1_26CA0C(out2E0, 0, 0, 0.0f, 0.0f);
                f32 tri[12];
                fn_80007024(tri, (void*)&fn_1_2493F0, 0, 0x10, 3);
                f32 buf70[4];
                f32 buf80[4];
                f32 buf90[4];
                char* item = *(char**)itemPtr;
                s16 i4 = *(s16*)(item + 4);
                s16 i2 = *(s16*)(item + 2);
                s16 i0 = *(s16*)(item + 0);
                fn_1_2F1DAC(buf70, arg2 + 0x150,
                            base18 + ((i4 * 0x10) & 0xFFFF0));
                fn_1_2F1DAC(buf80, arg2 + 0x150,
                            base18 + ((i2 * 0x10) & 0xFFFF0));
                fn_1_2F1DAC(buf90, arg2 + 0x150,
                            base18 + ((i0 * 0x10) & 0xFFFF0));
                tri[0] = buf90[0];
                tri[1] = buf90[1];
                tri[2] = buf90[2];
                tri[3] = buf90[3];
                tri[4] = buf80[0];
                tri[5] = buf80[1];
                tri[6] = buf80[2];
                tri[7] = buf80[3];
                tri[8] = buf70[0];
                tri[9] = buf70[1];
                tri[10] = buf70[2];
                tri[11] = buf70[3];
                s32* out2E0i = (s32*)out2E0;
                f32 out6F0[24];
                *(u8*)((char*)out6F0 + 0x40) = 0;
                *(s32*)((char*)out6F0 + 0x58) = -1;
                *(s32*)((char*)out6F0 + 0x5C) = -1;
                f32* triPtr = tri;
                f32 dist = fn_1_27E040(&pair50.c, &triPtr, out6F0, out2E0,
                                      0.0f, buf70[2], buf70[1], buf70[0],
                                      buf80[3], buf80[2], buf80[1], buf80[0],
                                      buf90[3], buf90[2], buf90[1], buf90[0]);
                fn_1_28EE64(arg2_);
                f32 out720[4];
                fn_1_2F1E90(arg2 + 0x190, out720);
                if (dist < 0.0f) {
                    UserFn fn = *(UserFn*)(arg0 + 0xAC);
                    if (fn == 0 || fn(arg1_, arg2_, 0) != 0) {
                        if (*(u8*)(arg1 + 0x58) != 0 ||
                            *(u8*)(arg2 + 0x58) != 0) {
                            appendPair(arg4_, arg3_, arg1_, arg2_);
                        } else {
                            appendPair(arg3_, arg4_, arg1_, arg2_);
                        }
                    }
                    fn_1_2759A4(buf304, 0);
                    if (listE0.data != 0) {
                        fn_1_236D24(listE0.data);
                    }
                    return;
                }
                if (*(u8*)(arg1 + 0x58) != 0 || *(u8*)(arg2 + 0x58) != 0) {
                    fn_1_2759A4(buf304, 0);
                } else {
                    if (dist < *(f32*)(arg0 + 0x14)) {
                        s32 q = (s32)((item - chunk24) / 6);
                        *(s32*)((char*)out6F0 + 0x5C) = q;
                        if (fn_1_26B18C(arg0_, arg1_, arg2_, out6F0,
                                        (f32)q, 0.0f, 0.0f, 0.0f,
                                        0.0f) != 0) {
                            u8 var4 =
                                degenerateCheck(out2E0i[8], out2E0i);
                            if (var4 != 0) {
                                fn_1_26C818(contact2, out6F0);
                            } else {
                                char rec[0x90];
                                fn_1_26E7A4(rec, &pair50, out6F0);
                                appendRec(arg5_, rec);
                                *(void**)(rec + 0) = lbl_1_data_3D14;
                                *(void**)(rec + 0) = lbl_1_data_3CF0;
                            }
                        }
                    }
                    fn_1_2759A4(buf304, 0);
                }
                itemPtr += 4;
            }
            if (*(u8*)(arg1 + 0x58) != 0 || *(u8*)(arg2 + 0x58) != 0) {
                if (listE0.data != 0) {
                    fn_1_236D24(listE0.data);
                }
            } else {
                char* cdata = *(char**)(contact2 + 8);
                char* cend = cdata + *(s32*)(contact2 + 4) * 0x60;
                char* recp = cdata;
                while (recp != cend) {
                    char rec[0x90];
                    fn_1_26E7A4(rec, &pair50, recp);
                    appendRec(arg5_, rec);
                    *(void**)(rec + 0) = lbl_1_data_3D14;
                    recp += 0x60;
                    *(void**)(rec + 0) = lbl_1_data_3CF0;
                }
                if (listE0.data != 0) {
                    fn_1_236D24(listE0.data);
                }
            }
        }
    }
}
