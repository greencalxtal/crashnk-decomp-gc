//@ reference: fn_1_8AF68
// Deletes an object through its virtual deleting destructor (vtable at 0, the
// destructor in the first user slot +8, delete flag 1).
struct ${name}_obj {
    virtual ~${name}_obj();
};
extern "C" void ${name}(void* p) {
    delete (${name}_obj*)p;
}
