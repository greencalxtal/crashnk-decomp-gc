// REL unit .text 0x6C5CC..0x6C634: set the bound object's scale and reset its
// two 64-bit times; set the first of them.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

extern "C" void fn_1_184708(void* self, void* arg);

extern "C" void fn_1_6C5CC(char* self, float value) {
    char* obj = *(char**)self;
    *(float*)(obj + 0xB0) = value;
    fn_1_184708(*(void**)(obj + 0x1C), obj);
    *(long long*)(*(char**)self + 0xB8) = 0;
    *(long long*)(*(char**)self + 0xC0) = 0;
}

extern "C" void fn_1_6C620(char* self, int time) {
    *(long long*)(*(char**)self + 0xB8) = time;
}
