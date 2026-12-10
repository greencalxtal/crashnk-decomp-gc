// REL unit .text 0x23FD1C..0x23FDB4 (from tu_23fd1c).
//
// Container search: walks the item array (pointer at +0x10, count at +0xC)
// and returns the first non-null result of the item's virtual method at
// vtable +0xC, called with the two arguments; null when no item matches.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

struct Entry {
    virtual void v0();
    virtual void* find(void* a, void* b);  // vtable +0xC
};

struct Container {
    char pad[0xC];
    s32 count;     // 0x0C
    Entry** items; // 0x10
};

extern "C" {
void* fn_1_23FD1C(Container* self, void* a, void* b) {
    Entry** it = self->items;
    while (it < self->items + self->count) {
        void* r = (*it)->find(a, b);
        if (r != 0)
            return r;
        it++;
    }
    return 0;
}
}
