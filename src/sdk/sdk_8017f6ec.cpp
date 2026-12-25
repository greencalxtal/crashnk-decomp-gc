// Dolphin SDK: reset hook, retail .text 0x8017F6EC..0x8017F728.
// Written from the retail asm. When f is set it acks the MEM interrupt status
// at 0xCC004010 (__MEMRegs[8]) and masks the PI interrupts 0xF0000000.
#include <dolphin/os.h>
#include <dolphin/os/OSInterrupt.h>

extern "C" {

BOOL OnReset(BOOL f) {
  if (f) {
    *(volatile u16*)0xCC004010 = 0xFF;
    __OSMaskInterrupts(0xF0000000);
  }
  return TRUE;
}

} // extern "C"
