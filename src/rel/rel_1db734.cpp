// REL unit (VV rendering: meta-object registration vvCarSmoke_getMetaObject).
// See include/rel/vv_smoke_ref.h.
#include "rel/vv_smoke_ref.h"

extern "C" {
extern u8 lbl_1_bss_53F08[];
extern char lbl_1_data_284F8[];
void vvSmokeGenSimple2_getMetaObject(Ref* out);
void fn_1_1DB8DC();
void fn_1_1DB888();
void fn_1_1DB530();
void fn_1_X001DB8EC();
void fn_1_1DB994();

void vvCarSmoke_getMetaObject(Ref* out) {
    u8* b = lbl_1_bss_53F08;
    if (*(s8*)(b + 0x375 + 1) == 0) {
        b[0x375] = 0;
        b[0x375 + 1] = 1;
    }
    if (b[0x375] == 0) b[0x375] = 1;
    Ref r = fn_80057240(0, b + 0x380, (void*)vvSmokeGenSimple2_getMetaObject, (void*)fn_1_1DB8DC, (void*)fn_1_1DB888, lbl_1_data_284F8, 0x124,
                        (void*)fn_1_1DB530, 0, (void*)fn_1_X001DB8EC, (void*)fn_1_1DB994, 0);
    *out = r;
}
}
