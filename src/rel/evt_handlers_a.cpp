// REL unit auto_00_000A25C0 (.text 0xA25C0..0xA33CC): script-event handlers.
//
// Status (F4): all 31 functions byte-identical to retail (reloc-masked,
// REL24 -> 0xFC000003), verified per function against
// orig/GCNE7D/sys/main.rel (REL .text at file offset 0xFC + <rel addr>).
// See docs/GAME_FIRST_UNITS.md for the verification table.
//
// Language: C++ (the retail codegen requires it — the first call of the
// shape-A handlers is a virtual call emitted as the canonical two-load
// r12 chain `lwz r12,0(r3); lwz r12,0x1C(r12); mtctr; bctrl`, which the C
// front end never produces; the struct member call does). RTTI is off.
//
// EvtObject is a stub type: only the vtable layout fact
//     *(void**)obj = vtable;  vtable[7] (offset +0x1C) = "doEvent"
// is GC-verified (all 31 handlers). The five leading virtuals (v0..v4,
// indices 0..4) only exist to place doEvent at index 7 — CodeWarrior
// prepends two destructor slots (indices 0-1) before the first declared
// virtual, so five declared virtuals land doEvent at +0x1C. Real member
// names are unknown; rename after F5 evidence.
//
// Flags (cflags_rel, representative mw_version GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0
// NOTE: plain -O4, NOT -O4,p. The ",p" suffix makes mwcc inline the
// r28-r31 saves/restores; retail calls the _savegpr_28/_restgpr_28
// runtime helpers instead (docs/TOOLCHAIN.md round-4/5 seeds never used
// callee-saved regs, so the difference went unnoticed; all of those seeds
// also match with plain -O4).

typedef signed long s32;

struct EvtObject {
    virtual s32 v0();
    virtual s32 v1();
    virtual s32 v2();
    virtual s32 v3();
    virtual s32 v4();
    virtual s32 doEvent(s32 state);   // vtable +0x1C
};

// --- shape A: s32 evt_X(EvtObject* e, s32 x, s32 a, s32 b, s32 c) ----------
//     ret = e->doEvent(ID);
//     if (ret != 0) ret = apply(ret, e, ...args);
// 24 handlers pass (e, a, b, c); evt_delayedaction / evt_recollide forward
// x as well; evt_enable/disableblaster append a s32 constant.

extern "C" s32 fn_1_A66A0(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A692C(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A6A60(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A6DC8(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A7334(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A7448(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A7554(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A7D50(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A85F4(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A7A34(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A778C(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A6F00(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A8908(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A8B1C(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A8DD8(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A8EB8(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A9070(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A9228(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A935C(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A95D0(s32 ret, EvtObject* e, s32 x, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A99F8(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A9BC8(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A9DF8(s32 ret, EvtObject* e, s32 a, s32 b, s32 c, s32 flag);
extern "C" s32 fn_1_A6560(s32 ret, EvtObject* e, s32 x, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A60F4(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A6328(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A5ED0(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A48A0(s32 ret, EvtObject* e, s32 x, s32 a, s32 b);

extern "C" s32 evt_spinout(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(8);
    if (ret != 0) {
        ret = fn_1_A66A0(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_boost(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(8);
    if (ret != 0) {
        ret = fn_1_A692C(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_burned(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(16);
    if (ret != 0) {
        ret = fn_1_A6A60(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_falling(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(8);
    if (ret != 0) {
        ret = fn_1_A6DC8(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_togglezone(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(16);
    if (ret != 0) {
        ret = fn_1_A7334(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_enablezone(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(16);
    if (ret != 0) {
        ret = fn_1_A7448(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_disablezone(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(16);
    if (ret != 0) {
        ret = fn_1_A7554(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_lifted(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(44);
    if (ret != 0) {
        ret = fn_1_A7D50(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_pushed(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(32);
    if (ret != 0) {
        ret = fn_1_A85F4(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_squashed(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(12);
    if (ret != 0) {
        ret = fn_1_A7A34(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_externalanim(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(20);
    if (ret != 0) {
        ret = fn_1_A778C(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_kartdisable(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(12);
    if (ret != 0) {
        ret = fn_1_A6F00(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_jump(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(12);
    if (ret != 0) {
        ret = fn_1_A8908(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_shocked(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(8);
    if (ret != 0) {
        ret = fn_1_A8B1C(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_enabletimercontrol(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(16);
    if (ret != 0) {
        ret = fn_1_A8DD8(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_disabletimercontrol(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(16);
    if (ret != 0) {
        ret = fn_1_A8EB8(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_knockoutcrate(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(12);
    if (ret != 0) {
        ret = fn_1_A9070(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_hitwallharsh(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(8);
    if (ret != 0) {
        ret = fn_1_A9228(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_collisiondisable(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(20);
    if (ret != 0) {
        ret = fn_1_A935C(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_delayedaction(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(176);
    if (ret != 0) {
        ret = fn_1_A95D0(ret, e, x, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_resettimer(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(12);
    if (ret != 0) {
        ret = fn_1_A99F8(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_smashnearbycrates(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(24);
    if (ret != 0) {
        ret = fn_1_A9BC8(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_enableblaster(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(16);
    if (ret != 0) {
        ret = fn_1_A9DF8(ret, e, a, b, c, 1);
    }
    return ret;
}

extern "C" s32 evt_disableblaster(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(16);
    if (ret != 0) {
        ret = fn_1_A9DF8(ret, e, a, b, c, 0);
    }
    return ret;
}

extern "C" s32 evt_recollide(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(12);
    if (ret != 0) {
        ret = fn_1_A6560(ret, e, x, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_conditionalrandom(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(16);
    if (ret != 0) {
        ret = fn_1_A60F4(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_conditionalsandworm(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(8);
    if (ret != 0) {
        ret = fn_1_A6328(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_sound(EvtObject* e, s32 x, s32 a, s32 b, s32 c) {
    s32 ret = e->doEvent(264);
    if (ret != 0) {
        ret = fn_1_A5ED0(ret, e, a, b, c);
    }
    return ret;
}

// evt_static: 4-arg handler; x is forwarded to the second call, which takes
// (ret, e, x, a, b).
extern "C" s32 evt_static(EvtObject* e, s32 x, s32 a, s32 b) {
    s32 ret = e->doEvent(24);
    if (ret != 0) {
        ret = fn_1_A48A0(ret, e, x, a, b);
    }
    return ret;
}

// --- shape B: first call is the plain DOL import fn_80006E4C(ID, a, b, c) --
// (r4-r6 pass through unchanged; the compiler keeps them in their home regs).

extern "C" s32 fn_80006E4C(s32 id, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A5260(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);
extern "C" s32 fn_1_A5B54(s32 ret, EvtObject* e, s32 a, s32 b, s32 c);

extern "C" s32 evt_animated(EvtObject* e, s32 a, s32 b, s32 c) {
    s32 ret = fn_80006E4C(52, a, b, c);
    if (ret != 0) {
        ret = fn_1_A5260(ret, e, a, b, c);
    }
    return ret;
}

extern "C" s32 evt_sfx(EvtObject* e, s32 a, s32 b, s32 c) {
    s32 ret = fn_80006E4C(44, a, b, c);
    if (ret != 0) {
        ret = fn_1_A5B54(ret, e, a, b, c);
    }
    return ret;
}
