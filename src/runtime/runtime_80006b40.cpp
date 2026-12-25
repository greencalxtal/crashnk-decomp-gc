// Runtime unit .text 0x80006B40..0x80006ED8 (retail fn_80006B40, fn_80006B8C,
// fn_80006C64, fn_80006CFC, fn_80006D70, fn_80006E00, fn_80006E4C): operator
// new/delete and the std::bad_alloc / std::exception destructors of the
// CodeWarrior runtime. Equivalent, not matching: the retail landing pads for
// cleanup on exception are not reproduced, and the vtable pointer stores
// of the destructors are omitted (nothing in the port reads them).

typedef unsigned int u32;
typedef short s16;

extern "C" {
void* fn_80073644(u32 size);                 // retail malloc
void free(void* p);
void fn_800081C4(const char* typeinfo, void* object, void (*dtor)(void*));
extern void (*lbl_80297548)(void);           // std::new_handler
extern char lbl_801EE94C[];                  // vtable of the exception base
extern char lbl_801E61A0[];                  // typeinfo of std::bad_alloc
}

extern "C" void* fn_80006C64(void* self, s16 flags);

// Shared body of operator new (fn_80006B8C, fn_80006D70, fn_80006E4C):
// size 0 is allocated as 4 bytes, out-of-memory calls the new handler and
// retries, and no handler means throwing std::bad_alloc.
static void* bad_alloc_new(u32 size) {
    if (size == 0) size = 4;
    for (;;) {
        void* p = fn_80073644(size);
        if (p) return p;
        if (!lbl_80297548) break;
        lbl_80297548();
    }
    char object[8];
    fn_800081C4(lbl_801E61A0, object, (void (*)(void*))fn_80006C64);
    return 0;
}

// operator delete: free only a non-null pointer.
extern "C" void fn_80006B40(void* p) {
    if (p) free(p);
}

extern "C" void* fn_80006B8C(u32 size) {
    return bad_alloc_new(size);
}

// std::bad_alloc deleting destructor: returns this, frees it when flags > 0.
extern "C" void* fn_80006C64(void* self, s16 flags) {
    if (self) {
        *(void**)self = lbl_801EE94C;
        if (flags > 0) free(self);
    }
    return self;
}

// std::exception deleting destructor: returns this, frees it when flags > 0.
extern "C" void* fn_80006CFC(void* self, s16 flags) {
    if (self) {
        *(void**)self = lbl_801EE94C;
        if (flags > 0) free(self);
    }
    return self;
}

extern "C" void* fn_80006D70(u32 size) {
    return bad_alloc_new(size);
}

// Same body as fn_80006B40 (second delete entry point of the runtime).
extern "C" void fn_80006E00(void* p) {
    if (p) free(p);
}

extern "C" void* fn_80006E4C(u32 size) {
    return bad_alloc_new(size);
}
