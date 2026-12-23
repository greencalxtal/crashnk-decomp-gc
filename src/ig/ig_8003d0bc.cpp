// Engine unit .text 0x8003D0BC..0x8003D0EC: semaphore count setter, rejected once initialised.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

struct OSSemaphore;
extern "C" void OSInitSemaphore(OSSemaphore* sem, igS32 count);
extern "C" igS32 OSWaitSemaphore(OSSemaphore* sem);
extern "C" igS32 OSTryWaitSemaphore(OSSemaphore* sem);
extern "C" igS32 OSSignalSemaphore(OSSemaphore* sem);
extern "C" igS32 fn_8018139C(void* sem); /* count of the semaphore */

/* igGamecubeSemaphore, 0x24 bytes. */
class igGamecubeSemaphore : public igObject {
public:
    char* _08;       /* name */
    igS32 _0C;       /* initial count */
    igU32 _10;       /* maximum count */
    igU8 _14;        /* initialised */
    igU8 _15[3];
    igU8 _18[0x0C];  /* OSSemaphore */

    OSSemaphore* sem() { return (OSSemaphore*)_18; }
};

extern "C" igResult fn_8003D0BC(igGamecubeSemaphore* self, igS32 count) {
    if (!self->_14) {
        self->_10 = count;
        return lbl_802339D8;
    }
    return lbl_802339DC;
}
