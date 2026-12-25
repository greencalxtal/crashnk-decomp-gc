// ig unit .text 0x8002CCB4-0x8002CDF8

#include "ig/ig_driver_db.h"

extern "C" {
extern char lbl_801F37E8[]; /* "driverDatabaseVerbose" */
void fn_80058A58(void* self);
void fn_800627B4(void* self, int category, const char* name, void* value, int a, int b);
void fn_8005BAB8(void* list, igS32 newCount);
}

extern "C" void fn_8002CCB4(DriverDb* self) {
    igU8 verbose;
    fn_80058A58(self);
    fn_800627B4(lbl_802329D0->_38, 2, lbl_801F37E8, &verbose, self->verbose, 1);
    self->verbose = verbose;
    fn_8005BAB8(self->values, 13);
    fn_8005BAB8(self->names, 13);
    fn_8005BAB8(self->texts, 13);
    for (igS32 i = 0; i < 13; i++) {
        Held<StringBuf> s;
        s._p = fn_8006AF4C(fn_8005A8B4(self));
        setAt(self->values, i, s._p);
    }
}
