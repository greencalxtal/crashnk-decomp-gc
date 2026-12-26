// port/src/dvd_host.cpp - the Dolphin DVD file calls on the host filesystem.
//
// A DVD path is looked up under PORT_DISC_ROOT (environment, default "."),
// ignoring case and taking either slash, as the disc's file table does.
//
// shortcut: reads are synchronous (DVDReadAsyncPrio calls back before it
// returns) and there is no directory listing yet; add one when a stage stops
// at its stub, and a reader thread if loading stalls the frame.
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

// Turns a disc path into a host path; false when the disc has no such entry.
static bool resolve(const char* name, char (&path)[1024])
{
    const char* root = getenv("PORT_DISC_ROOT");
    if ((size_t)snprintf(path, sizeof path, "%s", root ? root : ".") >= sizeof path)
        return false;
    while (*name) {
        size_t len = strcspn(name, "/\\");
        if (len == 2 && name[0] == '.' && name[1] == '.')
            return false; // never leave the disc root
        if (len && !(len == 1 && name[0] == '.') && !enterName(path, sizeof path, name, len))
            return false;
        name += len + (name[len] != 0);
    }
    return true;
}

static igS32 openHost(const char* path, DVDFileInfo* info)
{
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

extern "C" igS32 DVDOpen(const char* name, DVDFileInfo* info)
{
    char path[1024];
    return resolve(name, path) ? openHost(path, info) : 0;
}

// Entry numbers are handed out in order of first use: the index in this table.
static char** sEntries;
static igS32 sEntryCount;

extern "C" igS32 DVDConvertPathToEntrynum(const char* name)
{
    char path[1024];
    if (!resolve(name, path))
        return -1;
    for (igS32 i = 0; i < sEntryCount; i++)
        if (strcmp(sEntries[i], path) == 0)
            return i;
    char** grown = (char**)realloc(sEntries, (sEntryCount + 1) * sizeof *sEntries);
    if (!grown)
        return -1;
    sEntries = grown;
    sEntries[sEntryCount] = strdup(path);
    return sEntries[sEntryCount] ? sEntryCount++ : -1;
}

extern "C" igS32 DVDFastOpen(igS32 entry, DVDFileInfo* info)
{
    return entry >= 0 && entry < sEntryCount ? openHost(sEntries[entry], info) : 0;
}

extern "C" igS32 DVDCheckDisk()
{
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

// The game's callback starts the next block of the same file, so a request made
// from a callback waits for that callback to return instead of nesting.
struct AsyncRead {
    DVDFileInfo* info;
    void* dst;
    igS32 length, offset;
    void (*done)(igS32, DVDFileInfo*);
};

extern "C" igS32 DVDReadAsyncPrio(DVDFileInfo* info, void* dst, igS32 length, igS32 offset,
                                  void (*done)(igS32, DVDFileInfo*), igS32)
{
    static AsyncRead queue[16];
    static unsigned head, tail;
    static bool running;
    if (tail - head == 16)
        return 0;
    AsyncRead request = {info, dst, length, offset, done};
    queue[tail++ % 16] = request;
    if (running)
        return 1;
    running = true;
    while (head != tail) {
        AsyncRead r = queue[head++ % 16];
        igS32 got = DVDReadPrio(r.info, r.dst, r.length, r.offset, 2);
        if (r.done)
            r.done(got, r.info);
    }
    running = false;
    return 1;
}
