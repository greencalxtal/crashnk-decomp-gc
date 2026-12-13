// REL unit .text 0x2381E8..0x2383D4: fn_1_2381E8 writes a
// newline byte and flushes through fn_1_2385D8; fn_1_238234 and
// fn_1_2382F4 find-or-create stream objects in the registry
// list at the singleton's +8 (slot 0xC / slot 0x10 match);
// fn_1_2383D4 creates a small registered object.

typedef unsigned int u32;
typedef signed long s32;

extern char lbl_1_data_34114[];
extern char lbl_1_data_34160[];
extern char lbl_1_data_34178[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_2381E8(void* arg0);
void* fn_1_238234(s32 arg0);
void* fn_1_2382F4(s32 arg0, s32 arg1);
s32 fn_1_2383D4();
void fn_1_238660(void* stream, void* buf, u32 n);
void fn_1_2385D8(void* stream);
void* fn_1_238C60();
void* fn_1_236D64(int size, int align);
void fn_1_238584(void* arg0);
void fn_1_236A84(void* listObj, s32 n, int elem);
}

extern "C" void* fn_1_2381E8(void* arg0_) {
    char* arg0 = (char*)arg0_;
    unsigned char byte = 0xA;
    fn_1_238660(*(void**)(arg0 + 8), &byte, 1);
    fn_1_2385D8(*(void**)(arg0 + 8));
    return arg0_;
}

extern "C" void* fn_1_238234(s32 arg0) {
    char* singleton = (char*)fn_1_238C60();
    s32 i = 0;
    s32 off = 0;
    for (;;) {
        char* head = *(char**)(singleton + 8);
        if (i >= *(s32*)(head + 4)) {
            char* created = (char*)fn_1_236D64(0x2C, 3);
            *(s32*)(created + 4) = 0x2C;
            if (created != 0) {
                fn_1_238584(created);
                *(void**)(created + 0) = lbl_1_data_34178;
                *(s32*)(created + 8) = *(s32*)(created + 8) | 1;
            }
            return created;
        }
        void* entry = *(void**)(*(char**)(head + 0) + off);
        void* found = ((void* (**)(void*, s32))*(void**)entry)[0xC / 4](entry, arg0);
        if (found != 0) {
            return found;
        }
        i++;
        off += 4;
    }
}

extern "C" void* fn_1_2382F4(s32 arg0, s32 arg1) {
    char* singleton = (char*)fn_1_238C60();
    s32 i = 0;
    s32 off = 0;
    for (;;) {
        char* head = *(char**)(singleton + 8);
        if (i >= *(s32*)(head + 4)) {
            char* created = (char*)fn_1_236D64(0x2C, 3);
            *(s32*)(created + 4) = 0x2C;
            if (created != 0) {
                fn_1_238584(created);
                *(void**)(created + 0) = lbl_1_data_34178;
                *(s32*)(created + 8) = *(s32*)(created + 8) | 1;
            }
            return created;
        }
        void* entry = *(void**)(*(char**)(head + 0) + off);
        void* found = ((void* (**)(void*, s32, s32))*(void**)entry)[0x10 / 4](entry, arg0,
                                                                              arg1);
        if (found != 0) {
            return found;
        }
        if (found != 0) {
            ((void (**)(void*, int))*(void**)found)[8 / 4](found, 1);
        }
        i++;
        off += 4;
    }
}

extern "C" s32 fn_1_2383D4() {
    char* singleton = (char*)fn_1_238C60();
    char* created = (char*)fn_1_236D64(8, 0);
    *(s32*)(created + 4) = 8;
    if (created != 0) {
        *(void**)(created + 0) = lbl_1_data_3CF0;
        *(void**)(created + 0) = lbl_1_data_34160;
        *(void**)(created + 0) = lbl_1_data_34114;
    }
    char* head = *(char**)(singleton + 8);
    s32 count = *(s32*)(head + 4);
    if (count == (s32)(*(u32*)(head + 8) & 0x7FFFFFFF)) {
        s32 grow = count != 0 ? count * 2 : 1;
        fn_1_236A84(head, grow, 4);
    }
    s32 oldCount = *(s32*)(head + 4);
    *(s32*)(head + 4) = oldCount + 1;
    *(void**)(*(char**)(head + 0) + oldCount * 4) = created;
    return 0;
}
