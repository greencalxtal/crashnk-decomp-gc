// Dolphin SDK: OSTime and __ppc_eabi_init, .text 0x8018274C..0x80182EE4.
// OSGetTime/OSGetTick read the time base, so they are asm as in the SDK.
#include "dolphin/os.h"

extern "C" {

#include "dolphin/os/OSTime.h"
#include "dolphin/base/PPCArch.h"

#define MONTH_MAX 12
#define SECS_IN_MIN 60
#define SECS_IN_HOUR (SECS_IN_MIN * 60)
#define SECS_IN_DAY (SECS_IN_HOUR * 24)
#define SECS_IN_YEAR (SECS_IN_DAY * 365)
#define BIAS 0xB2575 // days from 0 AD to 2000-01-01

// YearDays and LeapYearDays
int lbl_8022BCC8[MONTH_MAX] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
int lbl_8022BCF8[MONTH_MAX] = { 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335 };

asm OSTime OSGetTime(void) {
    nofralloc
    mftb r3, 269
    mftb r4, 268
    mftb r5, 269
    cmpw r3, r5
    bne OSGetTime
    blr
}

asm OSTick OSGetTick(void) {
    nofralloc
    mftb r3, 268
    blr
}

OSTime __OSGetSystemTime(void) {
    BOOL enabled;
    OSTime *timeAdjustAddr = (OSTime *)0x800030D8;
    OSTime result;

    enabled = OSDisableInterrupts();
    result = *timeAdjustAddr + OSGetTime();
    OSRestoreInterrupts(enabled);
    return result;
}

#pragma bool off
static int IsLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

static int GetYearDays(int year, int mon) {
    int *md = IsLeapYear(year) ? lbl_8022BCF8 : lbl_8022BCC8;

    return md[mon];
}

static int GetLeapDays(int year) {
    if (year < 1) {
        return 0;
    }
    return (year + 3) / 4 - (year - 1) / 100 + (year - 1) / 400;
}

// the calendar functions are never called in retail but were kept
#pragma force_active on

static void GetDates(int days, OSCalendarTime *td) {
    int year;
    int n;
    int month;
    int *md;

    td->wday = (days + 6) % 7;

    for (year = days / 365; days < (n = year * 365 + GetLeapDays(year)); --year) {
    }

    days -= n;
    td->year = year;
    td->yday = days;

    md = IsLeapYear(year) ? lbl_8022BCF8 : lbl_8022BCC8;
    for (month = MONTH_MAX; days < md[--month];) {
    }
    td->mon = month;
    td->mday = days - md[month] + 1;
}

#pragma dont_inline on
void OSTicksToCalendarTime(OSTime ticks, OSCalendarTime *td) {
    int days;
    int secs;
    OSTime d;

    d = ticks % OSSecondsToTicks(1);
    if (d < 0) {
        d += OSSecondsToTicks(1);
    }
    td->usec = OSTicksToMicroseconds(d) % 1000;
    td->msec = OSTicksToMilliseconds(d) % 1000;

    ticks -= d;
    days = (OSTicksToSeconds(ticks) / SECS_IN_DAY) + BIAS;
    secs = OSTicksToSeconds(ticks) % SECS_IN_DAY;
    if (secs < 0) {
        days -= 1;
        secs += SECS_IN_DAY;
    }

    GetDates(days, td);

    td->hour = secs / 60 / 60;
    td->min = (secs / 60) % 60;
    td->sec = secs % 60;
}
#pragma dont_inline reset

OSTime OSCalendarTimeToTicks(const OSCalendarTime *td) {
    OSTime secs;
    int ov_mon;
    int mon;
    int year;

    ov_mon = td->mon / MONTH_MAX;
    mon = td->mon - (ov_mon * MONTH_MAX);
    if (mon < 0) {
        mon += MONTH_MAX;
        ov_mon--;
    }
    year = td->year + ov_mon;

    secs = (OSTime)SECS_IN_YEAR * year +
           (OSTime)SECS_IN_DAY * (GetLeapDays(year) + GetYearDays(year, mon) + td->mday - 1) +
           (OSTime)SECS_IN_HOUR * td->hour + (OSTime)SECS_IN_MIN * td->min + td->sec -
           (OSTime)0xEB1E1BF80LL;

    return OSSecondsToTicks(secs) + OSMillisecondsToTicks((OSTime)td->msec) +
           OSMicrosecondsToTicks((OSTime)td->usec);
}

#pragma force_active reset

typedef void (*voidfunctionptr)(void);
__declspec(section ".ctors") extern voidfunctionptr _ctors[];

void __init_cpp(void);

void __init_user(void) {
    __init_cpp();
}

void __init_cpp(void) {
    voidfunctionptr *constructor;

    for (constructor = _ctors; *constructor; constructor++) {
        (*constructor)();
    }
}

void _ExitProcess(void) {
    PPCHalt();
}
}
