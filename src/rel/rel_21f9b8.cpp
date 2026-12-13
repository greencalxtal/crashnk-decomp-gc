// REL unit .text 0x21F9B8..0x21FA24: walk the item array (count at
// *(self+0x64)+8, items at *(self+0x68)+0x10), calling fn_1_21E788
// on each, then fn_80112FA0(self).

typedef signed long s32;

extern "C" void fn_1_21E788(void* item);
extern "C" void fn_80112FA0(void* self);

extern "C" void fn_1_21F9B8(void* self) {
    s32 i = 0;
    while (i < *(s32*)(*(char**)((char*)self + 0x64) + 8)) {
        void* items = *(void**)(*(char**)((char*)self + 0x68) + 0x10);
        fn_1_21E788(*(void**)((char*)items + i * 4));
        i++;
    }
    fn_80112FA0(self);
}
