// REL unit .text 0x3F488..0x3F4F4 (inside auto/tu_03f378): frees the object
// through a lock/unlock bracket, then fn_80006E00 when the size is positive.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

extern "C" {
void fn_1_1B1AB0(int, int);
void* fn_1_1C4D6C();
void fn_1_1BBBE8(void* self);
void fn_80006E00(void*);
}

extern "C" void* fn_1_3F488(void* object, int size) {
    if (object != 0) {
        fn_1_1B1AB0(0, 1);
        fn_1_1BBBE8(fn_1_1C4D6C());
        fn_1_1B1AB0(0, 0);
        if ((short)size > 0)
            fn_80006E00(object);
    }
    return object;
}
