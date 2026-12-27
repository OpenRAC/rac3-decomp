#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "vu0.h"

/* localdecomp:start func_L01_0038B9A8 */
#include "structs/moby.h"
extern float eruptor_ring_scale __attribute__((section(".sdata")));
extern float eruptor_dome_scale_y __attribute__((section(".sdata")));
extern float eruptor_dome_scale_x __attribute__((section(".sdata")));
extern s32 D_L01_001DDF34 __attribute__((section(".sdata")));
extern s32 eruptor_grow_radius __attribute__((section(".sdata")));
extern s32 eruptor_warp_duration __attribute__((section(".sdata")));
extern s32 eruptor_warp_timer;
extern float eruptor_band_angle_1;
extern float eruptor_band_angle_2;
extern float eruptor_band_angle_3;
extern float eruptor_band_angle_4;
extern float eruptor_band_angle_5;
extern float eruptor_band_angle_6;
extern float eruptor_band_angle_7;
extern float eruptor_band_angle_8;
extern float eruptor_band_angle_9;
extern float eruptor_band_angle_10;
extern float eruptor_band_angle_11;
extern float eruptor_band_angle_12;
__asm__(".extern D_L01_001DDF30, 4");
__asm__(".extern D_L01_001DDF34, 4");
__asm__(".extern D_L01_001DDF38, 4");
__asm__(".extern D_L01_001DDF44, 4");
__asm__(".extern D_L01_001DDF48, 4");
__asm__(".extern D_L01_001DDF4C, 4");
/*
 * Spawns the Eruptor's blast (class 0x1888) at a position, with the ground point and the charge's
 * pvars (open-rac-engine symbols.toml; its timer counts from 105).
 */
struct Moby *eruptor_blast_spawn(vu0_q *position, vu0_q *ground, vu0_q *charge_vars) {
    extern struct Moby *moby_spawn(s32, s32);
    extern float rand_angle(void);
    struct Moby *blast = moby_spawn(0x1888, 0x80);
    if (blast) {
        /* The pvars are written through byte offsets: a struct's fields (MEM_IN_STRUCT_P to cc1)
           don't conflict with the scalar globals, so cc1 moves those stores past them and the order
           is lost. The Nitro blast's at `nitro_blast_spawn` are the same fields 0x10 lower. */
        struct EruptorBlastVars *vars = blast->pvar;
        *(vu0_q *)&blast->position = *position;
        blast->update_dist = 255;
        blast->draw_dist = 255;
        blast->state = 0;
        vars->timer = 0x57;        /* the Nitro blast's 83 */
        vars->scale = 2.0f;        /* its push 1.5 */
        vars->damage_timer = 0x19;
        vars->unk_20 = 0;
        D_L01_001DDF34 = 0;
        eruptor_grow_radius = 0;
        vars->alpha = 0x50;
        vars->unk_34 = 1.0f;
        eruptor_ring_scale = 1.0f;
        *(vu0_q *)&vars->unk_10 = *ground;
        vars->intro_timer = 0x11;
        eruptor_dome_scale_y = 1.0f;
        eruptor_dome_scale_x = 1.0f;
        *(vu0_q *)&vars->unk_00 = *charge_vars;
        eruptor_warp_timer = (eruptor_warp_duration * 5 + 2) / 6;
        vars->rumble = -1;
        eruptor_band_angle_1 = rand_angle();
        eruptor_band_angle_2 = rand_angle();
        eruptor_band_angle_3 = rand_angle();
        eruptor_band_angle_4 = rand_angle();
        eruptor_band_angle_5 = rand_angle();
        eruptor_band_angle_6 = rand_angle();
        eruptor_band_angle_7 = rand_angle();
        eruptor_band_angle_8 = rand_angle();
        eruptor_band_angle_9 = rand_angle();
        eruptor_band_angle_10 = rand_angle();
        eruptor_band_angle_11 = rand_angle();
        eruptor_band_angle_12 = rand_angle();
    }
    return blast;
}
/* localdecomp:end func_L01_0038B9A8 */
