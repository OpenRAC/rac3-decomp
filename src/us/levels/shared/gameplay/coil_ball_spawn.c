#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/veldin_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

extern u8 hero_position_us[];
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 vec_length_us(void *);
extern void aim_bend_to_point(f32 speed, f32 range, f32 max_angle, void *out, void *from);
extern s32 projectile_curve_acquire(struct Moby *ball, s32 a1, f32 x, f32 y, f32 z);
extern u8 *coil_arcs_us;
extern struct CoilLightningRays *coil_lightning_rays_us;
extern void vec_set_length_us(struct CoilLightningRays *, struct CoilLightningRays *, f32);

/* localdecomp:start func_L01_0030D168 */
__asm__(".extern D_L01_001DC690, 4");
__asm__(".extern D_L01_001DC694, 4");
extern s32 coil_ball_count_us;
extern s32 coil_ball_buffers_ready_us;
extern s32 coil_ball_slots_us[];
extern s32 coil_balls_at_limit(void);
extern u8 *align_l01_up_16(u8 *);
/*
 * The Plasma Coil's ball (class 0xA9B) from pos at velocity x 1.2 (PAL's frame), in the first free
 * of 5 slots; none while 4 are out. In the aiming camera modes it bends toward the aim point. The
 * first one also clears the sparks' and arcs' slots; each ball gets 20 sparks. One pointer holds
 * the gun's vars, read before the once-only test, and then the buffer they point to: it conflicts
 * with $a0 that way and gets $v0.
 */
struct Moby *coil_ball_spawn_us(struct Moby *gun, s32 level, vu0_q *pos, f32 *velocity)
{
    struct Moby *ball;
    struct CoilBallVars *vars;
    f32 at[4];
    vu0_q *place;
    s32 i;
    struct CoilBall2Vars *buf;
    if (coil_balls_at_limit() != 0) {
        return 0;
    }
    for (i = 0; i < 5; i++) {
        if (coil_ball_slots_us[i * 4] == 0) {
            break;
        }
    }
    ball = moby_spawn_us(0xA9B, 0x80);
    if (ball != 0) {
        ball->state = 0;
        ball->draw_dist = 0xFF;
        ball->update_dist = 0xFF;
        vars = ball->pvar;
        place = (vu0_q *)&ball->position;
        *place = *pos;
        *(vu0_q *)at = *place;
        /* its shadow made at the hero, then put where it starts */
        *place = *(vu0_q *)hero_position_us;
        vars->shadow = projectile_curve_acquire(ball, 0, 1.0f, 1.0f, 1.0f);
        *place = *(vu0_q *)at;
        vec_set_length_us((struct CoilLightningRays *)vars, (struct CoilLightningRays *)velocity, 1.0f);
        /* the hero's camera mode: not the follow camera */
        if (((struct HeroPosition *)hero_position_us)->unk_1630 != 0) {
            /* within 35 u, turned at most 80 degrees */
            ((void (*)(void *, void *, f32, f32, f32))aim_bend_to_point)(vars, place, vec_length_us(vars), 35.0f, DEG_TO_RAD(80.0f));
        }
        vars->life = 160;
        vars->sound = 20;
        vars->slot = i;
        coil_ball_slots_us[i * 4] = (s32)ball;
        coil_ball_count_us++;
        vars->radius = 2.5f;
        vars->level = level;
        vars->timer = 0;
        vars->unk_34 = 0;
        vars->cand = 0;
        vars->gun_class = gun->oclass;
        buf = gun->pvar;
        if (coil_ball_buffers_ready_us == 0) {
            buf = buf->buf;
            coil_lightning_rays_us = (struct CoilLightningRays *)buf;
            coil_arcs_us = align_l01_up_16(buf->unk_C00);
            align_l01_up_16(coil_arcs_us + 0x780);
            coil_ball_buffers_ready_us = 1;
            for (i = 63; i >= 0; i--) {
                coil_lightning_rays_us[i].owner = 0;
            }
            for (i = 0; i < 12; i++) {
                ((CoilRaysReleaseCoilArc *)coil_arcs_us)[i].used = 0;
            }
        }
        for (i = 0; i < 20; i++) {
            coil_ray_add((s32)ball);
        }
    }
    return ball;
}
/* localdecomp:end func_L01_0030D168 */
