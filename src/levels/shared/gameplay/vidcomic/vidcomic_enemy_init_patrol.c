#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by functions of L31_003A4280.c, which this file was cut from */

/* localdecomp:start func_L31_003A5488 */
extern u8 *vidcomic_cuboid_array;
extern void vidcomic_motion_reset(void *, void *);
extern void cuboid_xz_bounds(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 ground_l31_height_below(void *, s32, void *, f32);

/* Initializes the enemy's movement: records its spawn point as the target, looks up its two
   cuboids, and places the two patrol end points on the ground at the left and right edges of the
   first one. */
void vidcomic_enemy_init_patrol(struct Moby *moby) {
    struct VidcomicEnemyInitPatrolVars *vars = moby->pvar;
    f32 bounds[4];

    vidcomic_motion_reset(moby, vars->motion);
    vars->position = moby->position;
    if (vars->cuboid_index != -1) {
        vars->cuboid = vidcomic_cuboid_array + vars->cuboid_index * 0x80;
    } else {
        vars->cuboid = 0;
    }
    if (vars->cuboid_index2 != -1) {
        vars->unk_1BC = vidcomic_cuboid_array + vars->cuboid_index2 * 0x80;
    } else {
        vars->unk_1BC = 0;
    }
    vars->unk_1C4 = 0;
    cuboid_xz_bounds(vars->cuboid, &bounds[0], &bounds[1], &bounds[2], &bounds[3]);
    vars->point = moby->position;
    vars->point.x = bounds[0];
    vars->point.z = bounds[2];
    vars->point.z = ground_l31_height_below(&vars->point, 0, moby, bounds[3] - bounds[2]);
    vars->point2 = moby->position;
    vars->point2.x = bounds[1];
    vars->point2.z = bounds[2];
    vars->point2.z = ground_l31_height_below(&vars->point2, 0, moby, bounds[3] - bounds[2]);
}
/* localdecomp:end func_L31_003A5488 */

/* localdecomp:start func_L31_003A55A0 */
extern s32 vidcomic_enemy_blend_ticks;
extern s32 vidcomic_enemy_run_blend_ticks;
extern f32 vidcomic_enemy_windup_anim_speed;
extern f32 vidcomic_enemy_strike_anim_speed;
extern f32 vidcomic_enemy_strike_start_frame;
extern f32 vidcomic_enemy_death_anim_speed;
extern f32 vidcomic_enemy_death_start_frame;
extern f32 vidcomic_enemy_death_blend_ticks;
extern f32 vidcomic_enemy_hit_anim_speed;
extern f32 vidcomic_enemy_hit_start_frame;
extern f32 vidcomic_enemy_hit_blend_ticks;
extern f32 vidcomic_enemy_recover_anim_speed;
__asm__(".extern D_L31_001DE9B4, 4");
__asm__(".extern D_L31_001DE9B8, 4");
__asm__(".extern D_L31_001DE96C, 4");
__asm__(".extern D_L31_001DE970, 4");
__asm__(".extern D_L31_001DE974, 4");
__asm__(".extern D_L31_001DE98C, 4");
__asm__(".extern D_L31_001DE994, 4");
__asm__(".extern D_L31_001DE998, 4");
__asm__(".extern D_L31_001DE9A4, 4");
__asm__(".extern D_L31_001DE9A8, 4");
__asm__(".extern D_L31_001DE9AC, 4");
__asm__(".extern D_L31_001DEA00, 4");
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Puts the enemy into a new state and starts the animation and playback speed that go with it. */
void vidcomic_enemy_enter_state(struct Moby *moby, s32 state) {
    struct Moby *m = moby;
    s32 blend_frames;

    moby_set_state(m, state, -1);
    switch (m->state) {
    case 0:
        break;
    case 1:
        if (m->cur_seq != 1) moby_anim_blend(m, 1, 0, vidcomic_enemy_blend_ticks);
        break;
    case 2:
        if (m->cur_seq != 10) moby_anim_blend(m, 10, 0, vidcomic_enemy_run_blend_ticks);
        break;
    case 3:
        if (m->cur_seq != 3) moby_anim_blend(m, 3, 0, vidcomic_enemy_blend_ticks);
        m->anim_speed = vidcomic_enemy_windup_anim_speed;
        break;
    case 4:
        if (m->cur_seq != 5) moby_anim_blend(m, 5, vidcomic_enemy_strike_start_frame, 4);
        m->anim_speed = vidcomic_enemy_strike_anim_speed;
        break;
    case 5:
        if (m->cur_seq != 8) moby_anim_blend(m, 8, vidcomic_enemy_death_start_frame, vidcomic_enemy_death_blend_ticks);
        m->anim_speed = vidcomic_enemy_death_anim_speed;
        m->anim_time = m->anim_time + m->anim_step;
        break;
    case 6:
        if (m->cur_seq != 10) moby_anim_blend(m, 10, 0, vidcomic_enemy_run_blend_ticks);
        break;
    case 7:
        blend_frames = vidcomic_enemy_blend_ticks;
        if (m->cur_seq == 10) blend_frames = vidcomic_enemy_run_blend_ticks;
        if (m->cur_seq != 1) moby_anim_blend(m, 1, 0, blend_frames);
        m->anim_speed = 1.0f;
        break;
    case 8:
        blend_frames = vidcomic_enemy_blend_ticks;
        if (m->cur_seq == 10 || m->cur_seq == 7) blend_frames = vidcomic_enemy_run_blend_ticks;
        if (m->cur_seq != 2) moby_anim_blend(m, 2, 0, blend_frames);
        break;
    case 9:
        if (m->cur_seq != 0) moby_anim_blend(m, 0, 0, vidcomic_enemy_blend_ticks);
        m->anim_speed = 1.0f;
        break;
    case 10:
        moby_anim_blend(m, 7, vidcomic_enemy_hit_start_frame, vidcomic_enemy_hit_blend_ticks);
        m->anim_speed = vidcomic_enemy_hit_anim_speed;
        m->anim_time = m->anim_time + m->anim_step;
        break;
    case 11:
        if (m->cur_seq != 6) moby_anim_blend(m, 6, 0, vidcomic_enemy_blend_ticks);
        m->anim_speed = vidcomic_enemy_recover_anim_speed;
        break;
    case 12:
        if (m->cur_seq != 2) moby_anim_blend(m, 2, 0, vidcomic_enemy_blend_ticks);
        break;
    case 13:
        if (m->cur_seq != 1) moby_anim_blend(m, 1, 0, vidcomic_enemy_blend_ticks);
        m->anim_speed = 1.0f;
        break;
    case 66:
        break;
    }
}
/* localdecomp:end func_L31_003A55A0 */
