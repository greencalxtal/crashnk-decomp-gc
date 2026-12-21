// REL unit .text 0x1F40AC..0x1F4128: two small methods of the VV fire pool.
// fn_1_1F40AC forwards (self, other, other+0xC, 0) to fn_80094348 (r4 passes
// through untouched); fn_1_1F40D4 frees the two buffers at +0x54/+0x58 through
// fn_8005A814(self, block) and chains to fn_80058A3C(self).
extern "C" {
void fn_80094348(void* self, void* other, void* arg, int flag);
void fn_8005A814(void* self, void* block);
void fn_80058A3C(void* self);
}

struct FirePoolD {
    char pad0[0x54];
    void* f54;
    void* f58;
};

extern "C" void fn_1_1F40AC(void* self, char* other) {
    fn_80094348(self, other, *(void**)(other + 0xC), 0);
}

extern "C" void fn_1_1F40D4(FirePoolD* self) {
    if (self->f54 != 0) fn_8005A814(self, self->f54);
    if (self->f58 != 0) fn_8005A814(self, self->f58);
    fn_80058A3C(self);
}
