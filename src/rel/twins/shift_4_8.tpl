//@ reference: fn_1_A7FC
// copies the word at +4 to +12, then the word at +8 to +4.
extern "C" void ${name}(void* p) {
    *(int*)((char*)p + 12) = *(int*)((char*)p + 4);
    *(int*)((char*)p + 4) = *(int*)((char*)p + 8);
}
