// REL unit .text 0x1A0F44..0x1A12E4 (GUI, front-end screens): one function.
//
// fn_1_1A0F44 (928 B): destructor-style switch on obj->type. Types 4, 5, 6, 7,
// 10, 11 and 12 release the chunk at obj->chunk (the retail code has five
// copies of the same release block, one per jump-table target); types 8 and 9
// and everything else do nothing.
//
// EQUIVALENT, not matching: the same calls, offsets, and branch structure as
// build/GCNE7D/main_rel/asm/auto/tu_1a0f44.s. The retail vtable stores
// (lbl_1_data_24838, 24828, then 2481C) are all written, as retail does.
// Register allocation and the frame differ.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
extern char lbl_1_data_24838[];
extern char lbl_1_data_24828[];
extern char lbl_1_data_2481C[];
void fn_1_1B8DCC(void* p);
void fn_1_1B8E20(void* p);
void fn_1_1B8EB8(void* p);
}

// Chunk: data pointer +4, vtable +8, kind +0xC.
struct Chunk {
    u32 w0;
    void* data;
    void* vt;
    u32 kind;
};

// Object: type at +0, chunk pointer at +4.
struct Obj {
    u32 type;
    Chunk* chunk;
};

static void release_chunk(Obj* obj) {
    Chunk* p = obj->chunk;
    if (p == 0) {
        return;
    }
    p->vt = (void*)lbl_1_data_24838;
    p->vt = (void*)lbl_1_data_24828;
    p->vt = (void*)lbl_1_data_2481C;
    if (p->data != 0) {
        if (p->kind == 0) {
            fn_1_1B8DCC(p->data);
        } else if (p->kind == 1) {
            fn_1_1B8E20(p->data);
        } else if (p->kind == 2) {
            fn_1_1B8EB8(p->data);
        }
        p->data = 0;
    }
    p->w0 = 0;
    fn_1_1B8E20(p);
    obj->chunk = 0;
}

// fn_1_1A0F44 (0x1A0F44, 928 bytes).
extern "C" u32 fn_1_1A0F44(Obj* obj) {
    u32 t = obj->type - 4;
    if (t > 8) {
        return 0;
    }
    if (obj->type == 8 || obj->type == 9) {
        return 0;
    }
    release_chunk(obj);
    return 0;
}
