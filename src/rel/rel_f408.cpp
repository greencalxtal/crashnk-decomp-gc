// REL unit .text 0xF408..0xF4F4 (inside auto/tu_00f0bc): create the two
// resource handles of the current resource and hand them to the next stage.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
int fn_1_E864(void* resource);
void* fn_1_61418(void* mem, void* manager, int id);
void* fn_1_58768(void* mem, void* manager, void* handle, int id);
void fn_1_4E2E4(void* global, void* handle);
void fn_1_F4F4(void* self, void* handle);
extern char lbl_1_bss_12C5C[];
}

extern "C" void fn_1_F408(char* self) {
    void** manager = *(void***)self;
    void* handle = ((void* (*)(void*, int))(*(void***)manager)[0x1C / 4])(manager, 0xE0);
    if (handle != 0)
        handle = fn_1_61418(handle, manager, 0xFFFF);
    *(void**)(self + 8) = handle;

    manager = *(void***)self;
    unsigned char id = fn_1_E864(*(void**)(self + 4));
    void* first = *(void**)(self + 8);
    void* second = ((void* (*)(void*, int))(*(void***)manager)[0x1C / 4])(manager, 0xD20);
    if (second != 0)
        second = fn_1_58768(second, manager, first, id);
    *(void**)(self + 0xC) = second;
    // retail reloads both handles from self at each use
    *(void**)(*(char**)(self + 8) + 0x1C) = *(void**)(self + 0xC);
    fn_1_4E2E4(*(void**)lbl_1_bss_12C5C, *(void**)(self + 0xC));
    *(*(unsigned char**)(self + 0xC) + 0x960) = 1;
    fn_1_F4F4(self, *(void**)(self + 0xC));
}
