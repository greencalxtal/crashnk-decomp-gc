// Dolphin SDK: OSModule link/unlink, retail .text 0x8017F28C..0x8017F6EC.
// Written from the retail asm. The module queue and the string table pointer
// are OS low-memory globals, used through their absolute addresses.
#include <dolphin/os.h>
#include <dolphin/os/OSModule.h>

extern "C" {

extern OSModuleQueue __OSModuleInfoList AT_ADDRESS(0x800030C8);
extern void* __OSStringTable AT_ADDRESS(0x800030D0);

// Declared elsewhere: Link is the common linker (OSLink passes fixed = FALSE).
BOOL Link(OSModuleInfo* newModule, void* bss, BOOL fixed);
// Empty notification hook (a bare blr in the retail image).
void fn_8017ECC8(OSModuleInfo* module);
// .data format string owned by this unit.
extern const char lbl_8022BC90[];

static u32 SectionBase(OSModuleHeader* module, u8 idx) {
  return OS_SECTIONINFO_OFFSET(OSGetSectionInfo(module)[idx].offset);
}

static void FlushSection(OSSectionInfo* s) {
  u32 base = OS_SECTIONINFO_OFFSET(s->offset);
  DCFlushRange((void*)base, s->size);
  ICInvalidateRange((void*)base, s->size);
}

// Undoes the relocations that module applies to oldModule's exports. Relocation
// targets are written in place; oldModule is only read here. Returns FALSE when
// module does not import oldModule.
BOOL Undo(OSModuleInfo* oldModule, OSModuleHeader* module) {
  OSImportInfo* imp;
  OSImportInfo* impEnd;
  OSRel* rel;
  OSSectionInfo* exec; // last executable section, flushed when left
  u32 target;          // uninitialised: the record list opens with R_DOLPHIN_SECTION

  OSModuleID id = oldModule->id;
  impEnd = (OSImportInfo*)(module->impOffset + module->impSize);
  for (imp = (OSImportInfo*)module->impOffset; imp < impEnd; imp++) {
    if (imp->id == id) {
      break;
    }
  }
  if (imp == impEnd) {
    return FALSE;
  }
  exec = NULL;

  for (rel = (OSRel*)imp->offset; rel->type != R_DOLPHIN_END; rel++) {
    target += rel->offset;

    switch (rel->type) {
    case 0: // R_PPC_NONE
    case 201: // R_DOLPHIN_NOP
      break;
    case 1: // ADDR32
      *(u32*)target = 0;
      break;
    case 2: // ADDR24
      *(u32*)target &= 0xFC000003;
      break;
    case 3: // ADDR16
      *(u16*)target = 0;
      break;
    case 4: // ADDR16_LO
      *(u16*)target = 0;
      break;
    case 5: // ADDR16_HI
      *(u16*)target = 0;
      break;
    case 6: // ADDR16_HA
      *(u16*)target = 0;
      break;
    case 7: // ADDR14
    case 8:
    case 9:
      *(u32*)target &= 0xFFFF0003;
      break;
    case 10: { // REL24: displacement to the unresolved stub, if any
      u32 disp = 0;
      if (module->unresolvedSection != 0) {
        disp = module->unresolved - target;
      }
      *(u32*)target = (*(u32*)target & 0xFC000003) | (disp & 0x03FFFFFC);
      break;
    }
    case 11: // REL14
    case 12:
    case 13:
      *(u32*)target &= 0xFFFF0003;
      break;
    case 202: { // R_DOLPHIN_SECTION
      OSSectionInfo* info = &OSGetSectionInfo(module)[rel->section];
      target = OS_SECTIONINFO_OFFSET(info->offset);
      if (exec != NULL) {
        FlushSection(exec);
      }
      exec = (info->offset & OS_SECTIONINFO_EXEC) ? info : NULL;
      break;
    }
    default:
      OSReport(lbl_8022BC90, rel->type);
      break;
    }
  }

  if (exec != NULL) {
    FlushSection(exec);
  }
  return TRUE;
}

BOOL OSLinkFixed(OSModuleInfo* newModule, void* bss) {
  if (newModule->version == 3) {
    return Link(newModule, bss, TRUE);
  }
  return FALSE;
}

BOOL OSUnlink(OSModuleInfo* oldModule) {
  OSModuleHeader* module = (OSModuleHeader*)oldModule;
  OSModuleInfo* next = oldModule->link.next;
  OSModuleInfo* prev = oldModule->link.prev;
  OSModuleInfo* cur;
  OSImportInfo* imp;
  u32 base = (u32)oldModule;
  u32 i;

  if (next == NULL) {
    __OSModuleInfoList.tail = prev;
  } else {
    next->link.prev = prev;
  }
  if (prev == NULL) {
    __OSModuleInfoList.head = next;
  } else {
    prev->link.next = next;
  }

  for (cur = __OSModuleInfoList.head; cur != NULL; cur = cur->link.next) {
    Undo(oldModule, (OSModuleHeader*)cur);
  }
  fn_8017ECC8(oldModule);

  if (__OSStringTable != NULL) {
    oldModule->nameOffset -= (u32)__OSStringTable;
  }

  if (module->prologSection != 0) {
    module->prolog -= SectionBase(module, module->prologSection);
  }
  if (module->epilogSection != 0) {
    module->epilog -= SectionBase(module, module->epilogSection);
  }
  if (module->unresolvedSection != 0) {
    module->unresolved -= SectionBase(module, module->unresolvedSection);
  }

  // The bound is re-read each pass (the store may alias the header).
  for (imp = (OSImportInfo*)module->impOffset; imp < (OSImportInfo*)(module->impOffset + module->impSize); imp++) {
    imp->offset -= base;
  }

  for (i = 1; i < module->info.numSections; i++) {
    OSSectionInfo* sec = &OSGetSectionInfo(module)[i];
    if (i == module->bssSection) {
      module->bssSection = 0;
      sec->offset = 0;
    } else if (sec->offset != 0) {
      sec->offset -= base;
    }
  }

  module->relOffset -= base;
  module->impOffset -= base;
  module->info.sectionInfoOffset -= base;
  return TRUE;
}

void __OSModuleInit(void) {
  __OSModuleInfoList.tail = NULL;
  __OSModuleInfoList.head = NULL;
  __OSStringTable = NULL;
}

} // extern "C"
