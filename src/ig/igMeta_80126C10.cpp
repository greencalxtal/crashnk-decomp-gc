// Engine unit .text 0x80126C10..0x80126EC0: two virtual methods of the
// shader-processor classes (the 8-byte igShaderProcessor and the
// igTextureTransformMovieProcessor sharing the second slot). Retail reads
// the first argument in neither. The second method walks the outer list
// at arg2+0x24, pushes each inner reference onto its slot-manager entry,
// optionally checks a per-index list through fn_801362B8/fn_80136080, then
// pops the references of the +0x0C list in reverse. EQUIVALENT, not
// matching: same instructions and calls, but GC/2.7 colours the callee
// registers differently (and keeps the pushed reference in a register
// where retail spills it to the stack, _savegpr_15 vs _savegpr_16).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

struct SlotList {
    char _00[8];
    igS32 _08;    // count
    igS32 _0C;    // capacity
    void** _10;   // items
};

extern "C" void fn_800282F4(void* array, igS32 count, igS32 size);

struct SlotEntry {
    char _00[8];
    igS32 _08;
    igS32 _0C;
    void** _10;
    void* _14;
    igS32 _18;
    void (*_1C)(void* value, void* context);

    void appendPtr(void* value) {
        igS32 count = _08;
        if (count < _0C)
            _08 = count + 1;
        else
            fn_800282F4(this, count + 1, 4);
        _10[count] = value;
    }
};

struct SlotManager {
    char _00[0x10];
    SlotList* _10;
    char _14[0x30 - 0x14];
    void* _30;
    char _34[0x44 - 0x34];
    igS32* _44;
};

struct SlotRef {
    char _00[8];
    igS16 _08;
    igS16 _0A;
};

struct ProcLists {
    char _00[8];
    SlotList* _08;
    SlotList* _0C;
    char _10[4];
    SlotList* _14;
};

struct BitsHolder {
    char _00[0x10];
    igU32* _10;
};

struct ProcArg {
    char _00[0x1C];
    SlotList* _1C;
    char _20[4];
    ProcLists* _24;
    char _28[4];
    BitsHolder* _2C;
};

struct ProcArg3 {
    char _00[0x34];
    SlotManager* _34;
};

extern "C" void fn_800F7BCC(SlotManager* manager, SlotEntry* entry, igS32 index);
extern "C" igS32 fn_80136080(void* arg, void* item);
extern "C" igS32 fn_801362B8(void* arg, ProcArg* proc);

extern "C" igS32 fn_80126C10(void* unused, ProcArg* arg) {
    return arg->_24->_08->_08 > 0;
}

extern "C" igS32 fn_80126C2C(void* unused, ProcArg* arg2, ProcArg3* arg3) {
    SlotManager* manager = arg3->_34;
    ProcLists* lists = arg2->_24;
    BitsHolder* bitsHolder = arg2->_2C;
    igU8 found = 0;
    igS32 outerCount = lists->_08->_08;

    for (igS32 i = 0; i < outerCount && !found; i++) {
        SlotList* innerList = (SlotList*)lists->_08->_10[i];
        igS32 innerCount = innerList->_08;
        for (igS32 j = 0; j < innerCount; j++) {
            SlotRef* ref = (SlotRef*)innerList->_10[j];
            igS32 index = ref->_0A + manager->_44[ref->_08];
            SlotEntry* entry = (SlotEntry*)manager->_10->_10[index];
            if (entry->_18 < 0)
                entry->_18 = entry->_08;
            entry->appendPtr(ref);
            fn_800F7BCC(manager, entry, index);
        }

        if (bitsHolder->_10[(igU32)i >> 5] & (1 << (i & 31))) {
            SlotList* checkList = (SlotList*)lists->_14->_10[i];
            if (checkList == 0) {
                if (fn_801362B8(arg3, arg2) == 2)
                    found = 1;
            } else {
                for (igS32 k = 0; k < checkList->_08; k++) {
                    if (fn_80136080(arg3, checkList->_10[k]) == 2) {
                        found = 1;
                        break;
                    }
                }
            }
        }

        SlotList* downList = (SlotList*)lists->_0C->_10[i];
        for (igS32 k = downList->_08 - 1; k >= 0; k--) {
            SlotRef* ref = (SlotRef*)downList->_10[k];
            igS32 index = ref->_0A + manager->_44[ref->_08];
            SlotEntry* entry = (SlotEntry*)manager->_10->_10[index];
            void* last = entry->_10[entry->_08 - 1];
            if (entry->_1C && last == ref)
                entry->_1C(last, manager->_30);
            entry->_08--;
            if (entry->_08 == entry->_18)
                entry->_18 = -1;
            fn_800F7BCC(manager, entry, index);
        }
    }
    igS32 result = 0;
    if (found)
        result = 2;
    return result;
}
