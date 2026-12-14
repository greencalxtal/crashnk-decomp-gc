// REL unit .text 0x2889DC..0x288BF4 region:
// fn_1_2889DC sums slot 0x54(arg0,i) over i<
// *(arg0+0x24) twice (for the two 0x10-stride records
// at arg0+0x4C and arg0+0x58), calling
// fn_1_2574E0(rec+4, sum, &lbl_1_data_36488) and
// copying rec+0xC to rec+0. fn_1_288A9C is the same
// with sum 0. fn_1_288B24 collects items at
// arg0+0x28 whose byte at +0x18 has bit 0x40 into
// the list at arg0+0x2C via fn_1_23A1C8.
// fn_1_288BC0 copies arg1's pair into arg0+0x5C/
// +0x60 and into the toggle-indexed record at
// arg0+0x40.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_36488[];

typedef s32 (*Slot54Fn)(void* self, s32 idx);

extern "C" {
void fn_1_2889DC(void* arg0);
void fn_1_288A9C(void* arg0);
void fn_1_288B24(void* arg0);
void fn_1_288BC0(void* arg0, void* arg1);
void fn_1_2574E0(void* p, s32 value, void* data);
void fn_1_23A1C8(void* vec, void* pos, s32 one, void* item);
}

extern "C" void fn_1_2889DC(void* arg0_) {
    char* arg0 = (char*)arg0_;
    s32 iter;
    s32 off;
    for (iter = 0, off = 0; iter < 2; iter++, off += 0x10) {
        s32 sum = 0;
        s32 i;
        char* rec1;
        char* rec2;
        for (i = 0; i < *(s32*)(arg0 + 0x24); i++) {
            sum += ((Slot54Fn*)(*(char**)arg0_))[21](arg0_, i);
        }
        rec1 = *(char**)(arg0 + 0x4C) + off;
        fn_1_2574E0(rec1 + 4, sum, lbl_1_data_36488);
        *(s32*)rec1 = *(s32*)(rec1 + 0xC);
        rec2 = *(char**)(arg0 + 0x58) + off;
        fn_1_2574E0(rec2 + 4, sum, lbl_1_data_36488);
        *(s32*)rec2 = *(s32*)(rec2 + 0xC);
    }
}

extern "C" void fn_1_288A9C(void* arg0_) {
    char* arg0 = (char*)arg0_;
    s32 iter;
    s32 off;
    for (iter = 0, off = 0; iter < 2; iter++, off += 0x10) {
        char* rec1 = *(char**)(arg0 + 0x4C) + off;
        char* rec2;
        fn_1_2574E0(rec1 + 4, 0, lbl_1_data_36488);
        *(s32*)rec1 = *(s32*)(rec1 + 0xC);
        rec2 = *(char**)(arg0 + 0x58) + off;
        fn_1_2574E0(rec2 + 4, 0, lbl_1_data_36488);
        *(s32*)rec2 = *(s32*)(rec2 + 0xC);
    }
}

extern "C" void fn_1_288B24(void* arg0_) {
    char* arg0 = (char*)arg0_;
    void** p;
    void** end;
    *(s32*)(arg0 + 0x30) = 0;
    p = *(void***)(arg0 + 0x28);
    end = p + *(s32*)(arg0 + 0x24);
    while (p != end) {
        char* item = (char*)*p;
        if ((*(u8*)(item + 0x18) & 0x40) != 0) {
            fn_1_23A1C8(arg0 + 0x2C,
                        *(char**)(arg0 + 0x34) +
                            *(s32*)(arg0 + 0x30) * 4,
                        1, p);
        }
        p += 1;
    }
}

extern "C" void fn_1_288BC0(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* rec;
    *(s32*)(arg0 + 0x5C) = *(s32*)arg1;
    *(f32*)(arg0 + 0x60) = *(f32*)(arg1 + 4);
    rec = *(char**)(arg0 + 0x40) + *(s32*)(arg0 + 0x68) * 8;
    *(s32*)rec = *(s32*)(arg0 + 0x5C);
    *(f32*)(rec + 4) = *(f32*)(arg0 + 0x60);
}
