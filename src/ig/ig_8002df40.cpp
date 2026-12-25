// ig unit .text 0x8002DF40-0x8002E030

#include "ig/ig_driver_db.h"

extern "C" {
void* fn_80063F44(void* pool);
igDataList* fn_8002DD88(DriverDb* db);
void fn_8002DD64(DriverDb* db);
void fn_8002DE3C(DriverDb* db, igDataList* list);
void fn_8002E428(DriverDb* db, void* block, void* config, igS32 section);
igS32 fn_80061C88(void* self, void* owner, igU8 force);
}

/* Applies the database to `config`; true if the whole text was parsed. */
extern "C" bool fn_8002DF40(DriverDb* self, void* config, igS32 section, igU8 flag) {
    Held<igObject> temp;
    temp._p = (igObject*)fn_80063F44(fn_8005A8B4(self));
    igDataList* list = fn_8002DD88(self);
    for (igS32 i = 0; i < list->_count; i++)
        fn_8002E428(self, list->_data[i], temp._p, section);
    fn_80061C88(config, temp._p, flag);
    bool done = *self->cur == 0;
    fn_8002DE3C(self, list);
    fn_8002DD64(self);
    return done;
}
