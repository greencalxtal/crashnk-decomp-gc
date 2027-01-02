// main unit .text 0x800E141C-0x800E14C4
#include "ig/ig_types.h"
#include "ig/ig_vtable_header.h"

struct Pool {
    IG_MWCC_VT_HEADER();
    virtual void d00(); virtual void d04(); virtual void d08(); virtual void d0c(); virtual void d10();
    virtual void d14(); virtual void d18(); virtual void d1c(); virtual void d20(); virtual void d24();
    virtual void d28(); virtual void d2c(); virtual void d30(); virtual void d34(); virtual void d38();
    virtual void d3c(); virtual void d40(); virtual void d44(); virtual void d48(); virtual void d4c();
    virtual void d50(); virtual void d54(); virtual void d58(); virtual void d5c(); virtual void d60();
    virtual void d64(); virtual void d68(); virtual void d6c(); virtual void d70(); virtual void d74();
    virtual void d78(); virtual void d7c(); virtual void d80(); virtual void d84(); virtual void d88();
    virtual void d8c(); virtual void d90(); virtual void d94(); virtual void d98(); virtual void d9c();
    virtual void da0(); virtual void da4(); virtual void da8(); virtual void dac(); virtual void db0();
    virtual void db4(); virtual void db8();
    virtual void* realloc(void* ptr, igU32 size);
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
        return lbl_80233D64[0]->realloc(self->data, self->size);
    }
    if (lbl_80233D34[0] == 0) {
        fn_80071C74();
    }
    return lbl_80233D34[0]->realloc(self->data, self->size);
}
}
