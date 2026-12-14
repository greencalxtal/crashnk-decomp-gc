// REL unit .text 0x265268..0x266040: fn_1_265268
// slot getter (+0x20/+0x34); fn_1_2652E0 slot
// release (fn_1_266CF0+fn_1_236F64 vec free);
// fn_1_2653EC miss ctor building per-vertex edge
// lists (fn_1_2668D4 inserts); fn_1_265678
// deserialize (fn_1_237424/73F4/7474 reads,
// flagged sections); fn_1_2659E8 hash insert
// (33-polynomial %100000007 over s8 bytes,
// fn_1_2667C0 lookup, fn_1_/Application265678,
// fn_1_266624 erase); fn_1_265BA8 hash erase;
// fn_1_265CB8 stats print (fn_1_2380DC variadic);
// fn_1_265E24 unlink; fn_1_265FBC ctor.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_34068[];
extern char lbl_1_data_360FC[];
extern char lbl_1_data_3612C[];
extern char lbl_1_data_3616C[];
extern char lbl_1_data_3CF0[];
extern f32 lbl_1_bss_68C50[];
extern char lbl_1_rodata_1A5D4[];
extern char lbl_1_rodata_1A5E8[];
extern char lbl_1_rodata_1A604[];
extern char lbl_1_rodata_1A620[];
extern char lbl_1_rodata_1A63C[];
extern char lbl_1_rodata_1A658[];
extern char lbl_1_rodata_1A674[];
extern char lbl_1_rodata_1A690[];
extern char lbl_1_rodata_1A6AC[];
extern char lbl_1_rodata_1A6C8[];
extern char lbl_1_rodata_1A6E4[];
extern char lbl_1_rodata_1A700[];
extern char lbl_1_rodata_1A718[];


typedef void (*Slot2Fn)(void* self, int one);

extern "C" {
u32 fn_1_265268(void* arg0, void* arg1);
void fn_1_2652E0(void* arg0, void* arg1);
void fn_1_2653EC(void* arg0, void* arg1);
s32 fn_1_265678(void* arg0, void* arg1, void* arg2);
s32 fn_1_2659E8(void* arg0, void* arg1);
void fn_1_265BA8(void* arg0, void* arg1);
void fn_1_265CB8(void* arg0, void* arg1);
s32 fn_1_265E24(void* arg0, void* arg1, void* a2, s32 arg3);
void* fn_1_265FBC(void* arg0);
void* fn_1_26675C(void** slot, void* container, void** saved);
void* fn_1_26668C(void* container, void** saved);
void fn_1_266DB0(void* container, void** node);
void fn_1_266CF0(void* vec, int zero);
void* fn_1_236F64(void* ptr, s32 size, int align);
void* fn_1_236D64(u32 size, int align);
void* fn_1_236CD0(s32 size, int align);
void fn_1_236D24(void* ptr);
s32 fn_1_2A6C20(void* item, void* key);
void fn_1_231E50(void* self, void* end, int one, void** item);
void fn_1_266C00(void* vec, s32 count);
void fn_1_2668D4(void* vec, void* pos, u32 count, void* src);
void fn_1_2667C0(void** out, void* tree, void* key);
void fn_1_266624(void* tree, void* key);
s32 fn_1_237424(void* reader);
u8 fn_1_2373F4(void* reader);
f32 fn_1_237474(void* reader);
void fn_1_2374C4(void* reader, void* dst, s32 count);
void fn_1_283538(void* self, int one);
void fn_1_266550(void* self, int one);
void fn_1_266540(void* self);
void fn_1_283FD8(void* self, void* arg1, void* reader);
void fn_1_2665BC(void* self, void* arg1, void* reader);
void fn_1_285740(void* self, void* reader);
void fn_1_2F1758(void* out, void* src);
void fn_1_2325D4(void* self, void* stamp, void* arg0);
void fn_1_280F28(void* self);
void fn_1_266E30(void* self, void* a, void* b);
void fn_1_266EB0(void* self, u8* byte);
void fn_1_2380DC(void* out, const char* fmt, ...);
u32* fn_1_97CE0(void* self, u32* elem);
}

extern "C" u32 fn_1_265268(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* slot;
    void* saved = arg1;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    if (slot == (void*)(arg0 + 0x20)) {
        return 0;
    }
    if (*(u32*)((char*)slot + 0x20) == 0) {
        return 0;
    }
    *(s32*)((char*)slot + 0x34) = *(s32*)((char*)slot + 0x34) + 1;
    return *(u32*)((char*)slot + 0x20);
}

extern "C" void fn_1_2652E0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* slot;
    void* node;
    void* saved = arg1;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    node = slot;
    if (slot != (void*)(arg0 + 0x20)) {
        u32 counter = *(u32*)((char*)slot + 0x34);
        if (counter != 0) {
            *(u32*)((char*)slot + 0x34) = counter - 1;
        }
        if (*(u32*)((char*)node + 0x34) == 0) {
            void* vec = *(void**)((char*)node + 0x20);
            if (vec != 0) {
                if (vec != 0) {
                    fn_1_266CF0(vec, 0);
                }
                fn_1_236F64(vec, 0xC, 0xE);
            }
            *(void**)((char*)node + 0x20) = 0;
        }
        if (*(u32*)((char*)node + 0x24) == 0 &&
            *(u32*)((char*)node + 0x28) == 0 &&
            *(u32*)((char*)node + 0x2C) == 0 &&
            *(u32*)((char*)node + 0x30) == 0 &&
            *(u32*)((char*)node + 0x34) == 0) {
            void* eraseNode = node;
            fn_1_266DB0(arg0 + 0x1C, &eraseNode);
        }
    }
}

extern "C" void fn_1_2653EC(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    void* saved = arg1_;
    void* slot;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    if (slot != (void*)(arg0 + 0x20)) {
        char* node = (char*)slot;
        if (*(void**)(node + 0x20) == 0) {
            s32 savedCount = *(s32*)(arg0 + 0x64);
            *(s32*)(arg0 + 0x64) = savedCount + 1;
            char* vec = (char*)fn_1_236D64(0xC, 0xE);
            *(s32*)(vec + 0) = 0;
            *(s32*)(vec + 4) = 0;
            *(s32*)(vec + 8) = 0;
            *(void**)(node + 0x20) = vec;
            fn_1_266C00(vec, *(s32*)(arg1 + 0x14));
            u32 i = 0;
            s32 off = 0;
            while (i < (u32)*(s32*)(arg1 + 0x20)) {
                for (s32 j = 0; j < 3; j++) {
                    u16* tri = (u16*)(*(u32*)(arg1 + 0x24) + off);
                    char* vert = *(char**)(vec + 8) + tri[j] * 12;
                    s32 prevIdx = (j == 0) ? 2 : j - 1;
                    u16 prevVal = tri[prevIdx];
                    u16 spE = prevVal;
                    {
                        u16* arr = *(u16**)(vert + 8);
                        u16* arrEnd = arr + *(s32*)(vert + 4);
                        u16* q = arr;
                        while (q != arrEnd && *q != prevVal) {
                            q++;
                        }
                        if (q == arrEnd) {
                            fn_1_2668D4(vert, arrEnd, 1, &spE);
                        }
                    }
                    s32 nextIdx = (j + 1) % 3;
                    u16 nextVal = tri[nextIdx];
                    u16 spC = nextVal;
                    {
                        u16* arr = *(u16**)(vert + 8);
                        u16* arrEnd = arr + *(s32*)(vert + 4);
                        u16* q = arr;
                        while (q != arrEnd && *q != nextVal) {
                            q++;
                        }
                        if (q == arrEnd) {
                            fn_1_2668D4(vert, arrEnd, 1, &spC);
                        }
                    }
                }
                off += 6;
                i += 1;
            }
            return;
        }
        *(s32*)(arg0 + 0x60) = *(s32*)(arg0 + 0x60) + 1;
        return;
    }
    {
        s32 savedCount = *(s32*)(arg0 + 0x64);
        *(s32*)(arg0 + 0x64) = savedCount + 1;
        char* vec = (char*)fn_1_236D64(0xC, 0xE);
        *(s32*)(vec + 0) = 0;
        *(s32*)(vec + 4) = 0;
        *(s32*)(vec + 8) = 0;
        void* newNode = fn_1_26668C(arg0 + 0x1C, &saved);
        *(void**)((char*)newNode + 0x14) = vec;
        void* var27 = arg0_;
        if (arg0 != 0) {
            var27 = arg0 + 8;
        }
        if (fn_1_2A6C20(saved, var27) == 0) {
            void* pair[2];
            pair[0] = var27;
            pair[1] = 0;
            fn_1_231E50(arg1 + 8,
                        *(char**)(arg1 + 0x10) + *(s32*)(arg1 + 0xC) * 8,
                        1, pair);
        }
    }
}

extern "C" s32 fn_1_265678(void* arg0_, void* arg1_, void* arg2_) {
    char* arg0 = (char*)arg0_;
    void* saved = arg1_;
    void* slot;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    if (slot == (void*)(arg0 + 0x20)) {
        void* node_ = fn_1_26668C(arg0 + 0x1C, &saved);
        char* node = (char*)node_;
        *(s32*)(node + 4) = 0;
        *(s32*)(node + 8) = 0;
        *(s32*)(node + 0xC) = 0;
        *(s32*)(node + 0x10) = 0;
        *(s32*)(node + 0x14) = 0;
        *(s32*)(node + 0x18) = 0;
        *(s32*)(node + 0x1C) = 0;
        *(s32*)(node + 0x20) = 0;
        *(s32*)(node + 0x24) = 0;
        *(s32*)(node + 0x28) = 0;
        void* var27 = arg0_;
        if (arg0 != 0) {
            var27 = arg0 + 8;
        }
        if (fn_1_2A6C20(saved, var27) == 0) {
            void* pair[2];
            pair[0] = var27;
            pair[1] = 0;
            fn_1_231E50((char*)saved + 8,
                        *(char**)((char*)saved + 0x10) +
                            *(s32*)((char*)saved + 0xC) * 8,
                        1, pair);
        }
        void* slot2;
        fn_1_26675C(&slot2, arg0 + 0x1C, &saved);
        char* spC = (char*)slot2;
        (void)fn_1_237424(arg2_);
        (void)fn_1_237424(arg2_);
        (void)fn_1_237424(arg2_);
        u8 flag1 = fn_1_2373F4(arg2_);
        u8 flag2 = fn_1_2373F4(arg2_);
        u8 flag3 = fn_1_2373F4(arg2_);
        u8 flag4 = fn_1_2373F4(arg2_);
        if (flag1 != 0) {
            if (*(void**)(spC + 0x10) != 0) {
                fn_1_236D24(*(void**)(spC + 0x10));
            }
            f32 f28 = fn_1_237474(arg2_);
            f32 f29 = fn_1_237474(arg2_);
            f32 f30 = fn_1_237474(arg2_);
            f32 f31 = fn_1_237474(arg2_);
            s32 cnt = fn_1_237424(arg2_);
            char* buf = (char*)fn_1_236CD0(cnt + 0x20, 0x15);
            *(void**)(spC + 0x10) = buf;
            *(s32*)(buf + 0) = cnt + 0x20;
            *(f32*)(buf + 0x10) = f28;
            *(f32*)(buf + 0x14) = f29;
            *(f32*)(buf + 0x18) = f30;
            *(f32*)(buf + 0x1C) = f31;
            fn_1_2374C4(arg2_, buf + 0x20, cnt);
        }
        if (flag2 != 0) {
            if (*(void**)(spC + 0x14) != 0) {
                fn_1_283538(*(void**)(spC + 0x14), 1);
            }
            char* tmp = (char*)fn_1_236D64(4, 0x15);
            if (tmp != 0) {
                *(void**)(tmp + 0) = 0;
            }
            *(void**)(spC + 0x14) = tmp;
            fn_1_283FD8(tmp, saved, arg2_);
        }
        if (flag3 != 0) {
            if (*(void**)(spC + 0x18) != 0) {
                fn_1_266550(*(void**)(spC + 0x18), 1);
            }
            char* tmp = (char*)fn_1_236D64(8, 0x15);
            if (tmp != 0) {
                fn_1_266540(tmp);
            }
            *(void**)(spC + 0x18) = tmp;
            fn_1_2665BC(tmp, saved, arg2_);
        }
        if (flag4 != 0) {
            void* existing = *(void**)(spC + 0x1C);
            if (existing != 0) {
                if (existing != 0) {
                    ((Slot2Fn*)(*(char**)existing))[2](existing, 1);
                }
            }
            char* tmp = (char*)fn_1_236D64(0x60, 0x13);
            *(s32*)(tmp + 4) = 0x60;
            if (tmp != 0) {
                *(void**)(tmp + 0) = lbl_1_data_3CF0;
                *(void**)(tmp + 0) = lbl_1_data_3616C;
                *(f32*)(tmp + 0x10) = lbl_1_bss_68C50[0];
                *(f32*)(tmp + 0x14) = lbl_1_bss_68C50[1];
                *(f32*)(tmp + 0x18) = lbl_1_bss_68C50[2];
                *(f32*)(tmp + 0x1C) = lbl_1_bss_68C50[3];
                fn_1_2F1758(tmp + 0x20, lbl_1_bss_68C50);
            }
            *(void**)(spC + 0x1C) = tmp;
            fn_1_285740(tmp, arg2_);
        }
        return 0;
    }
    return 1;
}

static inline s32 hashBytes(void* arg1_, s32* outCount) {
    char* arg1 = (char*)arg1_;
    s32 h = 0;
    s32 cnt = *(s32*)(arg1 + 0x14);
    s8* p = *(s8**)(arg1 + 0x18);
    s32 c = cnt;
    while (c != 0) {
        c--;
        h = ((h * 33) + *p) % 100000007;
        p++;
    }
    *outCount = cnt;
    return h;
}

extern "C" s32 fn_1_2659E8(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    void* saved = arg1_;
    void* slot;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    if (slot != (void*)(arg0 + 0x20)) {
        return 1;
    }
    s32 hashStruct[3];
    hashStruct[0] = 0;
    hashStruct[1] = 0;
    hashStruct[2] = 0;
    s32 cnt;
    s32 h = hashBytes(arg1_, &cnt);
    hashStruct[0] = h;
    hashStruct[1] = *(s32*)((char*)arg1_ + 0x14);
    hashStruct[2] = *(s32*)((char*)arg1_ + 0x20);
    void* found;
    fn_1_2667C0(&found, arg0 + 0x30, hashStruct);
    if (found != (void*)(arg0 + 0x34)) {
        *(s32*)(arg0 + 0x68) = *(s32*)(arg0 + 0x68) + 1;
        fn_1_265678(arg0_, arg1_, *(void**)((char*)found + 0x18));
        void* sub = *(void**)((char*)found + 0x18);
        if (sub != 0) {
            ((Slot2Fn*)(*(char**)sub))[2](sub, 1);
        }
        fn_1_266624(arg0 + 0x30, hashStruct);
        return 1;
    }
    *(s32*)(arg0 + 0x6C) = *(s32*)(arg0 + 0x6C) + 1;
    return 0;
}

extern "C" void fn_1_265BA8(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    s32 hashStruct[3];
    hashStruct[0] = 0;
    hashStruct[1] = 0;
    hashStruct[2] = 0;
    s32 cnt;
    s32 h = hashBytes(arg1_, &cnt);
    hashStruct[0] = h;
    hashStruct[1] = *(s32*)((char*)arg1_ + 0x14);
    hashStruct[2] = *(s32*)((char*)arg1_ + 0x20);
    fn_1_266624(arg0 + 0x30, hashStruct);
}

extern "C" void fn_1_265CB8(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    if (arg1_ != 0) {
        fn_1_2380DC(arg1_, lbl_1_rodata_1A5D4);
        fn_1_2380DC(arg1_, lbl_1_rodata_1A5E8, *(s32*)(arg0 + 0x40));
        fn_1_2380DC(arg1_, lbl_1_rodata_1A604, *(s32*)(arg0 + 0x44));
        fn_1_2380DC(arg1_, lbl_1_rodata_1A620, *(s32*)(arg0 + 0x48));
        fn_1_2380DC(arg1_, lbl_1_rodata_1A63C, *(s32*)(arg0 + 0x4C));
        fn_1_2380DC(arg1_, lbl_1_rodata_1A658, *(s32*)(arg0 + 0x50));
        fn_1_2380DC(arg1_, lbl_1_rodata_1A674, *(s32*)(arg0 + 0x54));
        fn_1_2380DC(arg1_, lbl_1_rodata_1A690, *(s32*)(arg0 + 0x58));
        fn_1_2380DC(arg1_, lbl_1_rodata_1A6AC, *(s32*)(arg0 + 0x5C));
        fn_1_2380DC(arg1_, lbl_1_rodata_1A6C8, *(s32*)(arg0 + 0x60));
        fn_1_2380DC(arg1_, lbl_1_rodata_1A6E4, *(s32*)(arg0 + 0x64));
        fn_1_2380DC(arg1_, lbl_1_rodata_1A700, *(s32*)(arg0 + 0x68));
        fn_1_2380DC(arg1_, lbl_1_rodata_1A718, *(s32*)(arg0 + 0x6C));
    }
}

extern "C" s32 fn_1_265E24(void* arg0_, void* arg1_, void* a2, s32 arg3) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    (void)a2;
    if (arg3 == 1) {
        fn_1_265BA8(arg0_, arg1_);
        void* var31 = arg0_;
        if (arg0 != 0) {
            var31 = arg0 + 8;
        }
        u32* e = *(u32**)(arg1 + 0x10);
        u32* eend = e + *(s32*)(arg1 + 0xC) * 2;
        while (e < eend) {
            if (*e == (u32)var31) {
                e = fn_1_97CE0(arg1 + 8, e);
            } else {
                e += 2;
            }
        }
        void* saved = arg1_;
        void* slot;
        fn_1_26675C(&slot, arg0 + 0x1C, &saved);
        if (slot == (void*)(arg0 + 0x20)) {
            return 0;
        }
        char* node = (char*)slot;
        fn_1_236D24(*(void**)(node + 0x10));
        fn_1_283538(*(void**)(node + 0x14), 1);
        fn_1_266550(*(void**)(node + 0x18), 1);
        void* sub = *(void**)(node + 0x1C);
        if (sub != 0) {
            ((Slot2Fn*)(*(char**)sub))[2](sub, 1);
        }
        void* vec = *(void**)(node + 0x20);
        if (vec != 0) {
            if (vec != 0) {
                fn_1_266CF0(vec, 0);
            }
            fn_1_236F64(vec, 0xC, 0xE);
        }
        *(s32*)(node + 0x10) = 0;
        *(s32*)(node + 0x14) = 0;
        *(s32*)(node + 0x18) = 0;
        *(s32*)(node + 0x1C) = 0;
        *(s32*)(node + 0x20) = 0;
        if (*(u32*)(node + 0x24) == 0 && *(u32*)(node + 0x28) == 0 &&
            *(u32*)(node + 0x2C) == 0 && *(u32*)(node + 0x30) == 0 &&
            *(u32*)(node + 0x34) == 0) {
            return 2;
        }
    }
    return 0;
}

extern "C" void* fn_1_265FBC(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_34068;
    *(void**)(arg0 + 0) = lbl_1_data_360FC;
    fn_1_2325D4(arg0 + 8, lbl_1_data_34068, arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_3612C;
    *(void**)(arg0 + 8) = (void*)(lbl_1_data_3612C + 0xC);
    char local14[4];
    char local10[4];
    fn_1_266E30(arg0 + 0x1C, local10, local14);
    char local8[4];
    char localC[4];
    fn_1_266EB0(arg0 + 0x30, (u8*)local8);
    (void)localC;
    void* tmp = fn_1_236D64(0x30, 0x13);
    *(s32*)((char*)tmp + 4) = 0x30;
    if (tmp != 0) {
        fn_1_280F28(tmp);
    }
    *(void**)(arg0 + 0x2C) = tmp;
    *(s32*)(arg0 + 0x40) = 0;
    *(s32*)(arg0 + 0x44) = 0;
    *(s32*)(arg0 + 0x48) = 0;
    *(s32*)(arg0 + 0x4C) = 0;
    *(s32*)(arg0 + 0x50) = 0;
    *(s32*)(arg0 + 0x54) = 0;
    *(s32*)(arg0 + 0x58) = 0;
    *(s32*)(arg0 + 0x5C) = 0;
    *(s32*)(arg0 + 0x60) = 0;
    *(s32*)(arg0 + 0x64) = 0;
    *(s32*)(arg0 + 0x68) = 0;
    *(s32*)(arg0 + 0x6C) = 0;
    return arg0_;
}
