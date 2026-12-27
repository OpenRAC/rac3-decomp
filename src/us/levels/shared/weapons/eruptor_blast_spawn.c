#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "vu0.h"

/* localdecomp:start func_L01_0038A668 */
#include "structs/moby.h"
extern float D_L01_001DDF70_0038A668 __attribute__((section(".sdata")));
extern float D_L01_001DDF84_0038A668 __attribute__((section(".sdata")));
extern float D_L01_001DDF88_0038A668 __attribute__((section(".sdata")));
extern s32 D_L01_001DDF74_0038A668 __attribute__((section(".sdata")));
extern s32 D_L01_001DDF78_0038A668 __attribute__((section(".sdata")));
extern s32 eruptor_warp_duration_us __attribute__((section(".sdata")));
extern s32 eruptor_warp_timer_us;
extern float eruptor_band_angle_1_us;
extern float eruptor_band_angle_2_us;
extern float eruptor_band_angle_3_us;
extern float eruptor_band_angle_4_us;
extern float D_L01_001E1FB0_0038A668;
extern float eruptor_band_angle_6_us;
extern float eruptor_band_angle_7_us;
extern float eruptor_band_angle_8_us;
extern float eruptor_band_angle_9_us;
extern float eruptor_band_angle_10_us;
extern float D_L01_001E1FC8_0038A668;
extern float eruptor_band_angle_12_us;
__asm__(".extern D_L01_001DDF70_0038A668, 4");
__asm__(".extern D_L01_001DDF74_0038A668, 4");
__asm__(".extern D_L01_001DDF78_0038A668, 4");
__asm__(".extern D_L01_001DDF84_0038A668, 4");
__asm__(".extern D_L01_001DDF88_0038A668, 4");
__asm__(".extern D_L01_001DDF8C, 4");
/*
 * Spawns the Eruptor's blast (class 0x1888) at a position, with the ground point and the charge's
 * pvars (open-rac-engine symbols.toml; its timer counts from 105).
 */
struct Moby *eruptor_blast_spawn_us(vu0_q *position, vu0_q *ground, vu0_q *charge_vars) {
    extern struct Moby *moby_spawn_us(s32, s32);
    extern float rand_angle_us(void);
    struct Moby *blast = moby_spawn_us(0x1888, 0x80);
    if (blast) {
        /* The pvars are written through byte offsets: a struct's fields (MEM_IN_STRUCT_P to cc1)
           don't conflict with the scalar globals, so cc1 moves those stores past them and the order
           is lost. The Nitro blast's at func_L01_0035F340 are the same fields 0x10 lower. */
        struct EruptorBlastVars *vars = blast->pvar;
        *(vu0_q *)&blast->position = *position;
        blast->update_dist = 255;
        blast->draw_dist = 255;
        blast->state = 0;
        vars->timer = 105;        /* the Nitro blast's 83 */
        vars->scale = 2.0f;        /* its push 1.5 */
        vars->damage_timer = 30;
        vars->unk_20 = 0;
        D_L01_001DDF74_0038A668 = 0;
        D_L01_001DDF78_0038A668 = 0;
        vars->alpha = 0x50;
        vars->unk_34 = 1.0f;
        D_L01_001DDF70_0038A668 = 1.0f;
        *(vu0_q *)&vars->unk_10 = *ground;
        vars->intro_timer = 20;
        D_L01_001DDF84_0038A668 = 1.0f;
        D_L01_001DDF88_0038A668 = 1.0f;
        *(vu0_q *)&vars->unk_00 = *charge_vars;
        eruptor_warp_timer_us = eruptor_warp_duration_us;
        vars->rumble = -1;
        eruptor_band_angle_1_us = rand_angle_us();
        eruptor_band_angle_2_us = rand_angle_us();
        eruptor_band_angle_3_us = rand_angle_us();
        eruptor_band_angle_4_us = rand_angle_us();
        D_L01_001E1FB0_0038A668 = rand_angle_us();
        eruptor_band_angle_6_us = rand_angle_us();
        eruptor_band_angle_7_us = rand_angle_us();
        eruptor_band_angle_8_us = rand_angle_us();
        eruptor_band_angle_9_us = rand_angle_us();
        eruptor_band_angle_10_us = rand_angle_us();
        D_L01_001E1FC8_0038A668 = rand_angle_us();
        eruptor_band_angle_12_us = rand_angle_us();
    }
    return blast;
}
/* localdecomp:end func_L01_0038A668 */
