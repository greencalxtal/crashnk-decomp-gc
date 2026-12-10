//@ reference: fn_1_13BC70
// Stores 7 at +0x390 of the object and returns 0.
extern "C" int ${name}(void* self) {
    *(int*)((char*)self + 0x390) = 7;
    return 0;
}
