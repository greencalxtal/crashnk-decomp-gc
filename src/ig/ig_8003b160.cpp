// igGamecubeFile::read, .text 0x8003B160-0x8003B460.
#include "ig/ig_gamecube_file.h"

extern "C" {
igS32 DVDReadPrio(DVDFileInfo* info, void* dst, igS32 length, igS32 offset, igS32 prio);
void* memcpy(void* dst, const void* src, unsigned long size);
}

#define ALIGN32(p) ((char*)(((igU32)(p) + 31) & ~31))

// The disc wants a 32-byte aligned buffer and length and a 4-byte aligned
// offset, so unaligned requests go through a bounce buffer on the stack.
// Returns the elements read, 0 on an error.
extern "C" igS32 fn_8003B160(igGamecubeFile* self, void* dst, igS32 size, igS32 count) {
    if (!self->_isOpen)
        return 0;
    if (self->_position == self->_size)
        return 0;

    bool error = false;
    igS32 done = 0;
    if (!self->_streaming) {
        igS32 left = self->_size - self->_position;
        done = count;
        if (count > left)
            done = left;
        memcpy(dst, self->_buffer + self->_position, done);
    } else {
        igS32 bytes = size * count;
        igS32 left = self->_size - self->_position;
        if (bytes > left)
            bytes = left;
        char* out = (char*)dst;
        if (((igU32)dst & 31) == 0 && (bytes & 31) == 0 && (self->_position & 3) == 0) {
            done = DVDReadPrio(&self->_info, out, bytes, self->_position, 2);
            error = done < 0;
        } else if (((self->_position - ((igU32)out & 31)) & 3) == 0) {
            // Unaligned head and tail through the bounce buffer, the middle directly.
            char raw[0x40];
            igS32 head = 32 - ((igU32)out & 31);
            igS32 middle = 0;
            igS32 rest = bytes - head;
            igS32 tail = 0;
            if (rest < 0) {
                head = bytes;
            } else {
                tail = ((igU32)out + bytes) & 31;
                rest -= tail;
                middle = rest;
            }
            char* bounce = ALIGN32(raw);
            igU32 position = self->_position;
            if (head) {
                igS32 skew = position & 3;
                igS32 got = DVDReadPrio(&self->_info, bounce, 32, position - skew, 2);
                error = got < 0;
                if (!error) {
                    if (head > got - skew)
                        head = got - skew;
                    memcpy(out, bounce + skew, head);
                    done = head;
                    out += head;
                    position += head;
                }
            }
            if (!error && position < self->_size && middle) {
                igS32 got = DVDReadPrio(&self->_info, out, middle, position, 2);
                error = got < 0;
                if (!error) {
                    out += got;
                    position += got;
                    done += got;
                }
            }
            if (!error && position < self->_size && tail) {
                igS32 skew = position & 3;
                igS32 got = DVDReadPrio(&self->_info, bounce, 32, position - skew, 2);
                error = got < 0;
                if (!error) {
                    igS32 n = tail;
                    if (tail > got - skew)
                        n = got - skew;
                    memcpy(out, bounce + skew, n);
                    done += n;
                }
            }
        } else {
            char raw[0x420];
            char* bounce = ALIGN32(raw);
            igU32 position = self->_position;
            igS32 left = bytes;
            while (done < bytes && !error && self->_position < self->_size) {
                igS32 skew = position & 3;
                igS32 length = (left + skew + 31) & ~31;
                if (length > 0x400)
                    length = 0x400;
                igS32 got = DVDReadPrio(&self->_info, bounce, length, position - skew, 2);
                error = got < 0;
                if (!error) {
                    igS32 n = got - skew;
                    if (n > left)
                        n = left;
                    memcpy(out, bounce + skew, n);
                    out += n;
                    position += n;
                    done += n;
                    left -= n;
                }
            }
        }
    }
    if (error)
        return 0;
    self->_position += done;
    return done / size;
}
