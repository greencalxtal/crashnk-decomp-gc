// REL unit .text 0x13AF40..0x13B158 (inside auto/tu_13af40): search a list of
// oblique boxes for the first box containing a point, and push/create list
// nodes. A list object keeps its owner at +0x0 and its head node at +0x4;
// a node is { item, next }.
//
// EQUIVALENT, not matching (see the equivalents list in docs/).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef void* (*AllocFn)(char* owner, unsigned int size);

struct ListHit {
    char* node;
    unsigned int kind;
};

extern "C" {
u8 fn_1_13AD88(char* self, float* vector);
int fn_1_13ACB4(char* self, float* p, float margin);
void fn_1_13B18C(char* dst, void* src);
}

// First box in the list containing p (kind 0). Returns 1 on a hit.
extern "C" int fn_1_13AF40(char* list, ListHit* out, float* p) {
    char* node = *(char**)(list + 4);
    while (node != 0) {
        if (fn_1_13AD88(*(char**)node, p)) {
            if (out != 0) {
                out->node = node;
                out->kind = 0;
            }
            return 1;
        }
        node = *(char**)(node + 4);
    }
    return 0;
}

// Same search with the slabs widened by margin (kind 1).
extern "C" int fn_1_13AFBC(char* list, ListHit* out, float* p, float margin) {
    char* node = *(char**)(list + 4);
    while (node != 0) {
        if (fn_1_13ACB4(*(char**)node, p, margin)) {
            if (out != 0) {
                out->node = node;
                out->kind = 1;
            }
            return 1;
        }
        node = *(char**)(node + 4);
    }
    return 0;
}

// Pushes item at the front of the list; the node comes from the owner's
// allocator (vtable slot 0x1C). A failed allocation leaves a null head.
extern "C" int fn_1_13B048(char* list, char* item) {
    char* owner = *(char**)list;
    AllocFn alloc = (AllocFn)(*(void**)((char*)*(void**)owner + 0x1C));
    char* node = (char*)alloc(owner, 8);
    if (node != 0) {
        *(char**)node = item;
        *(char**)(node + 4) = *(char**)(list + 4);
    }
    *(char**)(list + 4) = node;
    return 1;
}

// Allocates a 0x5c object owned by self, copies src into its matrix part
// (fn_1_13B18C) and stores the six box limits at +0x44..+0x58.
extern "C" char* fn_1_13B0B0(char* self, void* src, float x0, float x1, float y0,
                             float y1, float z0, float z1) {
    AllocFn alloc = (AllocFn)(*(void**)((char*)*(void**)self + 0x1C));
    char* obj = (char*)alloc(self, 0x5c);
    if (obj != 0) {
        *(char**)obj = self;
        fn_1_13B18C(obj + 4, src);
        float* lim = (float*)(obj + 0x44);
        lim[0] = x0;
        lim[1] = x1;
        lim[2] = y0;
        lim[3] = y1;
        lim[4] = z0;
        lim[5] = z1;
    }
    return obj;
}
