// REL unit .text 0x1C3838..0x1C38EC (from tu_1c35f4).
//
// Allocates a value through fn_80019BB4 (a DOL arena pool member), then
// registers it in a fixed pool: scans the count entries from the end, returns
// early when the value is already there, remembers the last null slot, and
// either fills that slot or appends when the pool has room (count in
// 0..0xFFFF). Returns the allocated value.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

struct Pool {
    char pad[0x90];
    void** items;  // 0x90
    s32 count;     // 0x94
};

extern "C" {
void* fn_80019BB4(void* self);

void* fn_1_1C3838(Pool* self) {
    void* value = fn_80019BB4(self);
    s32 i;
    s32 slot = -1;
    s32 count = self->count;

    for (i = count - 1; i >= 0; i--) {
        if (self->items[i] == value)
            goto done;
        if (self->items[i] == 0)
            slot = i;
    }
    if (slot >= 0) {
        self->items[slot] = value;
    } else if (count >= 0 && count < 0x10000) {
        self->items[self->count++] = value;
    }
done:
    return value;
}
}
