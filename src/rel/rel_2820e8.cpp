// REL unit .text 0x2820E8..0x2824A4 region:
// fn_1_2820E8 scans arg0's +0x1C list (slot 0x30 on
// arg0, AABB overlap against arg1+0x30..0x48); on an
// overlap it tests arg1's +0x10 list through slot
// 0x1C (skipped when the saved done flag from the
// previous item is set), then erases flagged items
// from arg1's +0x18 list until an unflagged one is
// found, and expands arg1's bounds at +0x30..+0x48
// from the remaining unflagged items (first item
// copies, later items min/max the +0x30/+0x34/+0x38
// mins and +0x40/+0x44/+0x48 maxes). Returns the
// accumulated hit byte.
// fn_1_28239C (mode in r6): when mode==1, erase
// arg0(+8)-keyed entries from arg1+8's list via
// fn_1_97CE0, then swap-remove arg1 from arg0's
// +0x1C list when found. Returns 0.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef u8 (*Slot30Fn)(void* self, void* item);
typedef u8 (*Slot1CFn)(void* self, void* arg);

extern "C" {
u8 fn_1_2820E8(void* arg0, char* arg1);
s32 fn_1_28239C(void* arg0, void* arg1, void* arg2, s32 mode);
void* fn_1_25AE08(void* list, void* elem);
void* fn_1_97CE0(void* vec, void* pos);
}

extern "C" u8 fn_1_2820E8(void* arg0_, char* arg1) {
    char* arg0 = (char*)arg0_;
    u8 done = 0;
    u8 result = 0;
    void** p = *(void***)(arg0 + 0x1C);
    void** end = *(void***)(arg0 + 0x1C) +
                 *(s32*)(arg0 + 0x20);
    while (p != end) {
        char* item = (char*)*p;
        if (((Slot30Fn*)(*(char**)arg0_))[12](arg0_, item) == 0 &&
            !( *(f32*)(item + 0x20) > *(f32*)(arg1 + 0x40)) &&
            !( *(f32*)(item + 0x30) < *(f32*)(arg1 + 0x30)) &&
            !( *(f32*)(item + 0x24) > *(f32*)(arg1 + 0x44)) &&
            !( *(f32*)(item + 0x34) < *(f32*)(arg1 + 0x34)) &&
            !( *(f32*)(item + 0x28) > *(f32*)(arg1 + 0x48)) &&
            !( *(f32*)(item + 0x38) < *(f32*)(arg1 + 0x38))) {
            u8 savedDone = done;
            s32 i;
            void** q;
            void** qEnd;
            u8 allFlagged;
            u8 first;
            for (i = 0; i < *(s32*)(arg1 + 0x10) &&
                        savedDone == 0;
                 i++) {
                char* sub = *(char**)(*(char**)(arg1 + 0x14) +
                                      i * 4);
                u8 hit = 0;
                if (((Slot1CFn*)(*(char**)item))[7](item, sub) !=
                        0 ||
                    result != 0) {
                    hit = 1;
                }
                result = hit;
            }
            q = *(void***)(arg1 + 0x20);
            qEnd = *(void***)(arg1 + 0x20) +
                   *(s32*)(arg1 + 0x1C);
            allFlagged = 1;
            while (q != qEnd) {
                char* qItem = (char*)*q;
                if (*(u8*)(qItem + 0x110) == 0) {
                    allFlagged = 0;
                    break;
                }
                q = (void**)fn_1_25AE08(arg1 + 0x18, q);
                qEnd = *(void***)(arg1 + 0x20) +
                       *(s32*)(arg1 + 0x1C);
            }
            done = allFlagged;
            q = *(void***)(arg1 + 0x20);
            first = 1;
            while (1) {
                char* qItem;
                qEnd = *(void***)(arg1 + 0x20) +
                       *(s32*)(arg1 + 0x1C);
                if (q == qEnd) {
                    break;
                }
                qItem = (char*)*q;
                if (*(u8*)(qItem + 0x110) != 0) {
                    q = (void**)fn_1_25AE08(arg1 + 0x18, q);
                    continue;
                }
                if (first != 0) {
                    *(f32*)(arg1 + 0x30) =
                        *(f32*)(qItem + 0xE0);
                    *(f32*)(arg1 + 0x34) =
                        *(f32*)(qItem + 0xE4);
                    *(f32*)(arg1 + 0x38) =
                        *(f32*)(qItem + 0xE8);
                    *(f32*)(arg1 + 0x3C) =
                        *(f32*)(qItem + 0xEC);
                    *(f32*)(arg1 + 0x40) =
                        *(f32*)(qItem + 0xF0);
                    *(f32*)(arg1 + 0x44) =
                        *(f32*)(qItem + 0xF4);
                    *(f32*)(arg1 + 0x48) =
                        *(f32*)(qItem + 0xF8);
                    *(f32*)(arg1 + 0x4C) =
                        *(f32*)(qItem + 0xFC);
                    first = 0;
                } else {
                    if (*(f32*)(qItem + 0xE0) <
                        *(f32*)(arg1 + 0x30)) {
                        *(f32*)(arg1 + 0x30) =
                            *(f32*)(qItem + 0xE0);
                    }
                    if (*(f32*)(qItem + 0xE4) <
                        *(f32*)(arg1 + 0x34)) {
                        *(f32*)(arg1 + 0x34) =
                            *(f32*)(qItem + 0xE4);
                    }
                    if (*(f32*)(qItem + 0xE8) <
                        *(f32*)(arg1 + 0x38)) {
                        *(f32*)(arg1 + 0x38) =
                            *(f32*)(qItem + 0xE8);
                    }
                    if (*(f32*)(qItem + 0xF0) >
                        *(f32*)(arg1 + 0x40)) {
                        *(f32*)(arg1 + 0x40) =
                            *(f32*)(qItem + 0xF0);
                    }
                    if (*(f32*)(qItem + 0xF4) >
                        *(f32*)(arg1 + 0x44)) {
                        *(f32*)(arg1 + 0x44) =
                            *(f32*)(qItem + 0xF4);
                    }
                    if (*(f32*)(qItem + 0xF8) >
                        *(f32*)(arg1 + 0x48)) {
                        *(f32*)(arg1 + 0x48) =
                            *(f32*)(qItem + 0xF8);
                    }
                }
                q += 1;
            }
        }
        p += 1;
        end = *(void***)(arg0 + 0x1C) + *(s32*)(arg0 + 0x20);
    }
    return result;
}

extern "C" s32 fn_1_28239C(void* arg0_, void* arg1_, void* arg2,
                           s32 mode) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    void* target;
    void* p;
    s32 count;
    s32 found;
    s32 i;
    (void)arg2;
    if (mode != 1) {
        return 0;
    }
    target = arg0_ != 0 ? (char*)arg0_ + 8 : 0;
    p = *(void**)(arg1 + 0x10);
    while ((char*)p <
           *(char**)(arg1 + 0x10) + *(s32*)(arg1 + 0xC) * 8) {
        if (*(void**)p == target) {
            p = fn_1_97CE0(arg1 + 8, p);
        } else {
            p = (char*)p + 8;
        }
    }
    count = *(s32*)(arg0 + 0x20);
    found = -1;
    for (i = 0; i < count; i++) {
        if (*(void**)((char*)*(void**)(arg0 + 0x1C) + i * 4) ==
            arg1_) {
            found = i;
            break;
        }
    }
    if (found >= 0 && found < count) {
        void** items = *(void***)(arg0 + 0x1C);
        s32 last = count - 1;
        *(s32*)(arg0 + 0x20) = last;
        items[found] = items[last];
    }
    return 0;
}
