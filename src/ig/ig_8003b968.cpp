// igGamecubeFile seek and tell, .text 0x8003B968-0x8003BA08.
#include "ig/ig_gamecube_file.h"

extern "C" igS32 fn_8003B968(igGamecubeFile* self, igS32 offset, igS32 origin) {
    switch (origin) {
    case 0:
        self->_position = offset;
        if (self->_position > self->_size)
            self->_position = self->_size;
        break;
    case 1:
        self->_position += offset;
        if (self->_position > self->_size)
            self->_position = self->_size;
        break;
    case 2:
        self->_position = self->_size - offset;
        if (self->_position < 0)
            self->_position = 0;
        break;
    default:
        return -1;
    }
    return 0;
}

extern "C" igS32 fn_8003BA00(igGamecubeFile* self) {
    return self->_position;
}
