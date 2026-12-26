//@ reference: fn_1_A4164
extern "C" void* ${name}(void** self, void* value) {
    *self = value;
    return self;
}
