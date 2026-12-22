// REL unit .text 0x14298..0x145B0: a manager object that builds nine
// sub-objects from a pool (vtable slot 0x1C = allocate(size)), then
// walks the ten slots for teardown / update.
//
// The object holds the pool at +4, ten slots at +0xC..+0x30 and a word
// at +0x34 that fn_1_14548 stores and passes to each slot's vtable
// method 0x10.
//
// Names are local placeholders: only offsets and call targets are
// verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Pool {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(int size);  // 0x1C
};

struct SubBase {
    void* pad0;
};
struct Sub : SubBase {
    virtual void v08();
    virtual void v0c();
    virtual void update(int arg);  // 0x10
};

struct Mgr {
    void* pad0;      // 0x00
    Pool* pool;      // 0x04
    void* pad8;      // 0x08
    void* slot[10];  // 0x0C..0x30
    int arg;         // 0x34
};

extern "C" {
void* fn_1_151B4(void* mem, Pool* pool);
void* __ct__13BigJumpCameraFPv(void* mem, Pool* pool);
void* fn_1_1BD3C(void* mem, Pool* pool);
void* fn_1_1C68C(void* mem, Pool* pool);
void* fn_1_1CECC(void* mem, Pool* pool);
void* fn_1_1D4E8(void* mem, Pool* pool);
void* fn_1_1E0C0(void* mem, Pool* pool);
void* fn_1_1E7B4(void* mem, Pool* pool);
void* fn_1_1F068(void* mem, Pool* pool);
void* fn_1_1FF38(void* mem, Pool* pool);
void fn_1_145B8(Mgr* self, int index, int flag);
void fn_1_19658(void* obj);
void fn_1_1C944(void* obj);
}

#define MAKE(i, size, ctor)                              \
    {                                                    \
        Pool* p = self->pool;                            \
        void* m = p->alloc(size);                 \
        if (m != 0) m = ctor(m, p);                      \
        self->slot[i] = m;                               \
    }

extern "C" void fn_1_14298(Mgr* self) {
    MAKE(0, 0x14, fn_1_151B4)
    MAKE(1, 0x2EC, __ct__13BigJumpCameraFPv)
    MAKE(2, 0x44, fn_1_1BD3C)
    MAKE(3, 0x18, fn_1_1C68C)
    MAKE(4, 0x24, fn_1_1CECC)
    MAKE(5, 0x58, fn_1_1D4E8)
    MAKE(6, 0x14, fn_1_1E0C0)
    MAKE(7, 0x1C, fn_1_1E7B4)
    MAKE(8, 0x30, fn_1_1F068)
    MAKE(9, 0x94, fn_1_1FF38)
}

extern "C" void fn_1_144D0(Mgr* self) {
    for (int i = 0; i < 10; i++) {
        if (i == 1) {
            fn_1_19658(self->slot[i]);
        } else {
            fn_1_145B8(self, i, 0);
        }
    }
    fn_1_1C944(self->slot[3]);
}

extern "C" void fn_1_14548(Mgr* self, int arg) {
    self->arg = arg;
    for (int i = 0; i < 10; i++) {
        Sub* s = (Sub*)self->slot[i];
        s->update(self->arg);
    }
}
