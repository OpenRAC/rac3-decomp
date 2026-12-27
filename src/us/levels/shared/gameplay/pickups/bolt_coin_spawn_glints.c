#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `bolt_coin_spawn_glints` in
 * src/levels/shared/gameplay/pickups/bolt_coin_spin_init.c: the drift rate at 60 Hz (0.02 -> 1/60)
 * and the life count used as drawn, where PAL scales it by (n * 5 + 2) / 6.
 */
#include "vu0.h"

#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_002F9350 */
#include "vu0.h"
extern s32 bolt_coin_sparkle_odds_us, bolt_coin_glint_tuning_us, D_L01_001DC348_002F9350, bolt_coin_sparkle_life_us;
extern f32 D_L01_001DC310_002F9350, D_L01_001DC308_002F9350;
extern f32 bolt_coin_sparkle_sizes_us[] __attribute__((section(".sdata")));
extern f32 D_L01_001DC340_002F9350[] __attribute__((section(".sdata")));
extern f32 D_L01_001DC30C_002F9350;
extern f32 D_L01_001DC318_002F9350;
extern s32 D_L01_001DC320_002F9350[] __attribute__((section(".sdata")));
extern f32 zero_vector_us_l01;
extern u8 *follow_sparkle_textures_us __attribute__((section(".data")));
extern s32 D_L01_001DFBC0_002F9350;
__asm__(".extern D_L01_001DC350, 4");
__asm__(".extern D_L01_001DC320, 4");
__asm__(".extern D_L01_001DC348_002F9350, 4");
__asm__(".extern D_L01_001DC34C, 4");
__asm__(".extern D_L01_001DC340, 4");
__asm__(".extern D_L01_001DC310_002F9350, 4");
__asm__(".extern D_L01_001DC308_002F9350, 4");
/* Spawns a bolt coin's glints: now and then a sparkle, each call a still glow, and unless
   no_drift is set, every other frame a slowly falling speck near the coin. */
void bolt_coin_spawn_glints_us(u8 *m, s32 disabled) {
    extern s32 fe_func_00382468(s32);
    extern f32 rand_range_us(f32,f32);
    extern s32 fe_func_00382498(s32,s32);
    extern u32 colour_lerp_us(u32,u32,f32);
    extern void particle_spawn_sparkle(void *,f32,f32,s32,s32,s32,s32,void *,f32,s32);
    extern u8 *particle_spawn_still_us(void *,s32,s32,s32,s32,s32,s32,s32,f32);
    extern void vec_random_direction_length(void *,f32,f32);
    extern void particle_spawn_drift(void *,void *,u32,s32,s32,s32,s32,s32,f32);
    vu0_v4 velocity, position;
    s32 life;
    u32 color;
    u8 *effect;
    qzero(&velocity);
    if (!fe_func_00382468(bolt_coin_sparkle_odds_us)) {
        /* The direction test sits in the argument list and the two sizes and the colour are block
         * elements, as in rac2's part_spawn_trail_puff: their addresses are taken before the test's call. */
        particle_spawn_sparkle(m+0x10,bolt_coin_sparkle_sizes_us[0],D_L01_001DC340_002F9350[1],bolt_coin_sparkle_life_us,D_L01_001DC320_002F9350[1],2,fe_func_00382468(1) ? -D_L01_001DC348_002F9350 : D_L01_001DC348_002F9350,&zero_vector_us_l01,0.0f,0);
    }
    effect=particle_spawn_still_us(m+0x10,bolt_coin_glint_tuning_us,0,0,0,2,0,0,D_L01_001DC310_002F9350);
    if(effect) effect[2]=*follow_sparkle_textures_us;
    if(!disabled && (D_L01_001DFBC0_002F9350 & 1)) {
        vec_random_direction_length(&position,0.0f,0.05f);
        vec_add_ba(&position,&position,m+0x10);
        velocity.z=-(rand_range_us(D_L01_001DC308_002F9350,D_L01_001DC30C_002F9350)*0.016666668f);
        life=fe_func_00382498(D_L01_001DC320_002F9350[5],D_L01_001DC320_002F9350[6]);
        { f32 blend=rand_range_us(0.0f,1.0f); color=colour_lerp_us(D_L01_001DC320_002F9350[2],D_L01_001DC320_002F9350[3],blend); }
        particle_spawn_drift(&position,&velocity,color,life,fe_func_00382468(255)&255,0,64,0,D_L01_001DC318_002F9350);
    }
}
/* localdecomp:end func_L01_002F9350 */
