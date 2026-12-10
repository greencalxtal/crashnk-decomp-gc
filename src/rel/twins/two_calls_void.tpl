//@ reference: fn_1_66108
// runs two (self, name) calls in sequence and ignores both results
extern "C" void ${s1}(void* self, void* name);
extern "C" void ${s2}(void* self, void* name);
extern "C" void ${name}(void* self, void* name) {
    ${s1}(self, name);
    ${s2}(self, name);
}
