// REL unit .text 0x2881F8..0x288638 (carved from auto/tu_2881f8): the
// destructor of a Havok object (0x2881F8), and its listener add (0x288404) and
// remove (0x288524) members. Class names are placeholders: only offsets,
// vtable slots and call targets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#define VSLOT(p, off) ((*(void***)(p))[(off) / 4])

extern "C" {
extern char lbl_1_data_364FC[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_33E84[];
extern char lbl_1_data_3CF0[];

void fn_1_2A6B1C(char* self, int one);
void fn_1_2321F8(void* p, int zero);
void fn_1_236F64(void* object, void* field, int flags);
void fn_1_236D24(void* p);
void fn_1_289550(void* v, int flag);
void fn_1_2894F0(void* v, int flag);
void fn_1_289490(void* v, int flag);
void fn_1_23A1C8(void* vec, void* slot, int n, void* value);
void fn_1_231E50(void* v, void* pos, unsigned int n, const void* value);
int fn_1_2A6C20(void* node, void* listener);
unsigned char* fn_1_97CE0(void* list, void* pos);
void fn_1_25AE08(void* vec, void* pos);

char* fn_1_2881F8(char* self, int flag);
void fn_1_288404(char* self, char* obj);
int fn_1_288524(char* self, char* obj);
}

// Listener record: owner pointer and a flag word (8 bytes).
struct Listener {
    char* owner;
    unsigned int flags;
};

char* fn_1_2881F8(char* self, int flag) {
    if (self == 0)
        return 0;
    *(void**)self = lbl_1_data_364FC;
    *(char**)(self + 0x14) = lbl_1_data_364FC + 0x1C;
    ((void (*)(char*))VSLOT(self, 0x0C))(self);
    ((void (*)(char*))VSLOT(self, 0x48))(self);
    fn_1_289550(self + 0x74, 0);
    fn_1_2894F0(self + 0x50, 0);
    fn_1_2894F0(self + 0x44, 0);
    fn_1_289490(self + 0x38, 0);
    if (*(void**)(self + 0x34) != 0)
        fn_1_236D24(*(void**)(self + 0x34));
    if (*(void**)(self + 0x28) != 0)
        fn_1_236D24(*(void**)(self + 0x28));
    // The retail code also stores 3655C at +0x14 first; the 3CF0 store wins.
    *(char**)(self + 0x14) = lbl_1_data_3CF0;
    *(void**)self = lbl_1_data_33EC4;
    *(void**)self = lbl_1_data_33E84;
    fn_1_2A6B1C(self, 1);
    fn_1_2321F8(self + 8, 0);
    *(void**)self = lbl_1_data_3CF0;
    if ((short)flag > 0)
        fn_1_236F64(self, *(void**)(self + 4), 7);
    return self;
}

// Register obj in the list at +0x20 (unless already there) and link it back.
void fn_1_288404(char* self, char* obj) {
    char** data = *(char***)(self + 0x28);
    char** end = data + *(unsigned int*)(self + 0x24);
    char** p = data;
    while (p != end && *p != obj)
        p++;
    if (p != end)
        return;
    fn_1_23A1C8(self + 0x20, end, 1, &obj);
    *(char**)(obj + 0x24) = self;
    if (*(unsigned char*)(obj + 0x18) & 0x40)
        fn_1_23A1C8(self + 0x2C, *(char**)(self + 0x34) + *(unsigned int*)(self + 0x30) * 4, 1, &obj);
    if (fn_1_2A6C20(obj, self) == 0) {
        Listener e = { self, 0 };
        fn_1_231E50(obj + 8, *(char**)(obj + 0x10) + *(unsigned int*)(obj + 0xC) * 8, 1, &e);
    }
    ((void (*)(char*))VSLOT(self, 0x5C))(self);
}

// Unregister obj from both lists and from its own list of owners; 1 if found.
int fn_1_288524(char* self, char* obj) {
    char** data = *(char***)(self + 0x28);
    char** end = data + *(unsigned int*)(self + 0x24);
    char** p = data;
    while (p != end && *p != obj)
        p++;
    if (p == end)
        return 0;
    fn_1_25AE08(self + 0x20, p);

    char** data2 = *(char***)(self + 0x34);
    char** end2 = data2 + *(unsigned int*)(self + 0x30);
    char** q = data2;
    while (q != end2 && *q != obj)
        q++;
    if (q != end2)
        fn_1_25AE08(self + 0x2C, q);

    ((void (*)(char*))VSLOT(self, 0x5C))(self);
    *(char**)(obj + 0x24) = 0;

    char* it = *(char**)(obj + 0x10);
    for (;;) {
        char* last = *(char**)(obj + 0x10) + *(unsigned int*)(obj + 0xC) * 8;
        if (!(it < last))
            break;
        if (*(char**)it == self)
            it = (char*)fn_1_97CE0(obj + 8, it);
        else
            it += 8;
    }
    return 1;
}
