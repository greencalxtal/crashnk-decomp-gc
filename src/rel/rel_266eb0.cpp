// REL unit .text 0x266EB0..0x2672D8: fn_1_266EB0 small
// init (+0/+4 zero, byte from arg1 at +8, ptr-to-+4 at
// +0xC); fn_1_266ED0 recursive tree destroy (recurse
// +4/+0, stamp chain 3616C then 3CF0 at +0x10,
// fn_1_236F64 free 0xC0/0x13); fn_1_266F5C node builder
// (fn_1_236D64 alloc 0xC0/0x13, stamps, bss_68C50 vec
// at +0x20, fn_1_2F1758, fn_1_237424 bit split drives
// recursion into +0/+4, fn_1_285740, arg3 transform
// via fn_1_2F1884/fn_1_2F1F24 into +0x80..0xAC or copy
// of +0x30 block, leaf depth *(arg1+0x24)+bits*6 at
// +0x70); fn_1_267184 free passthrough (0xC0/0x13);
// fn_1_2671AC list builder appending arg2+6*i items
// then fn_1_267AA0, freeing the buffer.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_3616C[];
extern char lbl_1_data_3CF0[];
extern f32 lbl_1_bss_68C50[];

extern "C" {
void fn_1_266EB0(void* arg0, u8* arg1);
void fn_1_266ED0(void* arg0, void* arg1);
void* fn_1_266F5C(void* arg0, void* arg1, void* arg2, void* arg3);
void fn_1_267184(void* arg0);
void* fn_1_2671AC(void* arg0, void* arg1, s32 arg2, u32 arg3);
void* fn_1_236D64(u32 size, int align);
void* fn_1_236F64(void* ptr, u32 size, int align);
void fn_1_236D24(void* ptr);
s32 fn_1_237424(void* arg0);
void fn_1_285740(void* self, void* arg);
void fn_1_2F1758(void* out, void* src, void* stamp);
void fn_1_2F1884(void* out, void* src);
void fn_1_2F1F24(void* out, void* a, void* b);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
void* fn_1_267AA0(void* arg0, void* arg1, void* list, int zero);
}

extern "C" void fn_1_266EB0(void* arg0_, u8* arg1) {
    char* arg0 = (char*)arg0_;
    *(s32*)(arg0 + 0) = 0;
    *(s32*)(arg0 + 4) = 0;
    *(u8*)(arg0 + 8) = *arg1;
    *(void**)(arg0 + 0xC) = arg0 + 4;
}

extern "C" void fn_1_266ED0(void* arg0, void* arg1_) {
    char* arg1 = (char*)arg1_;
    if (arg1 != 0) {
        fn_1_266ED0(arg0, *(void**)(arg1 + 4));
        fn_1_266ED0(arg0, *(void**)(arg1 + 0));
        if (arg1 != 0) {
            if (arg1 + 0x10 != 0) {
                *(void**)(arg1 + 0x10) = lbl_1_data_3616C;
                if (arg1 + 0x10 != 0) {
                    *(void**)(arg1 + 0x10) = lbl_1_data_3CF0;
                }
            }
            fn_1_236F64(arg1_, 0xC0, 0x13);
        }
    }
}

extern "C" void* fn_1_266F5C(void* arg0, void* arg1, void* arg2_,
                             void* arg3_) {
    char* arg1c = (char*)arg1;
    char* arg3 = (char*)arg3_;
    void* node_ = fn_1_236D64(0xC0, 0x13);
    char* node = (char*)node_;
    if (node != 0) {
        *(void**)(node + 0) = 0;
        *(void**)(node + 4) = 0;
        *(void**)(node + 0x10) = lbl_1_data_3CF0;
        *(void**)(node + 0x10) = lbl_1_data_3616C;
        *(f32*)(node + 0x20) = lbl_1_bss_68C50[0];
        *(f32*)(node + 0x24) = lbl_1_bss_68C50[1];
        *(f32*)(node + 0x28) = lbl_1_bss_68C50[2];
        *(f32*)(node + 0x2C) = lbl_1_bss_68C50[3];
        fn_1_2F1758(node + 0x30, lbl_1_bss_68C50, lbl_1_data_3CF0);
        *(s32*)(node + 0x70) = 0;
    }
    u32 flags = (u32)fn_1_237424(arg2_);
    u32 bit31 = flags >> 31;
    u32 bit30 = (flags >> 30) & 1;
    u32 low = flags & 0x0FFFFFFF;
    fn_1_285740(node + 0x10, arg2_);
    if (arg3 != 0) {
        f32 local10[16];
        f32 local50[12];
        fn_1_2F1884(local10, arg3 + 0x30);
        fn_1_2F1F24(local50, local10, node + 0x30);
        *(f32*)(node + 0x80) = local50[0];
        *(f32*)(node + 0x84) = local50[1];
        *(f32*)(node + 0x88) = local50[2];
        *(f32*)(node + 0x8C) = local50[3];
        *(f32*)(node + 0x90) = local50[4];
        *(f32*)(node + 0x94) = local50[5];
        *(f32*)(node + 0x98) = local50[6];
        *(f32*)(node + 0x9C) = local50[7];
        *(f32*)(node + 0xA0) = local50[8];
        *(f32*)(node + 0xA4) = local50[9];
        *(f32*)(node + 0xA8) = local50[10];
        *(f32*)(node + 0xAC) = local50[11];
    } else {
        *(f32*)(node + 0x80) = *(f32*)(node + 0x30);
        *(f32*)(node + 0x84) = *(f32*)(node + 0x34);
        *(f32*)(node + 0x88) = *(f32*)(node + 0x38);
        *(f32*)(node + 0x8C) = *(f32*)(node + 0x3C);
        *(f32*)(node + 0x90) = *(f32*)(node + 0x40);
        *(f32*)(node + 0x94) = *(f32*)(node + 0x44);
        *(f32*)(node + 0x98) = *(f32*)(node + 0x48);
        *(f32*)(node + 0x9C) = *(f32*)(node + 0x4C);
        *(f32*)(node + 0xA0) = *(f32*)(node + 0x50);
        *(f32*)(node + 0xA4) = *(f32*)(node + 0x54);
        *(f32*)(node + 0xA8) = *(f32*)(node + 0x58);
        *(f32*)(node + 0xAC) = *(f32*)(node + 0x5C);
    }
    if (bit31 != 0) {
        *(void**)(node + 0) = fn_1_266F5C(arg0, arg1, arg2_, node_);
    }
    if (bit30 != 0) {
        *(void**)(node + 4) = fn_1_266F5C(arg0, arg1, arg2_, node_);
    }
    if (bit31 == 0 && bit30 == 0) {
        *(s32*)(node + 0x70) = *(s32*)(arg1c + 0x24) + (s32)low * 6;
    }
    return node_;
}

extern "C" void fn_1_267184(void* arg0) {
    fn_1_236F64(arg0, 0xC0, 0x13);
}

extern "C" void* fn_1_2671AC(void* arg0_, void* arg1, s32 arg2, u32 arg3) {
    struct List {
        s32 f0;
        s32 count;
        u32 data;
    };
    s32 step = 0;
    u32 i = 0;
    s32 sp8 = arg2;
    *(void**)((char*)arg0_ + 4) = &sp8;
    struct List list;
    list.f0 = 0;
    list.count = 0;
    list.data = 0;
    s32 item = 0;
    while (i < arg3) {
        item = sp8 + step;
        fn_1_23A1C8(&list, (void*)(list.data + list.count * 4), 1, &item);
        step += 6;
        i += 1;
    }
    *(void**)((char*)arg0_ + 0) = fn_1_267AA0(arg0_, arg1, &list, 0);
    if (list.data != 0) {
        fn_1_236D24((void*)list.data);
    }
    return arg0_;
}
