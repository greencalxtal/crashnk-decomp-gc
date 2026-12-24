// cri unit .text 0x8019C4CC-0x8019C584: handle accessors and two forwarders.
// Offsets from the retail asm: +0x8 handle, +0xA2..+0xA6 s16 fields, +0xA8/+0xAC pointers.

extern "C" {
void fn_801A53D8(int, void*, void*);
void fn_801A53A4(int, short, short, short);
void fn_801A53B4(int, void*, void*);
void fn_801A5388(int, void*, void*, void*);

void fn_8019C4CC(void* arg0) {
    char* p = (char*)arg0;
    fn_801A53D8(*(int*)(p + 0x8), p + 0xA8, p + 0xAC);
    fn_801A53A4(*(int*)(p + 0x8), *(short*)(p + 0xA2), *(short*)(p + 0xA4), *(short*)(p + 0xA6));
}

void fn_8019C518(void* arg0) {
    char* p = (char*)arg0;
    fn_801A53B4(*(int*)(p + 0x8), p + 0xA8, p + 0xAC);
    fn_801A5388(*(int*)(p + 0x8), p + 0xA2, p + 0xA4, p + 0xA6);
}

short fn_8019C564(void* arg0, int arg1) {
    char* q = (char*)arg0 + (arg1 << 1);
    return *(short*)(q + 0xD2);
}

short fn_8019C574(void* arg0) {
    return *(short*)((char*)arg0 + 0xD0);
}

int fn_8019C57C(void* arg0) {
    return *(int*)((char*)arg0 + 0xBC);
}
}
