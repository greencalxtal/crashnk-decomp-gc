// REL unit .text 0x1CA3D4..0x1CA4C0: destructor of a container object. It
// releases the element at +0x24, each element of the +0x18 array (destroying
// it with fn_1_1CB97C first), the +0x18 array itself, each element of the
// +0x2C array, the +0x2C and +0x38 arrays, and the +0x3C object; then it
// frees the container when the flag argument is positive. Returns the object.
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

extern "C" {
extern void fn_1_1B8E20(void*);
extern void fn_1_1CB97C(void*, int);
extern void fn_1_1CC97C(void*, int);
extern void fn_80006E00(void*);
}

extern "C" void* fn_1_1CA3D4(char* self, int flag) {
    if (self != 0) {
        void* object;
        void* element;
        int i;
        fn_1_1B8E20(*(void**)(self + 0x24));
        for (i = 0; i < *(int*)(self + 0x1C); i++) {
            element = ((void**)*(void**)(self + 0x18))[i];
            fn_1_1CB97C(element, -1);
            fn_1_1B8E20(element);
        }
        fn_1_1B8E20(*(void**)(self + 0x18));
        for (i = 0; i < *(int*)(self + 0x30); i++)
            fn_1_1B8E20(((void**)*(void**)(self + 0x2C))[i]);
        fn_1_1B8E20(*(void**)(self + 0x2C));
        fn_1_1B8E20(*(void**)(self + 0x38));
        object = *(void**)(self + 0x3C);
        fn_1_1CC97C(object, -1);
        fn_1_1B8E20(object);
        if ((short)flag > 0)
            fn_80006E00(self);
    }
    return self;
}
