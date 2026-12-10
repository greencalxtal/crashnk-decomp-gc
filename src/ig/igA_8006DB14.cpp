// Engine unit .text 0x8006DB14..0x8006DC1C: element-count arithmetic and the
// buffer setup of a container (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void fn_8006C978(void* self, igS32 size);
void fn_8006C980(void* self, igS32 count);
void fn_8006C988(void* self);
}

// Container with a running cursor: element size at +0xC, start at +0x10,
// end at +0x14, element count at +0x18.
struct Cur {
    igU8 _00[8];
    igS32 count08;   // 0x08
    igS32 size0C;    // 0x0C
    igU32 start10;   // 0x10
    igU32 end14;     // 0x14
    igU32 num18;     // 0x18
    igU8 _1C[4];
    void* buf1C;     // 0x1C (has count at +8)
    igU8 _20[4];
    void* buf24;     // 0x24
    void* buf28;     // 0x28
};

extern "C" void fn_8006DB14(Cur* self, igU32 start, igU32 end) {
    self->start10 = start;
    self->end14 = end;
    igU32 size = (igU32)self->size0C;
    if (size != 0) {
        igU32 span = self->end14 - self->start10;
        self->num18 = span / size;
        if (span % size != 0)
            self->num18 = self->num18 + 1;
        return;
    }
    self->num18 = 1;
}

extern "C" void fn_8006DB78(Cur* self) {
    igS32 want = self->count08 * 4;
    if (want >= *(igS32*)((char*)self->buf1C + 8))
        fn_800281F0(self->buf1C, want, 4);
    ((void (*)(Cur*, igS32))(*(void***)self)[0x74 / 4])(self, self->size0C);
    fn_8006C978(self->buf24, self->count08 * 4);
    fn_8006C980(self->buf24, self->count08);
    fn_8006C988(self->buf24);
    fn_8006C978(self->buf28, 0x1000);
    fn_8006C980(self->buf28, 0x100);
    fn_8006C988(self->buf28);
}
