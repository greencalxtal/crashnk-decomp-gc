//@ reference: fn_1_EF18
// passes the word at +4 of the object to a function
extern "C" void ${s1}(void* object);
extern "C" void ${name}(void* arg0) {
    ${s1}(*(void**)((char*)arg0 + 4));
}
