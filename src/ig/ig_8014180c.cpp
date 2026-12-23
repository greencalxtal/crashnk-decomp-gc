// Engine unit .text 0x8014180C..0x80141D3C (fn_8014180C, 1 function): adds six named
// entries (names at lbl_8021EB80 + 0x20/0x2C/0x34/0x3C/0x44/0x50, flags 0..0x20) to self.
// The retail check on lbl_8021EB80+0x20 is always true (address), so it is omitted.
#include "ig/ig_twins.h"

extern "C" char lbl_8021EB80[];
extern "C" void* lbl_802333A8; /* string pool, created on first use */
extern "C" void* fn_8004E1C0();
extern "C" void* fn_80072DC8(void* pool);
extern "C" void* fn_8003A230(void* pool);
extern "C" void* fn_800AD408(void* pool);
extern "C" igU32 fn_80046988(igS32 size);
extern "C" void* fn_8004679C(void* memory);
extern "C" void* fn_800468DC(void* pool, const char* text);
extern "C" void fn_80054CEC(void* obj, void** name);
extern "C" void fn_80054E54(void* obj);
extern "C" void fn_8005B9F8(void* list, void* value);

// Release of an object with the count at +4 (freed when the masked count is 0).
static void releaseRef(void* p) {
    if (p == 0)
        return;
    igU32 rc = *(igU32*)((char*)p + 4) - 1;
    *(igU32*)((char*)p + 4) = rc;
    if ((rc & 0x7FFFFF) == 0)
        fn_800590E4((igObject*)p);
}

// Release of a data pointer whose header {block, count} sits 8 bytes before it.
static void releaseBlock(void* data) {
    if (data == 0)
        return;
    igU32* h = (igU32*)((char*)data - 8);
    igU32 rc = h[1] - 1;
    h[1] = rc;
    if (rc == 0)
        fn_8006BD54((void*)h[0], h);
}

// Interns the name in the pool, stores it in obj, sets the flag word and links obj into self.
static void addNamed(void* self, void* obj, const char* name, igU32 flag) {
    if (lbl_802333A8 == 0) {
        igU32 mem = fn_80046988(0x10);
        lbl_802333A8 = mem ? fn_8004679C((void*)mem) : 0;
    }
    void* text = fn_800468DC(lbl_802333A8, name);
    fn_80054CEC(obj, &text);
    releaseBlock(text);
    *(igU32*)((char*)obj + 8) = flag;
    fn_80054E54(obj);
    fn_8005B9F8(self, obj);
    releaseRef(obj);
}

extern "C" void fn_8014180C(void* self) {
    addNamed(self, fn_80072DC8(fn_8004E1C0()), lbl_8021EB80 + 0x20, 0);
    addNamed(self, fn_8003A230(fn_8004E1C0()), lbl_8021EB80 + 0x2C, 4);
    addNamed(self, fn_800AD408(fn_8004E1C0()), lbl_8021EB80 + 0x34, 8);
    addNamed(self, fn_800AD408(fn_8004E1C0()), lbl_8021EB80 + 0x3C, 0x10);
    addNamed(self, fn_800AD408(fn_8004E1C0()), lbl_8021EB80 + 0x44, 0x18);
    addNamed(self, fn_800AD408(fn_8004E1C0()), lbl_8021EB80 + 0x50, 0x20);
}
