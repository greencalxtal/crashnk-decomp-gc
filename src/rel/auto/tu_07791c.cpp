// main_rel unit .text 0x7791C-0x77924
// Tail call: fn_1_77374 on the object 4 bytes before the argument.
// The retail `b` is a tail jump; a call plus return is the same behaviour.

extern "C" void fn_1_77374(void* self);

extern "C" void fn_1_7791C(void* p) {
    fn_1_77374((char*)p - 0x4);
}
