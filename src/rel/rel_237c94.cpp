// REL unit .text 0x237C94..0x237CDC (inside auto/tu_237618): evaluates
// fn_1_237788(self->8, self->0x10) into *out and returns self.

extern "C" {
float fn_1_237788(void*, void*);

char* fn_1_237C94(char* self, float* out) {
    *out = fn_1_237788(*(void**)(self + 8), *(void**)(self + 0x10));
    return self;
}
}
