# Two tiny non-code sections used to align the ELF section indices with the
# retail REL section table: in main.rel, .text is section 3, .ctors 4, ...,
# .bss 8. decomp-toolkit writes non-permitted sections as empty REL entries,
# so these pads only shift the indices and add no bytes to the REL.
#
# dtk_pad2 is also the anchor for two HA/LO relocations that the retail REL
# points at section 2 (see add_relocations in config/GCNE7D/config.yml).
    .section .dtk_pad1, "a"
    .byte 0
    .section .dtk_pad2, "a"
    .globl dtk_pad2
dtk_pad2:
    .byte 0
