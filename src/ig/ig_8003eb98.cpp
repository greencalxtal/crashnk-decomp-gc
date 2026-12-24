// Thread manager: the thread object of the running OSThread (0 when unknown).\n// The list at +8 holds the thread objects, the lock object is at +0xC.
// Flags: cflags_engine (GC/2.7).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VF(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" void* OSGetCurrentThread(void);

extern "C" void* fn_8003EB98(void* self) {
    void* current = OSGetCurrentThread();
    void* first = FLD(void**, FLD(void*, self, 0x8), 0x10)[0];
    if (FLD(void*, first, 0x350) == current)
        return first;
    void* lock = FLD(void*, self, 0xC);
    ((igResult(*)(void*))VF(lock, 0x80))(lock);
    void* list = FLD(void*, self, 0x8);
    for (igS32 i = 1; i < FLD(igS32, list, 0x8); i++) {
        void* thread = FLD(void**, list, 0x10)[i];
        if (current == (igU8*)thread + 0x38) {
            lock = FLD(void*, self, 0xC);
            ((igResult(*)(void*))VF(lock, 0x70))(lock);
            return thread;
        }
    }
    lock = FLD(void*, self, 0xC);
    ((igResult(*)(void*))VF(lock, 0x70))(lock);
    return 0;
}
