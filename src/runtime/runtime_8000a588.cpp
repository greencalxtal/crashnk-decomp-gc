// runtime unit .text 0x8000A588-0x8000A754
// MetroTRK message buffers.

#include "PowerPC_EABI_Support/MetroTRK/trk_buf.h"

extern "C" {
void fn_8000DD68(void*);
void fn_8000DD70(void*);
void fn_8000DD78(void*);
void fn_8000AB24(const char*);
extern const char lbl_801E62E0[];
int fn_8000A618(int*, TrkBuf**);
int TRKInitializeMessageBuffers();
}

extern "C" void fn_8000A588(int id) {
    if (id != -1 && id >= 0 && id < 3) {
        TrkBuf* buf = &lbl_8022E700[id];
        fn_8000DD70(buf);
        buf->inUse = 0;
        fn_8000DD68(buf);
    }
}

extern "C" void* TRKGetBuffer(int id) {
    TrkBuf* buf = 0;
    if (id >= 0 && id < 3) {
        buf = &lbl_8022E700[id];
    }
    return buf;
}

extern "C" int fn_8000A618(int* outId, TrkBuf** outBuf) {
    int err = 0x300;
    int i;
    *outBuf = 0;
    for (i = 0; i < 3; i++) {
        TrkBuf* buf = (TrkBuf*)TRKGetBuffer(i);
        fn_8000DD70(buf);
        if (buf->inUse == 0) {
            buf->length = 0;
            buf->position = 0;
            buf->inUse = 1;
            err = 0;
            *outBuf = buf;
            *outId = i;
            i = 3;
        }
        fn_8000DD68(buf);
    }
    if (err == 0x300) {
        fn_8000AB24(lbl_801E62E0);
    }
    return err;
}

extern "C" int TRKInitializeMessageBuffers() {
    int i;
    for (i = 0; i < 3; i++) {
        fn_8000DD78(&lbl_8022E700[i]);
        fn_8000DD70(&lbl_8022E700[i]);
        lbl_8022E700[i].inUse = 0;
        fn_8000DD68(&lbl_8022E700[i]);
    }
    return 0;
}
