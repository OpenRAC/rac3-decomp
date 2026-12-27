#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L30_003A3070 */
typedef struct {
    f32 unk_00;
    u8 pad4[0xC];
    vu0_v4 unk_10;
    u8 unk_20[0x10];
    vu0_v4 unk_30;
    u8 goal[4];
    u8 goal2[8];
    u32 state;
    u8 pad50[0xC];
    f32 unk_5C;
    u8 pad60[0xC];
    f32 unk_6C;
    f32 unk_70;
    u8 pad74[8];
    s32 unk_7C;
} VidcomicEnemyWaitVars;
typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ f32 unk_24;
} VidcomicEnemyMobyClass;
typedef struct {
    u8 pad[0x24];
    VidcomicEnemyMobyClass *unk_24;
    u8 pad28[4];
    f32 scale;
    u8 pad30[0x10];
    u8 prev_key;
    u8 cur_key;
    u8 unk_42;
    u8 cur_seq;
    u8 pad44[0x24];
    VidcomicEnemyWaitVars *pvars;
    u8 pad6C[0xF4 - 0x6C];
    u8 angle[4];
    u8 angle2[4];
} VidcomicEnemyWaitMoby;
__asm__(".extern D_L30_001DE8A0, 4");
__asm__(".extern D_L30_001DE8A4, 4");
__asm__(".extern D_L30_001DE8A8, 4");
__asm__(".extern D_L30_001DE950, 4");
__asm__(".extern D_L30_001DE958, 4");
__asm__(".extern D_L30_001DE95C, 4");
__asm__(".extern D_L30_001DE960, 4");
__asm__(".extern D_L30_001DE964, 4");
extern f32 vidcomic_enemy_radius_per_scale;
extern f32 vidcomic_enemy_yaw_facing_minus_x;
extern f32 vidcomic_enemy_yaw_facing_plus_x;
extern s32 vidcomic_enemy_wait_anim_blend_ticks;
extern f32 vidcomic_enemy_tilt_accel;
extern f32 vidcomic_enemy_tilt_decel;
extern f32 vidcomic_enemy_heading_turn_scale;
extern f32 vidcomic_enemy_tilt_max_speed;
extern s32 frame_counter;
extern f32 hero_position __attribute__((section(".data")));
extern s32 moby_state_entered(void *);
extern s32 moby_is_triggered(void *);
extern void moby_set_class(void *, s32);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern f32 angle_approach(void *, f32, void *, s32, f32, f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 vec_angle_xz(void *);
extern f32 angle_add(f32, f32);
extern void vidcomic_enemy_set_state(void *, s32);
/* States 0 and 4 of the vid-comic enemy: on entry gives the moby class 0x1C1A and its scale,
   then turns it to face according to the word at pvars+0x4C (0 by velocity, 1 by the hero's
   side, 2 along its heading) and switches to state 0x42 when triggered. */
void vidcomic_enemy_wait_update(VidcomicEnemyWaitMoby *moby) {
    VidcomicEnemyWaitVars *pvars = moby->pvars;
    f32 rate;
    f32 angle;

    if (moby_state_entered(moby)) {
        moby_set_class(moby, 0x1C1A);
        refresh_moby_spatial_bounds_from_basis(moby);
        moby->prev_key = 0;
        moby->cur_key = 0;
        pvars->unk_6C = vidcomic_enemy_radius_per_scale * pvars->unk_70;
        moby->scale = pvars->unk_70 * moby->unk_24->unk_24;
    }
    pvars->unk_7C = frame_counter;
    pvars->unk_30 = pvars->unk_10;
    if (pvars->state < 2) {
        angle_approach(moby->angle, 0.0f, pvars->goal, 0, vidcomic_enemy_tilt_accel, vidcomic_enemy_tilt_decel, vidcomic_enemy_tilt_max_speed);
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, (vidcomic_enemy_wait_anim_blend_ticks * 5 + 2) / 6);
        }
    } else if (pvars->state == 2) {
        rate = vidcomic_enemy_heading_turn_scale * (pvars->unk_5C - 0.25f);
        angle = angle_add(-vec_angle_xz(pvars->unk_20), -1.5707964f);
        angle_approach(moby->angle, angle, pvars->goal, 0,
                          rate * vidcomic_enemy_tilt_accel, rate * vidcomic_enemy_tilt_decel, rate * vidcomic_enemy_tilt_max_speed);
        angle_approach(moby->angle2, vidcomic_enemy_yaw_facing_plus_x, pvars->goal2, 0,
                          rate * vidcomic_enemy_tilt_accel, rate * vidcomic_enemy_tilt_decel, rate * vidcomic_enemy_tilt_max_speed);
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, (vidcomic_enemy_wait_anim_blend_ticks * 5 + 2) / 6);
        }
    }
    if (pvars->state == 0) {
        angle_approach(moby->angle2, pvars->unk_00 < 0.0f ? vidcomic_enemy_yaw_facing_minus_x : vidcomic_enemy_yaw_facing_plus_x, pvars->goal2, 0,
                          vidcomic_enemy_tilt_accel, vidcomic_enemy_tilt_decel, vidcomic_enemy_tilt_max_speed);
    } else if (pvars->state == 1) {
        angle_approach(moby->angle2, hero_position < pvars->unk_30.x ? vidcomic_enemy_yaw_facing_minus_x : vidcomic_enemy_yaw_facing_plus_x, pvars->goal2, 0,
                          vidcomic_enemy_tilt_accel, vidcomic_enemy_tilt_decel, vidcomic_enemy_tilt_max_speed);
    }
    if (moby_is_triggered(moby)) {
        vidcomic_enemy_set_state(moby, 0x42);
    }
}
/* localdecomp:end func_L30_003A3070 */
