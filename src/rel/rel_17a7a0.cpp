// REL unit .text 0x17A7A0..0x17A7F4 (1 function).
//
// Singleton accessor: a global pointer to an object whose state word (+0x24)
// has bit 2 set once it is initialised; otherwise the creator is called with
// the class's getMetaObject function, then the global is returned.
// Twin group of 244 copies (src/rel/twins/singleton_get.tpl).
// Names are local placeholders.

typedef unsigned char u8;
typedef unsigned long u32;

struct TwinSingleton {
    u8 pad0[0x24];
    u32 state;  // 0x24
};

extern TwinSingleton* lbl_1_bss_49150;
extern "C" void vvigFsDevice_getMetaObject();
extern "C" void fn_80057158(void (*meta)());

extern "C" TwinSingleton* fn_1_17A7A0() {
    if (lbl_1_bss_49150 == 0 || (lbl_1_bss_49150->state & 4) == 0) {
        fn_80057158(vvigFsDevice_getMetaObject);
    }
    return lbl_1_bss_49150;
}
