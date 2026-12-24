// cri unit .text 0x8019C5CC-0x8019C644: mode/submode lookup and a signed byte read.

extern "C" {
int fn_8019C5CC(void* arg0) {
    char* p = (char*)arg0;
    short mode = *(short*)(p + 0x98);
    short sub = *(short*)(p + 0x9A);
    if (mode == 0) {
        return 0x10;
    }
    if (mode == 2) {
        if (sub == 2) {
            return 4;
        }
        if (sub == 1) {
            return 8;
        }
        return 0x10;
    }
    if (mode == 1 && sub == 2) {
        return 4;
    }
    return 0x10;
}

signed char fn_8019C638(void* arg0) {
    return (signed char)*(unsigned char*)((char*)arg0 + 0xE);
}
}
