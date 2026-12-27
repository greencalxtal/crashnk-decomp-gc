// ig unit .text 0x800E1374-0x800E141C: passes a buffer to slot 0xC4 of one of
// two lazily created managers (same body as fn_800E141C).
#include "ig/ig_types.h"
#include "ig/ig_vtable.h"

class Pool {
public:
    IG_MWCC_VT_HEADER();
    virtual void v008(); virtual void v00C(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01C(); virtual void v020(); virtual void v024();
    virtual void v028(); virtual void v02C(); virtual void v030(); virtual void v034();
    virtual void v038(); virtual void v03C(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04C(); virtual void v050(); virtual void v054();
    virtual void v058(); virtual void v05C(); virtual void v060(); virtual void v064();
    virtual void v068(); virtual void v06C(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07C(); virtual void v080(); virtual void v084();
    virtual void v088(); virtual void v08C(); virtual void v090(); virtual void v094();
    virtual void v098(); virtual void v09C(); virtual void v0A0(); virtual void v0A4();
    virtual void v0A8(); virtual void v0AC(); virtual void v0B0(); virtual void v0B4();
    virtual void v0B8(); virtual void v0BC(); virtual void v0C0();
    virtual void* v0C4(void* data, igU32 size);
};

struct Buffer {
    igU8 _00[0xC];
    void* data;
    igU32 size;
    igS32 heap;
};

extern "C" {
extern Pool* lbl_80233D64;
extern Pool* lbl_80233D34;
void fn_80072FC8();
void fn_80071C74();

void* fn_800E1374(Buffer* self) {
#ifdef PORT
    // Converts the buffer to big-endian for GX; the port's GX reads host order.
    return 0;
#endif
    if (self->heap == 0) {
        if (lbl_80233D64 == 0)
            fn_80072FC8();
        return lbl_80233D64->v0C4(self->data, self->size);
    }
    if (lbl_80233D34 == 0)
        fn_80071C74();
    return lbl_80233D34->v0C4(self->data, self->size);
}
}
