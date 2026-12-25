// ig unit .text 0x8004A9E4-0x8004AB20
// Engine unit: the malloc pool's dump(), which only writes a "no meaning" note.
#include "ig/ig_malloc_pool.h"

#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
extern char lbl_801F8118[];
void fn_80048BC8(igMallocPool* self);
void fn_80048C48(igMallocPool* self);
void* fn_8005A8B4(void* self);
igObject* fn_80039850(void* pool);
void fn_80064508(char* fmt, ...);
void fn_800795F4(const char* fmt, ...);
}

extern "C" void fn_8004A9E4(igMallocPool* self, int a, int b, int c, const char* path) {
    char* base = lbl_801F8118;
    fn_80048BC8(self);
    char* note = base + 0x198;
    if (path) {
        igRef<igObject> file;
        file._p = fn_80039850(fn_8005A8B4(self));
        if (!((igU32 (*)(igObject*, const char*, const char*))VFN(file._p, 0x58))(file._p, path, base + 0x1D4)) {
            if (self->debugLevel >= 2)
                fn_80064508(base + 0x1D8, path);
            fn_80048C48(self);
            return;
        }
        ((void (*)(igObject*, const char*, ...))VFN(file._p, 0x70))(file._p, note);
        ((void (*)(igObject*))VFN(file._p, 0x5C))(file._p);
    } else {
        fn_800795F4(note);
    }
    fn_80048C48(self);
}
