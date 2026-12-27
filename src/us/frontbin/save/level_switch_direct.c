#include "common.h"
#include "names/us/frontbin.h"

/*
 * NTSC-U version of `level_switch_direct` in src/frontbin/save/draw_save_spinner_and_fade.c:
 * (frontbin).
 */
extern s32 snd_Pump(void);

/* localdecomp:start func_U_003B78C8 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x18];
    /* 0x018 */ s16 unk_18;
    /* 0x01A */ u8 unk_1A[0x142];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ u8 unk_168[0x14];
    /* 0x17C */ s32 unk_17C;
} MemcardStateDirectUs;
typedef struct {
    /* 0x00 */ u8 unk_00[7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08[8];
} SoundStreamFlagUs;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u32 unk_10;
} S_2276C0_3B78C8;
typedef struct {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ s32 unk_90[6];
} SoundStateHandlesUs;
extern s32 D_U_001D5B94_003B78C8;
extern s32 D_U_001D9DAC_003B78C8;
extern s32 D_001D4CEC_003B78C8;
extern s32 D_001D545C_003B78C8;
extern s32 D_U_001D9D84_003B78C8;
extern u8 D_U_00227500_003B78C8[];
extern S_2276C0_3B78C8 D_U_002276C0_003B78C8;
extern SoundStateHandlesUs D_001A30B0_003B78C8;
extern MemcardStateDirectUs D_00142430_003B78C8;
extern SoundStreamFlagUs D_001CCFD0_003B78C8;
extern void func_U_00388440_003B78C8();
extern void func_U_003BD868_003B78C8();
extern void func_0011F0A0_003B78C8();
extern void func_0013CF80_003B78C8(s32, s32, s32, s32, s32);
extern void func_0013CA28_003B78C8(void);
extern void func_U_003A0010_003B78C8(void);
extern void func_U_0039CBA0_003B78C8(void);
extern void func_0013BF00_003B78C8(s32);
extern void func_0013BED0_003B78C8(void);
extern void func_U_00397490_003B78C8(void);
extern void func_U_00395FF0_003B78C8(void);
extern s32 func_0013CF40_003B78C8(s32);
extern void func_U_0039D6C8_003B78C8(s32);
extern void func_U_00385B60_003B78C8(s32);
extern void func_U_00395360_003B78C8(void);
extern void func_0013CDF0_003B78C8(s32);
extern void func_U_003A4580_003B78C8(void);
/*
 * Tears down the current level and loads the next one (`level_requested`) from disc without a
 * transition screen: stops and unloads sounds, waits for card and disc work, fades to black and
 * reads the level chunk. `level_switch_direct_us` (PAL, boot_elf).
 */
void level_switch_direct_us(void) {
    s32 i;
    func_U_00388440_003B78C8(D_U_00227500_003B78C8, -1, 0x80);
    D_U_002276C0_003B78C8.unk_10 |= 0x80000000;
    D_U_001D5B94_003B78C8 = 6;
    func_U_003BD868_003B78C8();
    func_0011F0A0_003B78C8(0);
    func_0013CF80_003B78C8(2, 0, 0, 0, 0);
    func_0013CA28_003B78C8();
    snd_Pump();
    func_U_003A0010_003B78C8();
    func_U_0039CBA0_003B78C8();
    D_001CCFD0_003B78C8.unk_07 = 1;
    for (i = 0; i < 6; i++) {
        if (D_001A30B0_003B78C8.unk_90[i] != 0) {
            func_0013BF00_003B78C8(D_001A30B0_003B78C8.unk_90[i]);
            func_0013BED0_003B78C8();
            D_U_001D9DAC_003B78C8 = 0;
            D_001A30B0_003B78C8.unk_90[i] = 0;
        }
    }
    while (D_00142430_003B78C8.unk_15C >= 3 || D_00142430_003B78C8.unk_164 >= 0) {
        func_U_00397490_003B78C8();
        func_U_00395FF0_003B78C8();
    }
    if (D_00142430_003B78C8.unk_17C != 0) D_00142430_003B78C8.unk_17C = 0;
    if (D_00142430_003B78C8.unk_18 >= 0) D_00142430_003B78C8.unk_18 = -1;
    D_001D4CEC_003B78C8 &= ~0x200;
    func_0013CF40_003B78C8(0);
    D_001CCFD0_003B78C8.unk_07 = 0;
    func_U_0039D6C8_003B78C8(1);
    do {} while (((s32 (*)(void))snd_Pump)());
    D_001CCFD0_003B78C8.unk_07 = 1;
    func_U_00385B60_003B78C8(6);
    D_001D545C_003B78C8 = D_U_001D9D84_003B78C8;
    func_U_00395360_003B78C8();
    func_0013CDF0_003B78C8(0);
    D_001CCFD0_003B78C8.unk_07 = 0;
    func_U_003A4580_003B78C8();
}
/* localdecomp:end func_U_003B78C8 */
