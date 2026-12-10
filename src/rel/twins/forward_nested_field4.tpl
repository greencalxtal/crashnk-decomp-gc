//@ reference: fn_1_25AC18
// forwards the word at +4 of the object at +0x1c to ${s1}
extern "C" void ${s1}(void*);
extern "C" void ${name}(void* arg0) {
    void* p = *(void**)((char*)arg0 + 0x1c);
    ${s1}(*(void**)((char*)p + 4));
}
