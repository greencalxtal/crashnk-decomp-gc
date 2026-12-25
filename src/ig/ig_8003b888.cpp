// igGamecubeFile::gets, .text 0x8003B888-0x8003B960.
#include "ig/ig_gamecube_file.h"

extern "C" char* fn_8003B888(igGamecubeFile* self, char* dst, igS32 size) {
    if (!dst)
        return 0;
    if (self->_streaming)
        return 0;
    if (self->_position >= self->_size)
        return 0;
    igS32 i;
    for (i = 0; i < size - 1; i++) {
        igS8 c = self->_buffer[self->_position];
        if (c == '\n' || c == -1)
            break;
        dst[i] = c;
        self->_position++;
    }
    if (self->_buffer[self->_position] == '\n' && i < size - 1) {
        dst[i++] = '\n';
        self->_position++;
    }
    dst[i] = 0;
    return dst;
}
