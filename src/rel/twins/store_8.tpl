//@ reference: fn_1_145B0
// stores the second argument at +8.
extern "C" void ${name}(void* arg0, void* arg1) {
    *(void**)((char*)arg0 + 8) = arg1;
}
