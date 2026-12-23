// REL unit .text 0x144B44..0x144B90: console reset after a fatal error.
// Equivalent. OSResetSystem gets (DVDCheckDisk() == 0) as its first argument:
// the retail cntlzw/srwi pair computes exactly that.

extern "C" {
void GXAbortFrame(void);
void VISetBlack(int black);
void VIFlush(void);
void VIWaitForRetrace(void);
int DVDCheckDisk(void);
void OSResetSystem(int reset, int mask, int force);
}

extern "C" int fn_1_144B44(void) {
    GXAbortFrame();
    VISetBlack(1);
    VIFlush();
    VIWaitForRetrace();
    OSResetSystem(DVDCheckDisk() == 0, 0, 0);
    return 1;
}
