// REL unit .text 0x26A1A0..0x26A1E0: clears the two Vec<Pair> members at
// +0xEC and +0xC8 and resets the member at +0xF8 (fn_1_382F8).

extern "C" {
void fn_1_383CC(void* v);
void fn_1_382F8(void* self);
}

extern "C" void fn_1_26A1A0(void* self) {
    char* s = (char*)self;
    fn_1_383CC(s + 0xec);
    fn_1_382F8(s + 0xf8);
    fn_1_383CC(s + 0xc8);
}
