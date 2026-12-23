#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U version of func_003820B8 (frontbin): 8 -> 10 */

typedef struct {
    u8 pad[0x84];
    s32 f84;
} PacketBufferInfo;
extern void func_11A264(s32, s32, s32);
typedef struct { u8 p0[4]; s32 f4; u8 p8[4]; s32 fC; u8 p10[0x14]; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; } BootGsBufferLayout;
typedef struct { u8 p0[0x18]; u8 *f18; u8 p1C[0x5C]; s32 f78; } BootMemoryBuffers;
typedef struct { u8 p0[7]; u8 f7; u8 p8[0x1C]; s32 f24; u8 p28[0x14]; s16 f3C; u8 p3E[2]; u8 f40; u8 f41; u8 f42; u8 f43; s32 f44; u8 p48[6]; s16 f4E; u8 p50[0x1C]; s32 f6C; u8 p70[6]; s16 f76; u8 p78[0x44]; s32 fBC; u8 pC0[6]; s16 fC6; } BootMusicState;
typedef struct { u8 p0[0x18]; s32 f18; u8 p1C[0x14]; s32 f30; } S_16C580_37D200;
typedef struct { u8 p0[0x64C]; s32 f64C; u8 p650[0x38]; s32 f688; s32 f68C; } BootDiscToc;
typedef struct { s32 f0; u8 p4[0xB3]; u8 fB7; } BootRegionSettings;
typedef struct { u8 p0[0x15C]; s32 f15C; u8 p160[4]; s32 f164; } S_142430_37D200;
typedef struct { u8 p0[0x2C]; s32 f2C; } TextTableInfo;
typedef struct { u8 p0[0x1A0]; s32 f1A0; s32 f1A4; } BootPadButtons;
typedef struct { s32 a; s32 b; } BootLevelSelectEntry;
typedef struct { s32 off; s32 size; } H_37D200;
extern s32 boot_demo_combo_cooldown_us;
extern s32 func_12C908(s32);
extern s32 func_13D3C8(void);
extern void func_13D3C0(s32);
typedef struct { u8 p0[0xAD]; u8 bAD; } S_143950_37DD30;
typedef struct { u8 p0[0x15C]; s32 f15C; u8 p160[4]; s32 f164; s32 f168; } S_142430_37DD30;
extern void func_13D3C0(s32);
typedef struct { u8 pad0[0x2C]; s32 f2C; } S_00318CC0_0037DF28;
extern s32 boot_demo_combo_cooldown_us;
/* localdecomp:start func_U_0037E060 */
extern s32 boot_demo_combo_cooldown_us;
void boot_demo_combo_cooldown_reset_us(void) { boot_demo_combo_cooldown_us = 10; }
/* localdecomp:end func_U_0037E060 */
