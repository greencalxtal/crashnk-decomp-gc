// ig unit .text 0x80123A58-0x80123B38 (2 functions): lazily read integer setting
// (value cached in lbl_8021A690, -1 = not read yet) and the per-class capability
// query that returns it.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

extern "C" {
extern igS8 lbl_80241B28[8];
extern igMetaObject* lbl_802394E0;
extern igMetaObject* lbl_80239530;

void fn_80062054(void* self, int category, const char* name, void* value, int a, int b);
void fn_800627B4(void* self, int category, const char* name, void* value, int a, int b);
}

igS32 lbl_8021A690 = -1;

#pragma dont_inline on /* retail calls it from fn_80123AE8 */
extern "C" igS32 fn_80123A58() {
    if (lbl_8021A690 == -1) {
        void* config = lbl_802329D0->_38;
        fn_80062054(config, 7, "maxLightStateCount", &lbl_8021A690, 0x100, 1);
        fn_800627B4(config, 7, "disableBumpDotProduct", lbl_80241B28, 0, 1);
    }
    return lbl_8021A690;
}
#pragma dont_inline reset

extern "C" igS32 fn_80123AE8(igMetaObject* meta) {
    if (meta == lbl_802394E0)
        return 1;
    if (meta == lbl_80239530)
        return fn_80123A58();
    return 0;
}
