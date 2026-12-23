// REL unit .text 0x2881F8..0x288638 region:
// fn_1_2881F8 deleting dtor: vt 364FC at +0 and
// 364FC+0x1C at +0x14, slot 0xC and slot 0x48 on
// arg0 with &lbl_1_data_364FC in r4, release the
// sub-lists at +0x74/+0x50/+0x44/+0x38 (flag 0) and
// the buffers at +0x34/+0x28, vt 3655C then 3CF0
// at +0x14, vt 33EC4 then 33E84, fn_1_2A6B1C(arg0,1),
// fn_1_2321F8(arg0+8,0), vt 3CF0, free for flag>0.
// fn_1_288404 link arg1 into arg0's +0x20 list
// (and +0x2C when its +0x18 byte has bit 0x40),
// back-link, fn_1_231E50 record append when
// fn_1_2A6C20()==0, slot 0x5C notification.
// fn_1_288524 unlink arg1 from arg0 (both lists)
// with slot 0x5C, clear arg1+0x24, erase arg0 from
// arg1's +8 list; returns 1 when found.

typedef unsigned char u8;
typedef short s16;
typedef signed int s32;
typedef unsigned int u32;

extern char lbl_1_data_33E84[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_364FC[];
extern char lbl_1_data_3655C[];
extern char lbl_1_data_3CF0[];

typedef void (*SlotCFn)(void* self, void* spare);
typedef void (*Slot48Fn)(void* self, void* spare);
typedef void (*Slot5CFn)(void* self);

extern "C" {
void* fn_1_2881F8(void* arg0, s16 arg1);
void fn_1_288404(void* arg0, void* arg1);
s32 fn_1_288524(void* arg0, void* arg1);

void fn_1_289550(void* self, s32 zero);
void fn_1_2894F0(void* self, s32 zero);
void fn_1_289490(void* self, s32 zero);
void fn_1_236D24(void* ptr);
void fn_1_236F64(void* ptr, s32 size, s32 align);
void fn_1_2A6B1C(void* self, int one);
void fn_1_2321F8(void* p, int zero);
void fn_1_23A1C8(void* vec, void* pos, s32 one, void** item);
s32 fn_1_2A6C20(void* arg1, void* arg0);
void fn_1_231E50(void* vec, void* pos, s32 one, void* rec);
void fn_1_25AE08(void* list, void* elem);
void* fn_1_97CE0(void* vec, void* pos);
}

extern "C" void* fn_1_2881F8(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)arg0 = lbl_1_data_364FC;
        *(void**)(arg0 + 0x14) = lbl_1_data_364FC + 0x1C;
        ((SlotCFn*)(*(char**)arg0_))[3](arg0_, lbl_1_data_364FC);
        ((Slot48Fn*)(*(char**)arg0_))[18](arg0_,
                                          lbl_1_data_364FC);
        fn_1_289550(arg0 + 0x74, 0);
        fn_1_2894F0(arg0 + 0x50, 0);
        fn_1_2894F0(arg0 + 0x44, 0);
        fn_1_289490(arg0 + 0x38, 0);
        if (*(void**)(arg0 + 0x34) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0x34));
        }
        if (*(void**)(arg0 + 0x28) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0x28));
        }
        *(void**)(arg0 + 0x14) = lbl_1_data_3655C;
        *(void**)(arg0 + 0x14) = lbl_1_data_3CF0;
        *(void**)arg0 = lbl_1_data_33EC4;
        *(void**)arg0 = lbl_1_data_33E84;
        fn_1_2A6B1C(arg0_, 1);
        fn_1_2321F8(arg0 + 8, 0);
        *(void**)arg0 = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(s32*)(arg0 + 4), 7);
        }
    }
    return arg0_;
}

extern "C" void fn_1_288404(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void** p = *(void***)(arg0 + 0x28);
    void** end = p + *(s32*)(arg0 + 0x24);
    void* local = arg1;
    while (p != end && *p != arg1) {
        p += 1;
    }
    if (p == end) {
        char* item = (char*)arg1;
        fn_1_23A1C8(arg0 + 0x20, end, 1, &local);
        *(void**)(item + 0x24) = arg0_;
        if ((*(u8*)(item + 0x18) & 0x40) != 0) {
            fn_1_23A1C8(arg0 + 0x2C,
                        *(char**)(arg0 + 0x34) +
                            *(s32*)(arg0 + 0x30) * 4,
                        1, &local);
        }
        if (fn_1_2A6C20(arg1, arg0_) == 0) {
            struct Rec {
                void* p;
                u32 w;
            };
            Rec rec;
            rec.p = arg0_;
            rec.w = rec.w & 0xFF000000u;
            ((u8*)&rec.w)[3] = 0;
            fn_1_231E50((char*)arg1 + 8,
                        *(char**)((char*)arg1 + 0x10) +
                            *(s32*)((char*)arg1 + 0xC) * 8,
                        1, &rec);
        }
        ((Slot5CFn*)(*(char**)arg0_))[23](arg0_);
    }
}

extern "C" s32 fn_1_288524(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    void** p = *(void***)(arg0 + 0x28);
    void** end = p + *(s32*)(arg0 + 0x24);
    void** q;
    void** qEnd;
    while (p != end && *p != arg1_) {
        p += 1;
    }
    if (p == end) {
        return 0;
    }
    fn_1_25AE08(arg0 + 0x20, p);
    q = *(void***)(arg0 + 0x34);
    qEnd = q + *(s32*)(arg0 + 0x30);
    while (q != qEnd && *q != arg1_) {
        q += 1;
    }
    if (q != qEnd) {
        fn_1_25AE08(arg0 + 0x2C, q);
    }
    ((Slot5CFn*)(*(char**)arg0_))[23](arg0_);
    *(s32*)(arg1 + 0x24) = 0;
    p = *(void***)(arg1 + 0x10);
    while ((char*)p <
           *(char**)(arg1 + 0x10) + *(s32*)(arg1 + 0xC) * 8) {
        if (*p == arg0_) {
            p = (void**)fn_1_97CE0(arg1 + 8, p);
        } else {
            p += 2;
        }
    }
    return 1;
}
