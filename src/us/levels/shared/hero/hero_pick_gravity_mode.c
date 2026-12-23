#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00510E40 (src/levels/shared/L01_0050F9E8.c) */
typedef struct {
    u8 pad0[0xC20];
    s32 xC20;
    s32 xC24;
    s32 xC28;
} D_001A4BE0_t;
extern D_001A4BE0_t hero_us;
extern D_001A4BE0_t hero_us;
extern D_001A4BE0_t hero_us;
extern D_001A4BE0_t hero_us;

/* localdecomp:start func_L01_0050CE68 */
typedef struct {
    u8 p0[0x218];
    s16 h218;
    u8 p21A[0x368 - 0x21A];
    s16 h368;
    u8 p36A[0x36E - 0x36A];
    s16 h36E;
    u8 p370[0x1479 - 0x370];
    u8 b1479;
    u8 p147A[2];
    u8 b147C;
    u8 p147D[0x25C4 - 0x147D];
    s32 state;
} HeroGravityState;
extern s32 D_L01_001D673C_0050CE68;
extern s32 D_L01_001D6740_0050CE68;
__asm__(".extern D_L01_001D6740_0050CE68, 4");
extern u8 gravity_boots_owned_us[];

s32 hero_pick_gravity_mode(void) {
    s32 r = (*(HeroGravityState *)&hero_us).h368;
    if (D_L01_001D673C_0050CE68 != 0 && D_L01_001D6740_0050CE68 == 0) {
        r = 2;
    }
    if (D_L01_001D6740_0050CE68 != 0 || (*(HeroGravityState *)&hero_us).state == 0x3B || ((*(HeroGravityState *)&hero_us).state == 0x73 && (*(HeroGravityState *)&hero_us).b147C == 0) || (*(HeroGravityState *)&hero_us).state == 0x72 ||
        (*(HeroGravityState *)&hero_us).h218 != 0 || ((*(HeroGravityState *)&hero_us).b1479 != 0 && gravity_boots_owned_us[0] != 0 && (*(HeroGravityState *)&hero_us).state == 0 && (*(HeroGravityState *)&hero_us).h36E < 4)) {
        r = 1;
    }
    if (r == 1 && (*(HeroGravityState *)&hero_us).b147C != 0 && (*(HeroGravityState *)&hero_us).b1479 == 0) {
        r = 0;
    }
    return r;
}
/* localdecomp:end func_L01_0050CE68 */
