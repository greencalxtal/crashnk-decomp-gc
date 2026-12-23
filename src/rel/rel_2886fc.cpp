// REL unit .text 0x2886FC..0x2889D8 (carved from auto/tu_2886fc): six small
// members of a Havok object: an add (0x2886FC), size and indexed accessors
// over two sub-vectors (0x2887BC, 0x2887CC), a dispatcher (0x2887FC), a remove
// (0x288848) and a per-element update (0x28890C). Class names are placeholders:
// only offsets, vtable slots and call targets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#define VSLOT(p, off) ((*(void***)(p))[(off) / 4])

extern "C" {
void fn_1_2890C4(void* v, void* pos, unsigned int n, const void* value);
void fn_1_288BF8(char* first, char* last);
void fn_1_288FB0(char* self, char* pos);
int fn_1_2A6C20(void* node, void* listener);
void fn_1_231E50(void* v, void* pos, unsigned int n, const void* value);
unsigned char* fn_1_97CE0(void* list, void* pos);
void* fn_1_288638(void* p);
void* fn_1_2AA8D0(void* node);
void fn_1_288524(char* self, char* obj);

void fn_1_2886FC(char* self, char* arg, unsigned int arg2);
int fn_1_2887BC(char* self);
void* fn_1_2887CC(char* self, int idx);
int fn_1_2887FC(char* self, char* obj, int a5, int a6);
void fn_1_288848(char* self, char* obj);
void fn_1_28890C(char* self, unsigned int* arg);
}

// (pointer, word) pair stored in the +0x74 and +0x2C vectors.
struct Pair {
    char* p;
    unsigned int w;
};

// (owner, float) record copied by fn_1_28890C.
struct Rec {
    unsigned int key;
    float val;
};

void fn_1_2886FC(char* self, char* arg, unsigned int arg2) {
    Pair in = { arg, arg2 };
    char* data = *(char**)(self + 0x7C);
    unsigned int count = *(unsigned int*)(self + 0x78);
    fn_1_2890C4(self + 0x74, data + count * 8, 1, &in);

    fn_1_288BF8(*(char**)(self + 0x7C), *(char**)(self + 0x7C) + *(unsigned int*)(self + 0x78) * 8);
    if (fn_1_2A6C20(arg, self) == 0) {
        // Word 0x100: byte 0 of the flag word stays zero (shortcut: the retail
        // code builds this with rlwimi and stb, same result).
        Pair e = { self, 0x100 };
        char* d = *(char**)(arg + 0x10);
        unsigned int n = *(unsigned int*)(arg + 0xC);
        fn_1_231E50(arg + 8, d + n * 8, 1, &e);
    }
}

int fn_1_2887BC(char* self) {
    return *(int*)(self + 0x24) + *(int*)(self + 0x78);
}

// Element idx across the two vectors: the first count from +0x28 (4-byte
// elements), the rest from +0x7C (8-byte elements, first word).
void* fn_1_2887CC(char* self, int idx) {
    int n1 = *(int*)(self + 0x24);
    if (idx < n1)
        return ((void**)*(char**)(self + 0x28))[idx];
    return *(void**)(*(char**)(self + 0x7C) + (idx - n1) * 8);
}

int fn_1_2887FC(char* self, char* obj, int a5, int a6) {
    if (a6 == 1) {
        if (a5 == 1)
            fn_1_288848(self, obj);
        else if (a5 == 0)
            fn_1_288524(self, obj);
    }
    return 0;
}

void fn_1_288848(char* self, char* obj) {
    char* data = *(char**)(self + 0x7C);
    char* end = data + *(unsigned int*)(self + 0x78) * 8;
    char* p = data;
    while (p != end) {
        if (*(char**)p == obj) {
            fn_1_288FB0(self + 0x74, p);
            break;
        }
        p += 8;
    }

    fn_1_288BF8(*(char**)(self + 0x7C), *(char**)(self + 0x7C) + *(unsigned int*)(self + 0x78) * 8);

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
}

// Per-element update: each element of the +0x7C vector gets the virtual
// slot 0x1C call with (node, arg copy), then takes arg's key and float.
void fn_1_28890C(char* self, unsigned int* arg) {
    char* node = (char*)fn_1_288638(self);
    if (self[0x6C] == 0)
        ((void (*)(char*, void*))VSLOT(self, 0x50))(self, fn_1_2AA8D0(node));

    unsigned int count = *(unsigned int*)(self + 0x78);
    for (unsigned int i = 0; i < count; i++) {
        char* e = *(char**)(*(char**)(self + 0x7C) + i * 8);
        unsigned int copy[2] = { arg[0], arg[1] };
        ((void (*)(char*, char*, void*))VSLOT(e, 0x1C))(e, node, copy);
        *(unsigned int*)(e + 0x14) = arg[0];
        *(float*)(e + 0x18) = *(float*)&arg[1];
    }
}
