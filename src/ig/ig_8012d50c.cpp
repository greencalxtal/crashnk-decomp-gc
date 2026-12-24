// ig unit (fn_8012D50C): true when both objects are of the same class.
#include "ig/ig_object.h"

extern "C" igS32 fn_8012D50C(igObject* self, igObject* other) {
    igS32 result = 0;
    if (other != 0) {
        igMetaObject* meta = self->getMeta();
        if (meta == other->getMeta())
            result = 1;
    }
    return result;
}
