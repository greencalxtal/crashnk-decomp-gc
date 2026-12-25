// igGamecubeFile getc and ungetc, .text 0x8003B7B4-0x8003B880.
#include "ig/ig_gamecube_file.h"

extern "C" igS32 fn_8003B7B4(igGamecubeFile* self) {
    if (self->_streaming) {
        igS8 c;
        if (self->read(&c, 1, 1) == 0)
            return -1;
        else
            return c;
    }
    if (self->_position == self->_size)
        return -1;
    return self->_buffer[self->_position++];
}

extern "C" igS32 fn_8003B840(igGamecubeFile* self, igS32 c) {
    if (self->_streaming)
        return -1;
    if (self->_position > 0) {
        self->_buffer[--self->_position] = c;
        return c;
    }
    return -1;
}
