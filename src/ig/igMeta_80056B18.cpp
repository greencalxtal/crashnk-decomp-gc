// Engine unit .text 0x80056B18..0x80056B24: field count of a class.
#include "ig/ig_meta_class.h"

extern "C" igS32 fn_80056B18(igMetaObject* meta) {
    return meta->_fields->_count;
}
