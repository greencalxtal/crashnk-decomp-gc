//@ reference: fn_1_25AC18
// forwards the word at +4 of the object at +0x1c to ${s1}
extern "C" int ${s1}(void*, double);
extern "C" int ${name}(void* arg0, double f1) {
    void* p = *(void**)((char*)arg0 + 0x1c);
    return ${s1}(*(void**)((char*)p + 4), f1);
}
