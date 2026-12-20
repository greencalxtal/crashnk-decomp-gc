// REL unit .text 0x2152B0..0x2153D4 (inside auto/tu_215128): per-frame poll of
// the 0x17C-stride input/device table behind lbl_1_bss_5D550.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Scans the table's entries for the 0x8 and 0x4 flag bits; when one is found,
// switches on DVDGetDriveStatus() (13-entry jump table at
// jumptable_1_data_308B0) to decide whether the entries are notified through
// fn_1_216A54(entry, arg). The second loop runs when either the "notify" (r4)
// or the "arg" (r28) flag is set, but always passes the r28 flag, exactly like
// retail. Names are local placeholders: only offsets and call targets are
// verified.

struct Entry {
    unsigned int flags;  // 0x00
    char pad[0x17C - 4];
};

struct Table {
    char pad[8];
    int count;    // 0x08
    char pad2[4];
    Entry* entries;  // 0x10
};

struct Owner {
    char pad[0x38];
    Table* table;  // 0x38
};

extern "C" {
extern Owner* lbl_1_bss_5D550;
int DVDGetDriveStatus(void);
void MIXUpdateSettings(void);
void fn_1_216A54(Entry* entry, int arg);
}

extern "C" void fn_1_2152B0(void) {
    MIXUpdateSettings();
    Table* table = lbl_1_bss_5D550->table;

    int seenA = 0;  // r29: the 0x4 bit
    int seenB = 0;  // r31: the 0x8 bit
    int i;
    for (i = 0; i < table->count; i++) {
        unsigned int flags = table->entries[i].flags;
        if (flags & 0x8) {
            seenB = 1;
            break;
        }
        if (flags & 0x4) {
            seenA = 1;
            break;
        }
    }

    if (seenA || seenB) {
        int notify = 0;  // r4
        int arg = 0;     // r28
        // Case labels are the SDK DVD state values (dvd.h is not on the REL
        // include path, so the names are kept as comments).
        switch (DVDGetDriveStatus()) {
        case -1:  // DVD_STATE_FATAL_ERROR
            if (seenA)
                arg = 1;
            break;
        case 0:  // DVD_STATE_END
            if (seenB)
                notify = 1;
            break;
        case 4:   // DVD_STATE_NO_DISK
        case 5:   // DVD_STATE_COVER_OPEN
        case 6:   // DVD_STATE_WRONG_DISK
        case 7:   // DVD_STATE_MOTOR_STOPPED
        case 8:   // DVD_STATE_PAUSING
            arg = 1;
            break;
        }

        if (notify || arg) {
            int count = table->count;
            int offset = 0;
            for (i = 0; i < count; i++) {
                fn_1_216A54((Entry*)((char*)table->entries + offset), arg);
                offset += 0x17C;
            }
        }
    }
}
