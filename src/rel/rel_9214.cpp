// REL unit .text 0x9214..0x938C (carved from auto/tu_00901c).
//
// Walks one work-queue range: for every slot i in [tableD0[count],
// tableBC[count]) it calls fn_1_6EE4 with the slot argument, calls the slot's
// callback with it, stores the returned object, copies the argument into the
// object's first word, replaces the object's +4 word by the base name of that
// string (after the last '\\' or '/') and clears the callback. At the end the
// range start is advanced to its end and the queue entry is marked done.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_00901c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Entry {
    u32 field0;  // 0x00
    u32 field4;  // 0x04
};

// One 0x200-byte slot of each parallel table.
struct Slot {
    u32 words[0x80];
};

struct Loader {
    u8 pad[0xBC];
    u32 tableBC[3];  // 0xBC
    u32 count;       // 0xC8
    u32 current;     // 0xCC
    u32 tableD0[3];  // 0xD0
    u8 flags[8];     // 0xDC
};

extern "C" {
extern u8 lbl_1_bss_F18[];
extern void* lbl_1_bss_E78;
extern Loader lbl_1_data_1A70;

void* fn_1_6EE4(void* obj, u32 arg);
u32 strlen(const char* s);

void fn_1_9214() {
    Loader* loader = &lbl_1_data_1A70;
    Slot* args = (Slot*)(lbl_1_bss_F18 + 0x08);
    Slot* results = (Slot*)(lbl_1_bss_F18 + 0x608);
    Slot* callbacks = (Slot*)(lbl_1_bss_F18 + 0xC08);
    s32 start = loader->tableD0[loader->count];
    s32 end = loader->tableBC[loader->count];

    for (s32 i = start; i < end; i++) {
        loader->current = i;
        void* obj = fn_1_6EE4(lbl_1_bss_E78, args[loader->count].words[i]);
        results[loader->count].words[i] =
            (u32)((void* (*)(void*, u32))callbacks[loader->count].words[i])(
                obj, args[loader->count].words[i]);
        ((Entry*)results[loader->count].words[i])->field0 =
            args[loader->count].words[i];
        char* name = (char*)((Entry*)results[loader->count].words[i])->field0;
        s32 len = (s32)strlen(name);
        for (s32 j = len - 2; j >= 0; j--) {
            if (name[j] == '\\' || name[j] == '/') {
                name = name + j + 1;
                break;
            }
        }
        ((Entry*)results[loader->count].words[i])->field4 = (u32)name;
        callbacks[loader->count].words[i] = 0;
    }
    loader->tableD0[loader->count] = loader->tableBC[loader->count];
    loader->flags[loader->count] = 1;
}
}
