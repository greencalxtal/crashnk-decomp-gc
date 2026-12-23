// REL unit .text 0x269098..0x2696A8: destructor of a Havok-style object. It
// stores three vtables in turn (derived, mid, base), unlinks itself from the
// owner back-link lists, then frees and clears its members. Returns self.
//
// Vec layout (as in rel_2696a8.cpp): count (int) at +4, base at +8. An owner
// back-link list is the Vec8 at owner+8 with the key in the first word.

typedef unsigned int u32;

extern "C" {
extern char lbl_1_data_36280;
extern char lbl_1_data_33E84;
extern char lbl_1_data_3CF0;
void* fn_1_268BFC(void* self, short flags);
void* fn_1_268DA4(void* self, short flags);
void fn_1_263718(void* self, int flag);
void fn_1_236D24(void* p);
void fn_1_38238(void* v, int a);
void fn_1_38298(void* v, int a);
void fn_1_275B84(void* a, void* b);
void fn_1_2A6B1C(void* self, int one);
void fn_1_2321F8(void* p, int zero);
void fn_1_236F64(void* object, void* field, int flags);
unsigned char* fn_1_97CE0(void* list, unsigned char* pos);
}

static char* vec_base(char* v) { return *(char**)(v + 8); }
static char* vec_end(char* v, int stride) { return vec_base(v) + *(int*)(v + 4) * stride; }

// Erases self from one owner's back-link list (key in word 0 of each 8-byte entry).
static void unlink_from_list(char* list, char* self) {
    char* p = vec_base(list);
    while (p < vec_end(list, 8)) {
        if (*(u32*)p == (u32)self)
            p = (char*)fn_1_97CE0(list, (unsigned char*)p);
        else
            p += 8;
    }
}

// The vec holds owner pointers; drop self from each owner's list. The list
// fields are read at owner-relative offsets, as in retail.
static void unlink_owners(char* vec, char* self) {
    for (char* p = vec_base(vec); p < vec_end(vec, 4); p += 4) {
        char* owner = *(char**)p;
        char* e = *(char**)(owner + 0x10);
        while (e < *(char**)(owner + 0x10) + *(int*)(owner + 0xc) * 8) {
            if (*(u32*)e == (u32)self)
                e = (char*)fn_1_97CE0(owner + 8, (unsigned char*)e);
            else
                e += 8;
        }
    }
}

static void free_field(char* self, int off) {
    void* p = *(void**)(self + off);
    if (p) fn_1_236D24(p);
}

extern "C" void* fn_1_269098(void* self_, short flags) {
    char* self = (char*)self_;
    if (self) {
        *(void**)self = (void*)&lbl_1_data_36280;
        unlink_owners(self + 0x1c, self);
        unlink_owners(self + 0x28, self);
        unlink_owners(self + 0x34, self);

        fn_1_268BFC(self + 0x23c, -1);
        fn_1_268DA4(self + 0x1f4, -1);
        fn_1_263718(self + 0x1e8, 0);
        free_field(self, 0x1e4);
        free_field(self, 0x1d8);
        fn_1_38298(self + 0x1c4, 0);
        fn_1_263718(self + 0x1b8, 0);
        fn_1_263718(self + 0x1ac, 0);
        fn_1_263718(self + 0x1a0, 0);
        fn_1_38238(self + 0xf8, 0);
        fn_1_38298(self + 0xec, 0);
        fn_1_38298(self + 0xe0, 0);
        fn_1_38298(self + 0xd4, 0);
        fn_1_38298(self + 0xc8, 0);
        fn_1_38298(self + 0xbc, 0);
        fn_1_38298(self + 0xb0, 0);
        fn_1_38298(self + 0x98, 0);
        free_field(self, 0x94);
        free_field(self, 0x88);
        free_field(self, 0x7c);
        free_field(self, 0x70);
        fn_1_38298(self + 0x5c, 0);
        if (*(void**)(self + 0x54)) fn_1_275B84(self + 0x50, *(void**)(self + 0x54));
        fn_1_38298(self + 0x44, 0);
        free_field(self, 0x3c);
        free_field(self, 0x30);
        free_field(self, 0x24);

        *(void**)self = (void*)&lbl_1_data_33E84;
        fn_1_2A6B1C(self, 1);
        fn_1_2321F8(self + 8, 0);
        *(void**)self = (void*)&lbl_1_data_3CF0;

        if (flags > 0) fn_1_236F64(self, *(void**)(self + 4), 0x13);
    }
    return self_;
}
