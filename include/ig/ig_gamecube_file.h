// igGamecubeFile (0x84 bytes): a DVD file, streamed or loaded whole into a buffer.
#ifndef IG_GAMECUBE_FILE_H
#define IG_GAMECUBE_FILE_H

#include "ig/ig_object.h"

struct DVDFileInfo {
    igU8 cb[0x30];
    igU32 startAddr;
    igU32 length;  // +0x34
    void* callback;
};

class igGamecubeFile : public igObject {
public:
    virtual igResult open(igS32 mode);  // +0x50
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual igS32 read(void* dst, igS32 size, igS32 count);  // +0x60

    char* _name;            // +0x08
    char* _path;            // +0x0C
    igU8 _10[0x14 - 0x10];
    igS32 _defaultMode;     // +0x14: used for mode 8
    igU8 _18[0x28 - 0x18];
    char* _28;
    DVDFileInfo _info;      // +0x2C
    igU8 _isOpen;           // +0x68
    igS32 _position;        // +0x6C
    igU32 _size;            // +0x70
    igU8 _streaming;        // +0x74: read from the disc instead of _buffer
    igS8* _buffer;          // +0x78: the whole file, closed by a -1 byte
    igObject* _7C;
    igU8 _80[4];
};

#endif
