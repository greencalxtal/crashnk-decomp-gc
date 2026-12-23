// Engine unit .text 0x8001B2F8..0x8001B460: writes a pool report to a file,
// or to the console when no path is given (1 function). Retail name unknown;
// it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_arena.h"

// The file object made from the pool's context (class name unknown).
class ReportFile : public igObject {
public:
    virtual void vf_050();
    virtual void vf_054();
    virtual int open(const char* path, const char* mode); // +0x58
    virtual void close();                                 // +0x5C
    virtual void vf_060();
    virtual void vf_064();
    virtual void vf_068();
    virtual void vf_06C();
    virtual void print(const char* format, ...);          // +0x70
};

extern "C" {
void fn_80019BE4(igArenaMemoryPool* pool); // lock
void fn_80019C24(igArenaMemoryPool* pool); // unlock
void* fn_8005A8B4(void* object);
ReportFile* fn_80039850(void* context);
int fn_800643C8(const char* format, ...);
void fn_800795F4(const char* format, ...);
void fn_800590E4(igObject* object);
extern char lbl_801EEB98[]; // the engine's string block
extern igU8 lbl_8023293A;   // set once the report is silenced
}

struct ReportFileRef {
    ReportFile* p;
    ReportFileRef(ReportFile* file) : p(file) {}
    ~ReportFileRef() {
        if (p)
            p->release();
    }
};

// r4..r6 are not read.
extern "C" void fn_8001B2F8(igArenaMemoryPool* self, int, int, int, const char* path) {
    char* strings = lbl_801EEB98;
    fn_80019BE4(self);
    const char* text = strings + 0x1470;
    if (path != 0) {
        ReportFileRef file(fn_80039850(fn_8005A8B4(self)));
        if (file.p->open(path, strings + 0x14AC) == 0) {
            if (self->_6C >= 2 && lbl_8023293A == 0) {
                int result = fn_800643C8(strings + 0x14B0, path);
                if (result != 1 && result == 2)
                    lbl_8023293A = 1;
            }
            fn_80019C24(self);
            return;
        }
        file.p->print(text);
        file.p->close();
    } else {
        fn_800795F4(text);
    }
    fn_80019C24(self);
}
