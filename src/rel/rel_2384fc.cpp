// REL unit .text 0x2384FC..0x2385D8: fn_1_2384FC releases every
// registered stream object (slot 8) and clears the count;
// fn_1_238584 zero-initialises a stream object (vtable stores
// then nine zero words at +8..+0x28).

typedef signed long s32;

extern char lbl_1_data_340F8[];
extern char lbl_1_data_3CF0[];

extern "C" {
s32 fn_1_2384FC();
void fn_1_238584(void* arg0);
void* fn_1_238C60();
}

extern "C" s32 fn_1_2384FC() {
    char* singleton = (char*)fn_1_238C60();
    char* head = *(char**)(singleton + 8);
    s32 i = 0;
    s32 off = 0;
    while (i < *(s32*)(head + 4)) {
        void* entry = *(void**)(*(char**)(head + 0) + off);
        if (entry != 0) {
            ((void (**)(void*, int))*(void**)entry)[8 / 4](entry, 1);
        }
        i++;
        off += 4;
    }
    *(s32*)(head + 4) = 0;
    return 0;
}

extern "C" void fn_1_238584(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_340F8;
    *(s32*)(arg0 + 8) = 0;
    *(s32*)(arg0 + 0xC) = 0;
    *(s32*)(arg0 + 0x10) = 0;
    *(s32*)(arg0 + 0x14) = 0;
    *(s32*)(arg0 + 0x18) = 0;
    *(s32*)(arg0 + 0x1C) = 0;
    *(s32*)(arg0 + 0x20) = 0;
    *(s32*)(arg0 + 0x24) = 0;
    *(s32*)(arg0 + 0x28) = 0;
}
