// REL unit .text 0x8020C..0x80264: looks up a record through fn_1_84288 and,
// when found, hands it with the caller's argument to fn_1_8468C; returns 0
// when the lookup fails. EQUIVALENT, not matching (docs/EQUIVALENT.md).

extern "C" {
extern int fn_1_84288(void*);
extern void* fn_1_8468C(void*, void*, void* record);
}

extern "C" void* fn_1_8020C(char* self, void* arg) {
    void* record = (void*)fn_1_84288(*(void**)(self + 4));
    if (record == 0)
        return 0;
    return fn_1_8468C(*(void**)(self + 8), arg, record);
}
