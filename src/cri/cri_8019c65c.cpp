// cri unit .text 0x8019C65C-0x8019C668: two word stores.

extern "C" {
void fn_8019C65C(void* arg0, int arg1, int arg2) {
    *(int*)((char*)arg0 + 0x78) = arg1;
    *(int*)((char*)arg0 + 0x7C) = arg2;
}
}
