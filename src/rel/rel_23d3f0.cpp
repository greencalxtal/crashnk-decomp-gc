// REL unit .text 0x23D3F0..0x23D478: fn_1_23D3F0/fn_1_23D434
// call fn_80058A38/fn_80058A30(arg0) then dispatch vtable
// slots 0x50/0x54 of arg0+0x6C's object with a stack out-slot.

extern "C" {
void fn_1_23D3F0(void* arg0);
void fn_1_23D434(void* arg0);
void fn_80058A38(void* obj);
void fn_80058A30(void* obj);
}

extern "C" void fn_1_23D3F0(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_80058A38(arg0_);
    void* obj6C = *(void**)(arg0 + 0x6C);
    void* sp8;
    ((void (**)(void*, void*))*(void**)obj6C)[0x50 / 4](&sp8, obj6C);
}

extern "C" void fn_1_23D434(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_80058A30(arg0_);
    void* obj6C = *(void**)(arg0 + 0x6C);
    void* sp8;
    ((void (**)(void*, void*))*(void**)obj6C)[0x54 / 4](&sp8, obj6C);
}
