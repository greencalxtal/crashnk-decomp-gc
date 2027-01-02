// Thread manager: the thread object of the running OSThread (0 when unknown).\n// The list at +8 holds the thread objects, the lock object is at +0xC.
// Flags: cflags_engine (GC/2.7).
#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VF(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" void* OSGetCurrentThread(void);

struct LockVt {
    IG_MWCC_VT_HEADER();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual igResult slot70();  // 0x70
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual igResult slot80();  // 0x80
};

extern "C" void* fn_8003EB98(void* self) {
    void* current = OSGetCurrentThread();
    void* first = FLD(void**, FLD(void*, self, 0x8), 0x10)[0];
    if (FLD(void*, first, 0x350) == current)
        return first;
    void* lock = FLD(void*, self, 0xC);
    ((LockVt*)lock)->slot80();
    void* list = FLD(void*, self, 0x8);
    for (igS32 i = 1; i < FLD(igS32, list, 0x8); i++) {
        void* thread = FLD(void**, list, 0x10)[i];
        if (current == (igU8*)thread + 0x38) {
            lock = FLD(void*, self, 0xC);
            ((LockVt*)lock)->slot70();
            return thread;
        }
    }
    lock = FLD(void*, self, 0xC);
    ((LockVt*)lock)->slot70();
    return 0;
}
