//@ reference: fn_1_C4A0C
typedef int s32;
// Calls virtual slot 7 of the object with 0x50; when the result is non-null,
// passes it to ${s1} with the object and the argument, and returns that result.
struct VirtObj {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void* slot7(s32 arg);
};
extern "C" void* ${s1}(void* result, void* object, s32 arg);
extern "C" void* ${name}(void* arg0, s32 arg1) {
    void* result = ((VirtObj*)arg0)->slot7(0x50);
    if (result != 0) {
        result = ${s1}(result, arg0, arg1);
    }
    return result;
}
