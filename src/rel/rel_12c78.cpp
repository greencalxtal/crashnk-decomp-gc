// REL unit .text 0x12C78..0x12E08 (auto/tu_012c78): two flat call sequences.
//
// fn_1_12C78 runs 27 engine/game subsystem init calls in a fixed order (one
// repeat: fn_1_17AFB4). fn_1_12D00 brackets 60 SDK/game calls with
// fn_1_23D760(1) ... fn_1_23D760(0).
//
// Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_012c78.s; every call's
// arguments were traced in the asm.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_1D4AEC();
void fn_1_1E1BF4();
void fn_1_1F6F18();
void fn_1_1FFDC4();
void fn_1_2065A4();
void fn_1_2018D8();
void fn_1_1FA698();
void fn_1_17AFB4();
void fn_1_1870C4();
void fn_1_20A3F0();
void fn_1_1DE5DC();
void fn_1_22111C();
void fn_1_21BF5C();
void fn_1_22F5CC();
void fn_1_17B798();
void fn_1_209FF8();
void fn_1_1E977C();
void fn_1_209458();
void fn_1_20D728();
void fn_1_228AE0();
void fn_1_22B080();
void fn_1_1E5598();
void fn_1_1FBAD4();
void fn_1_227B00();
void fn_1_218604();
void fn_1_1E8B58();
void fn_1_23D760(int);

void fn_8009DB60();
void fn_8009D454();
void fn_8009D024();
void fn_8009CD14();
void fn_8009B4AC();
void fn_8009AD98();
void fn_8009A974();
void fn_8009A4C4();
void fn_80099564();
void fn_80098398();
void fn_80096CEC();
void fn_80094CA0();
void fn_800948D0();
void fn_800939EC();
void fn_80093488();
void fn_800931BC();
void fn_80092DD8();
void fn_800925B0();
void fn_8008E030();
void fn_8008DC9C();
void fn_8008CD14();
void fn_8008C9A0();
void fn_8008C61C();
void fn_8008C2FC();
void fn_8008AC80();
void fn_8008A838();
void fn_8008A040();
void fn_800896A8();
void fn_80089258();
void fn_80086C68();
void fn_800868C4();
void fn_8008BB40();
void fn_8008D43C();
void fn_80091F80();
void fn_8009157C();
void fn_8009B138();
void fn_80098E3C();
void fn_8009884C();
void fn_80097C14();
void fn_800960E0();
void fn_800953C0();
void fn_80094540();
void fn_80090CD8();
void fn_8008FD3C();
void fn_8008A43C();
void fn_80088804();
void fn_800922A8();
void fn_80091B64();
void fn_80093D58();
void fn_80099FE4();
void fn_80088D14();
void fn_80087CE8();
void fn_80088374();
void fn_800885BC();
void fn_800978B4();

void fn_1_12C78();
void fn_1_12D00();
}

void fn_1_12C78() {
    fn_1_1D4AEC();
    fn_1_1E1BF4();
    fn_1_1F6F18();
    fn_1_1FFDC4();
    fn_1_2065A4();
    fn_1_2018D8();
    fn_1_1FA698();
    fn_1_17AFB4();
    fn_1_1870C4();
    fn_1_20A3F0();
    fn_1_1DE5DC();
    fn_1_22111C();
    fn_1_21BF5C();
    fn_1_22F5CC();
    fn_1_17B798();
    fn_1_17AFB4();
    fn_1_209FF8();
    fn_1_1E977C();
    fn_1_209458();
    fn_1_20D728();
    fn_1_228AE0();
    fn_1_22B080();
    fn_1_1E5598();
    fn_1_1FBAD4();
    fn_1_227B00();
    fn_1_218604();
    fn_1_1E8B58();
}

void fn_1_12D00() {
    fn_8009DB60();
    fn_1_23D760(1);
    fn_8009D454();
    fn_8009D024();
    fn_8009CD14();
    fn_8009B4AC();
    fn_8009AD98();
    fn_8009A974();
    fn_8009A4C4();
    fn_80099564();
    fn_80098398();
    fn_80096CEC();
    fn_80094CA0();
    fn_800948D0();
    fn_800939EC();
    fn_80093488();
    fn_800931BC();
    fn_80092DD8();
    fn_800925B0();
    fn_8008E030();
    fn_8008DC9C();
    fn_8008CD14();
    fn_8008C9A0();
    fn_8008C61C();
    fn_8008C2FC();
    fn_8008AC80();
    fn_8008A838();
    fn_8008A040();
    fn_800896A8();
    fn_80089258();
    fn_80086C68();
    fn_800868C4();
    fn_1_23D760(0);
    fn_8008BB40();
    fn_8008D43C();
    fn_80091F80();
    fn_8009157C();
    fn_8009B138();
    fn_80098E3C();
    fn_8009884C();
    fn_80097C14();
    fn_800960E0();
    fn_800953C0();
    fn_80094540();
    fn_80090CD8();
    fn_8008FD3C();
    fn_8008A43C();
    fn_80088804();
    fn_800922A8();
    fn_80091B64();
    fn_80093D58();
    fn_80099FE4();
    fn_80088D14();
    fn_80087CE8();
    fn_80088374();
    fn_800885BC();
    fn_800978B4();
}
