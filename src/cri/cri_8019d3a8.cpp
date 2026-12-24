// cri unit .text 0x8019D3A8-0x8019D494: opens a stream object from its header.
// Calls fn_8019D494 (the header parser in the next unit) and copies header fields into the object.

extern "C" {
int fn_8019D494(unsigned char* arg0, int arg1, short* arg2, unsigned char* arg3, unsigned char* arg4,
                unsigned char* arg5, unsigned char* arg6, int* arg7, int* arg8, int* arg9, short* arg10);

short fn_8019D3A8(void* arg0, void* arg1, int arg2) {
    char* obj = (char*)arg0;
    short sp18;
    *(short*)(obj + 0x2) = 1;
    if (fn_8019D494((unsigned char*)arg1, arg2, &sp18, (unsigned char*)obj + 0xC, (unsigned char*)obj + 0xD,
                    (unsigned char*)obj + 0xF, (unsigned char*)obj + 0xE, (int*)(obj + 0x14),
                    (int*)(obj + 0x18), (int*)(obj + 0x10), (short*)(obj + 0x9A)) < 0) {
        return 0;
    }
    *(short*)(obj + 0x1C) = 0;
    *(short*)(obj + 0x26) = 0;
    *(short*)(obj + 0x24) = 0;
    *(int*)(obj + 0x34) = 0;
    *(int*)(obj + 0x30) = 0;
    *(int*)(obj + 0x2C) = 0;
    *(int*)(obj + 0x28) = 0;
    *(int*)(obj + 0x20) = 0;
    *(int*)(obj + 0x50) = (signed char)obj[0xE];
    *(int*)(obj + 0x54) = (signed char)obj[0xF];
    *(int*)(obj + 0x58) = *(int*)(obj + 0x10);
    *(int*)(obj + 0x5C) = *(int*)(obj + 0x3C);
    *(int*)(obj + 0x60) = *(int*)(obj + 0x40);
    *(int*)(obj + 0x64) = *(int*)(obj + 0x44);
    *(int*)(obj + 0x8C) = 0;
    *(int*)(obj + 0x88) = 0;
    *(short*)(obj + 0x98) = 2;
    return sp18;
}
}
