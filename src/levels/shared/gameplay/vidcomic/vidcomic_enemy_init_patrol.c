#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* declared by functions of L31_003A4280.c, which this file was cut from */
typedef int u128_3A3890 __attribute__((mode(TI)));

/* localdecomp:start func_L31_003A5488 */
extern u8 *vidcomic_cuboid_array;
extern void vidcomic_motion_reset(void *, void *);
extern void cuboid_xz_bounds(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 ground_l31_height_below(void *, s32, void *, f32);

/* Initializes the enemy's movement: records its spawn point as the target, looks up its two
   cuboids, and places the two patrol end points on the ground at the left and right edges of the
   first one. */
void vidcomic_enemy_init_patrol(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 bounds[4];

    vidcomic_motion_reset(moby, vars + 0x150);
    *(u128_3A3890 *)(vars + 0x180) = *(u128_3A3890 *)(moby + 0x10);
    if (*(s32 *)(vars + 0x1B0) != -1) {
        *(u8 **)(vars + 0x1B4) = vidcomic_cuboid_array + *(s32 *)(vars + 0x1B0) * 0x80;
    } else {
        *(u8 **)(vars + 0x1B4) = 0;
    }
    if (*(s32 *)(vars + 0x1B8) != -1) {
        *(u8 **)(vars + 0x1BC) = vidcomic_cuboid_array + *(s32 *)(vars + 0x1B8) * 0x80;
    } else {
        *(u8 **)(vars + 0x1BC) = 0;
    }
    *(s32 *)(vars + 0x1C4) = 0;
    cuboid_xz_bounds(*(u8 **)(vars + 0x1B4), &bounds[0], &bounds[1], &bounds[2], &bounds[3]);
    *(u128_3A3890 *)(vars + 0x190) = *(u128_3A3890 *)(moby + 0x10);
    *(f32 *)(vars + 0x190) = bounds[0];
    *(f32 *)(vars + 0x198) = bounds[2];
    *(f32 *)(vars + 0x198) = ground_l31_height_below(vars + 0x190, 0, moby, bounds[3] - bounds[2]);
    *(u128_3A3890 *)(vars + 0x1A0) = *(u128_3A3890 *)(moby + 0x10);
    *(f32 *)(vars + 0x1A0) = bounds[1];
    *(f32 *)(vars + 0x1A8) = bounds[2];
    *(f32 *)(vars + 0x1A8) = ground_l31_height_below(vars + 0x1A0, 0, moby, bounds[3] - bounds[2]);
}
/* localdecomp:end func_L31_003A5488 */

/* localdecomp:start func_L31_003A55A0 */
typedef struct VidcomicEnemyAnimMoby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x43 - 0x21];
    u8 anim;
    f32 f44;
    f32 f48;
    f32 f4C;
} VidcomicEnemyAnimMoby;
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
void vidcomic_enemy_enter_state(u8 *moby, s32 state) {
    VidcomicEnemyAnimMoby *m = (VidcomicEnemyAnimMoby *)moby;
    s32 blend_frames;

    moby_set_state(m, state, -1);
    switch (m->state) {
    case 0:
        break;
    case 1:
        if (m->anim != 1) moby_anim_blend(m, 1, 0, vidcomic_enemy_blend_ticks);
        break;
    case 2:
        if (m->anim != 10) moby_anim_blend(m, 10, 0, vidcomic_enemy_run_blend_ticks);
        break;
    case 3:
        if (m->anim != 3) moby_anim_blend(m, 3, 0, vidcomic_enemy_blend_ticks);
        m->f48 = vidcomic_enemy_windup_anim_speed;
        break;
    case 4:
        if (m->anim != 5) moby_anim_blend(m, 5, vidcomic_enemy_strike_start_frame, 4);
        m->f48 = vidcomic_enemy_strike_anim_speed;
        break;
    case 5:
        if (m->anim != 8) moby_anim_blend(m, 8, vidcomic_enemy_death_start_frame, vidcomic_enemy_death_blend_ticks);
        m->f48 = vidcomic_enemy_death_anim_speed;
        m->f44 = m->f44 + m->f4C;
        break;
    case 6:
        if (m->anim != 10) moby_anim_blend(m, 10, 0, vidcomic_enemy_run_blend_ticks);
        break;
    case 7:
        blend_frames = vidcomic_enemy_blend_ticks;
        if (m->anim == 10) blend_frames = vidcomic_enemy_run_blend_ticks;
        if (m->anim != 1) moby_anim_blend(m, 1, 0, blend_frames);
        m->f48 = 1.0f;
        break;
    case 8:
        blend_frames = vidcomic_enemy_blend_ticks;
        if (m->anim == 10 || m->anim == 7) blend_frames = vidcomic_enemy_run_blend_ticks;
        if (m->anim != 2) moby_anim_blend(m, 2, 0, blend_frames);
        break;
    case 9:
        if (m->anim != 0) moby_anim_blend(m, 0, 0, vidcomic_enemy_blend_ticks);
        m->f48 = 1.0f;
        break;
    case 10:
        moby_anim_blend(m, 7, vidcomic_enemy_hit_start_frame, vidcomic_enemy_hit_blend_ticks);
        m->f48 = vidcomic_enemy_hit_anim_speed;
        m->f44 = m->f44 + m->f4C;
        break;
    case 11:
        if (m->anim != 6) moby_anim_blend(m, 6, 0, vidcomic_enemy_blend_ticks);
        m->f48 = vidcomic_enemy_recover_anim_speed;
        break;
    case 12:
        if (m->anim != 2) moby_anim_blend(m, 2, 0, vidcomic_enemy_blend_ticks);
        break;
    case 13:
        if (m->anim != 1) moby_anim_blend(m, 1, 0, vidcomic_enemy_blend_ticks);
        m->f48 = 1.0f;
        break;
    case 66:
        break;
    }
}
/* localdecomp:end func_L31_003A55A0 */
