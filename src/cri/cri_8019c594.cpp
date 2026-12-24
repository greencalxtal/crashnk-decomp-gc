// cri unit .text 0x8019C594-0x8019C5AC: null-safe field read.

extern "C" {
int fn_8019C594(void* arg0) {
    if (arg0 == 0) {
        return 0;
    }
    return *(int*)((char*)arg0 + 0x2C);
}
}
