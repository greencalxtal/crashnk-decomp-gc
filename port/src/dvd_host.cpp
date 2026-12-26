// port/src/dvd_host.cpp - the Dolphin DVD file calls on the host filesystem.
//
// A DVD path is looked up under PORT_DISC_ROOT (environment, default "."),
// ignoring case and taking either slash, as the disc's file table does.
//
// shortcut: reads are synchronous and there is no DVDReadAsyncPrio or
// directory listing yet; add them when a stage stops at their stub.
#include <dirent.h>
#include <stdio.h>
#include <strings.h>

#include "ig/ig_gamecube_file.h"

extern "C" void DVDInit()
{
}

// Appends the entry of directory `path` that is `name` (len bytes), any case.
static bool enterName(char* path, size_t size, const char* name, size_t len)
{
    bool found = false;
    size_t used = strlen(path);
    if (DIR* dir = opendir(path)) {
        while (dirent* e = readdir(dir)) {
            size_t n = strlen(e->d_name);
            if (n == len && strncasecmp(e->d_name, name, len) == 0 && used + 1 + n < size) {
                path[used] = '/';
                memcpy(path + used + 1, e->d_name, n + 1);
                found = true;
                break;
            }
        }
        closedir(dir);
    }
    return found;
}

extern "C" igS32 DVDOpen(const char* name, DVDFileInfo* info)
{
    const char* root = getenv("PORT_DISC_ROOT");
    char path[1024];
    if ((size_t)snprintf(path, sizeof path, "%s", root ? root : ".") >= sizeof path)
        return 0;
    while (*name) {
        size_t len = strcspn(name, "/\\");
        if (len == 2 && name[0] == '.' && name[1] == '.')
            return 0; // never leave the disc root
        if (len && !(len == 1 && name[0] == '.') && !enterName(path, sizeof path, name, len))
            return 0;
        name += len + (name[len] != 0);
    }
    FILE* file = fopen(path, "rb");
    if (!file)
        return 0;
    long length = fseek(file, 0, SEEK_END) == 0 ? ftell(file) : -1;
    if (length < 0 || length == 0x7FFFFFFF) { // a directory seeks to the end of the range
        fclose(file);
        return 0;
    }
    memset(info, 0, sizeof *info);
    memcpy(info->cb, &file, sizeof file); // the command block is the SDK's own
    info->length = (igU32)length;
    return 1;
}

extern "C" igS32 DVDClose(DVDFileInfo* info)
{
    FILE* file;
    memcpy(&file, info->cb, sizeof file);
    if (file)
        fclose(file);
    memset(info->cb, 0, sizeof file);
    return 1;
}

// The drive reads whole 32-byte blocks, so a read may run past the end of the
// file: like the drive, report the full length, with zeros for the rest.
extern "C" igS32 DVDReadPrio(DVDFileInfo* info, void* dst, igS32 length, igS32 offset, igS32)
{
    FILE* file;
    memcpy(&file, info->cb, sizeof file);
    if (!file || length < 0 || offset < 0 || (igU32)offset > info->length || fseek(file, offset, SEEK_SET))
        return -1;
    size_t got = fread(dst, 1, length, file);
    if (ferror(file))
        return -1;
    memset((char*)dst + got, 0, length - got);
    return length;
}
