//@ reference: fn_1_EF18
// passes the word at +4 of the object to a function
extern "C" int ${s1}(void* object, void*);
extern "C" int ${name}(void* arg0, void* a1) {
    return ${s1}(*(void**)((char*)arg0 + 4), a1);
}
