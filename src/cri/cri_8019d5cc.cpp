// cri unit .text 0x8019D5CC-0x8019D7C8: clears two object tables and sets status 2.
// Objects are reached through a vtable; slot offsets come from the retail asm.
// Table counts are the signed byte at +0x2, the tables start at +0x4 and +0xC.

#define VT(vt, off) (*(void**)((char*)(vt) + (off)))

extern "C" {
void* memset(void*, int, unsigned long);
void fn_8019D7C8(void);
void fn_8019D7E8(void);

struct CriOut {
    void* ptr;
    unsigned int size;
};

void fn_8019D5CC(void* arg0) {
    char* p = (char*)arg0;
    int n = (signed char)p[2];
    int i;
    for (i = 0; i < n; i++) {
        *(int*)(p + 0x14 + i * 4) = 0;
    }
    *(int*)(p + 0x2C) = 0;
    for (i = 0; i < n; i++) {
        char* obj = *(char**)(p + 0x4 + i * 4);
        void** vt = *(void***)obj;
        ((void (*)(void*, void**))VT(vt, 0x14))(obj, vt);
        int r = ((int (*)(void*, int, void**))VT(vt, 0x24))(obj, 0, vt);
        CriOut out;
        ((void (*)(void*, int, int, CriOut*))VT(vt, 0x18))(obj, 0, r, &out);
        memset(out.ptr, 0, out.size);
        ((void (*)(void*, int, CriOut*))VT(vt, 0x1C))(obj, 0, &out);
    }
    for (i = 0; i < n; i++) {
        char* obj = *(char**)(p + 0xC + i * 4);
        void** vt = *(void***)obj;
        ((void (*)(void*, void**))VT(vt, 0x14))(obj, vt);
        int r = ((int (*)(void*, int, void**))VT(vt, 0x24))(obj, 0, vt);
        CriOut out;
        ((void (*)(void*, int, int, CriOut*))VT(vt, 0x18))(obj, 0, r, &out);
        memset(out.ptr, 0, out.size);
        ((void (*)(void*, int, CriOut*))VT(vt, 0x1C))(obj, 0, &out);
    }
    p[1] = 2;
}

void fn_8019D784(void* arg0) {
    if (arg0 != 0) {
        fn_8019D7E8();
        memset(arg0, 0, 0x30);
        fn_8019D7C8();
    }
}
}
