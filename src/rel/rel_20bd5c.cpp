// REL unit .text 0x20BD5C..0x20BDC4.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Small predicate over an object at +0x28: the first test is a helper that
// returns whether a byte field at +0x21 is zero; when it is not zero the
// result is true, otherwise the object's vtable slot +0x50 decides. Names are
// local placeholders: only offsets, vtable slots and call targets are
// verified from retail.

struct VTable50 {
    char pad[0x50];
    unsigned char (*check)(void* self, void* arg);
};

extern "C" unsigned char fn_8012534C(void* p);

extern "C" int fn_1_20BD5C(void* self) {
    char* p = (char*)self;
    int result = 0;
    if (fn_8012534C(p) == 0) {
        void* obj = *(void**)(p + 0x28);
        VTable50* vt = *(VTable50**)obj;
        if (vt->check(obj, p) != 0) {
            result = 1;
        }
    } else {
        result = 1;
    }
    return result;
}
