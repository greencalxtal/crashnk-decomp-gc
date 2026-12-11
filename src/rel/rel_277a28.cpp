// REL unit .text 0x277A28..0x277A6C (inside auto/tu_277a28): constructor of a
// small holder: clears three words and a byte, then runs the base init.

extern "C" {
void fn_1_27329C(void*);

char* fn_1_277A28(char* self) {
    *(int*)(self + 0) = 0;
    *(int*)(self + 4) = 0;
    *(int*)(self + 8) = 0;
    *(char*)(self + 0xC) = 0;
    fn_1_27329C(self);
    return self;
}
}
