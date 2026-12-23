// REL unit .text 0x23F1C8..0x23F1D4: stores arg1/arg2 at
// arg0+0x18B8/+0x18BC.

extern "C" void fn_1_23F1C8(void* arg0, void* arg1, void* arg2) {
    *(void**)((char*)arg0 + 0x18B8) = arg1;
    *(void**)((char*)arg0 + 0x18BC) = arg2;
}
