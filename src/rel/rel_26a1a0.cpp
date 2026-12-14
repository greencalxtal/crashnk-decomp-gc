// REL unit .text 0x26A1A0..0x26A2F4: fn_1_26A1A0 calls
// fn_1_383CC(self+0xEC), fn_1_382F8(self+0xF8),
// fn_1_383CC(self+0xC8). fn_1_26A1E0 iterates the
// 8-byte records at *(arg0+0xF4) (count *(arg0+0xF0)):
// copies each record to a local pair for
// fn_1_270D60(arg0,&pair), and when arg1 is non-null
// builds a stamp struct at sp+0x10 (vt chain
// 3CF0/3CFC/36244, word from lbl_1_rodata_1B400 then
// lbl_1_rodata_1B408, record words at +0x1C/+0x20) for
// slot +0xC on arg1, then restamps vt
// 36244/3CFC/3CF0.

typedef signed int s32;

extern char lbl_1_data_36244[];
extern char lbl_1_data_3CFC[];
extern char lbl_1_data_3CF0[];
extern char lbl_1_rodata_1B400[];
extern char lbl_1_rodata_1B408[];

typedef void (*SlotCFn)(void* self, void* arg);

struct StampStruct {
    void* vt;
    void* gap;
    void* w;
    void* a;
    void* b;
};

extern "C" {
void fn_1_26A1A0(void* self);
void fn_1_26A1E0(void* arg0, void* arg1);
void fn_1_383CC(void* self);
void fn_1_382F8(void* self);
void fn_1_270D60(void* arg0, void* pair);
}

extern "C" void fn_1_26A1A0(void* self_) {
    char* self = (char*)self_;
    fn_1_383CC(self + 0xEC);
    fn_1_382F8(self + 0xF8);
    fn_1_383CC(self + 0xC8);
}

extern "C" void fn_1_26A1E0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void** p = *(void***)(arg0 + 0xF4);
    void** end = p + *(s32*)(arg0 + 0xF0) * 2;
    while (p != end) {
        void* pair[2];
        pair[0] = p[0];
        pair[1] = p[1];
        fn_1_270D60(arg0_, pair);
        if (arg1 != 0) {
            StampStruct s;
            s.vt = lbl_1_data_3CF0;
            s.w = *(void**)lbl_1_rodata_1B400;
            s.vt = lbl_1_data_3CFC;
            s.vt = lbl_1_data_36244;
            s.a = p[0];
            s.b = p[1];
            s.w = *(void**)lbl_1_rodata_1B408;
            ((SlotCFn*)(*(char**)arg1))[3](arg1, &s);
            s.vt = lbl_1_data_36244;
            s.vt = lbl_1_data_3CFC;
            s.vt = lbl_1_data_3CF0;
        }
        p += 2;
    }
}
