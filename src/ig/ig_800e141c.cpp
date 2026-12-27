// main unit .text 0x800E141C-0x800E14C4
#include "ig/ig_types.h"

struct Pool;
struct PoolVtbl {
    igU8 _00[0xC4];
    void* (*realloc)(Pool* self, void* ptr, igU32 size);
};
struct Pool {
    PoolVtbl* vtbl;
};
struct Buffer {
    igU8 _00[0xC];
    void* data;
    igU32 size;
    igS32 heap;
};

extern "C" {
extern Pool* lbl_80233D64[];
extern Pool* lbl_80233D34[];
void fn_80072FC8(void);
void fn_80071C74(void);

void* fn_800E141C(Buffer* self) {
#ifdef PORT
    // Converts the buffer to big-endian for GX; the port's GX reads host order.
    return 0;
#endif
    if (self->heap == 0) {
        if (lbl_80233D64[0] == 0) {
            fn_80072FC8();
        }
        return lbl_80233D64[0]->vtbl->realloc(lbl_80233D64[0], self->data, self->size);
    }
    if (lbl_80233D34[0] == 0) {
        fn_80071C74();
    }
    return lbl_80233D34[0]->vtbl->realloc(lbl_80233D34[0], self->data, self->size);
}
}
