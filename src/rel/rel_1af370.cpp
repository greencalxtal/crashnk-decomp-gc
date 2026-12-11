// REL unit .text 0x1AF370..0x1AF828 (rest of auto/tu_1af214): deleting
// destructor of the big boot object.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// +0x6C = -0x7BA, +0x70 = rodata float. Handles at +0x88/+0x84/+0x80 are
// released (count--, else vtable slot 8(x,-1) then fn_1_1B8E20) and cleared.
// +0x7C is a polymorphic object: its +8 vtable is set to 24838, 24828 then
// 2481C; its +4 payload is dispatched by the +0xC kind to fn_1_1B8DCC (0),
// fn_1_1B8E20 (1) or fn_1_1B8EB8 (2), then +4 and +0 are cleared and the
// object freed. The nine 12-byte members at +0x60..+0 are destroyed high to
// low (vtable 24C0C, release +8, vtable 24810). A positive flag deletes self
// through fn_80006E00.

typedef unsigned int u32;

extern "C" {
void fn_1_1A12E4(void* h, int arg);
void fn_1_1B8E20(void* p);
void fn_1_1B8DCC(void* p);
void fn_1_1B8EB8(void* p);
void fn_80006E00(void* p);
extern char lbl_1_data_24C0C;
extern char lbl_1_data_24810;
extern char lbl_1_data_24838;
extern char lbl_1_data_24828;
extern char lbl_1_data_2481C;
extern float lbl_1_rodata_17098;
}

struct Member {
    void* vt;      // 0x0
    u32 pad;       // 0x4
    void* handle;  // 0x8
};

struct Node7C {
    void* f0;  // 0x0
    void* f4;  // 0x4
    void* f8;  // 0x8
    int fC;    // 0xC
};

struct Big2 {
    Member m[9];     // 0x00..0x6C
    int f6C;         // 0x6C
    float f70;       // 0x70
    char pad74[8];
    Node7C* p7C;     // 0x7C
    void* p80;       // 0x80
    void* p84;       // 0x84
    void* p88;       // 0x88
};

static void release(void* p) {
    if (!p)
        return;
    int* count = (int*)((char*)p + 4);
    if (*count <= 0) {
        void** vt = *(void***)p;
        ((void (*)(void*, int))vt[2])(p, -1);
        fn_1_1B8E20(p);
    } else {
        (*count)--;
    }
}

static void destroy_member(Member* m) {
    m->vt = &lbl_1_data_24C0C;
    if (m->handle) {
        fn_1_1A12E4(m->handle, -1);
        fn_1_1B8E20(m->handle);
        m->handle = 0;
    }
    m->vt = &lbl_1_data_24810;
}

extern "C" Big2* fn_1_1AF370(Big2* self, short flag) {
    if (self) {
        self->f70 = lbl_1_rodata_17098;
        self->f6C = -0x7BA;
        release(self->p88);
        self->p88 = 0;
        release(self->p84);
        self->p84 = 0;
        release(self->p80);
        self->p80 = 0;
        if (self->p7C) {
            Node7C* n = self->p7C;
            n->f8 = &lbl_1_data_24838;
            n->f8 = &lbl_1_data_24828;
            n->f8 = &lbl_1_data_2481C;
            if (n->f4) {
                switch (n->fC) {
                case 0:
                    fn_1_1B8DCC(n->f4);
                    break;
                case 1:
                    fn_1_1B8E20(n->f4);
                    break;
                case 2:
                    fn_1_1B8EB8(n->f4);
                    break;
                }
                n->f4 = 0;
            }
            n->f0 = 0;
            fn_1_1B8E20(n);
            self->p7C = 0;
        }
        destroy_member(&self->m[8]);
        destroy_member(&self->m[7]);
        destroy_member(&self->m[6]);
        destroy_member(&self->m[5]);
        destroy_member(&self->m[4]);
        destroy_member(&self->m[3]);
        destroy_member(&self->m[2]);
        destroy_member(&self->m[1]);
        destroy_member(&self->m[0]);
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}
