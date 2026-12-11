// REL unit .text 0x13F77C..0x13F804 (inside auto/tu_13f2a0): map the DVD drive
// status to a VV device-state number through the 13-entry jump table at
// jumptable_1_data_1B290.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// The table entries (retail .data, read from the ELF relocations) give:
//   FATAL_ERROR -> 13, END -> 0, BUSY -> 2, WAITING -> 0, COVER_CLOSED -> 0,
//   NO_DISK -> 14, COVER_OPEN -> 19, WRONG_DISK -> 15, MOTOR_STOPPED -> 18,
//   PAUSING -> 22, IGNORED -> 0, CANCELED -> 0, RETRY -> 1, other -> 0.
// The returned numbers are retail constants; only the mapping is verified.
// The case labels are the SDK DVD state values (dvd.h is not on the REL
// include path, so the names are kept as comments).

extern "C" int DVDGetDriveStatus(void);

extern "C" int fn_1_13F77C(void) {
    switch (DVDGetDriveStatus()) {
    case -1:  // DVD_STATE_FATAL_ERROR
        return 13;
    case 0:  // DVD_STATE_END
        return 0;
    case 1:  // DVD_STATE_BUSY
        return 2;
    case 2:  // DVD_STATE_WAITING
        return 0;
    case 3:  // DVD_STATE_COVER_CLOSED
        return 0;
    case 4:  // DVD_STATE_NO_DISK
        return 14;
    case 5:  // DVD_STATE_COVER_OPEN
        return 19;
    case 6:  // DVD_STATE_WRONG_DISK
        return 15;
    case 7:  // DVD_STATE_MOTOR_STOPPED
        return 18;
    case 8:  // DVD_STATE_PAUSING
        return 22;
    case 9:  // DVD_STATE_IGNORED
        return 0;
    case 10:  // DVD_STATE_CANCELED
        return 0;
    case 11:  // DVD_STATE_RETRY
        return 1;
    default:
        return 0;
    }
}
