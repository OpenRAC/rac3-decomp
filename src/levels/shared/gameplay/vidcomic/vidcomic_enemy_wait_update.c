#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_003A3070 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Q_003A3070;
typedef struct {
    f32 x0;
    u8 pad4[0xC];
    Q_003A3070 x10;
    u8 x20[0x10];
    Q_003A3070 x30;
    u8 x40[4];
    u8 x44[8];
    u32 x4C;
    u8 pad50[0xC];
    f32 x5C;
    u8 pad60[0xC];
    f32 x6C;
    f32 x70;
    u8 pad74[8];
    s32 x7C;
} VidcomicEnemyWaitVars;
typedef struct { u8 pad[0x24]; f32 x24; } VidcomicEnemyMobyClass;
typedef struct {
    u8 pad[0x24];
    VidcomicEnemyMobyClass *x24;
    u8 pad28[4];
    f32 x2C;
    u8 pad30[0x10];
    u8 x40;
    u8 x41;
    u8 x42;
    u8 x43;
    u8 pad44[0x24];
    VidcomicEnemyWaitVars *x68;
    u8 pad6C[0xF4 - 0x6C];
    u8 xF4[4];
    u8 xF8[4];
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
    VidcomicEnemyWaitVars *pvars = moby->x68;
    f32 rate;
    f32 angle;

    if (moby_state_entered(moby)) {
        moby_set_class(moby, 0x1C1A);
        refresh_moby_spatial_bounds_from_basis(moby);
        moby->x40 = 0;
        moby->x41 = 0;
        pvars->x6C = vidcomic_enemy_radius_per_scale * pvars->x70;
        moby->x2C = pvars->x70 * moby->x24->x24;
    }
    pvars->x7C = frame_counter;
    pvars->x30 = pvars->x10;
    if (pvars->x4C < 2) {
        angle_approach(moby->xF4, 0.0f, pvars->x40, 0, vidcomic_enemy_tilt_accel, vidcomic_enemy_tilt_decel, vidcomic_enemy_tilt_max_speed);
        if (moby->x43 != 3) {
            moby_anim_blend(moby, 3, 0, (vidcomic_enemy_wait_anim_blend_ticks * 5 + 2) / 6);
        }
    } else if (pvars->x4C == 2) {
        rate = vidcomic_enemy_heading_turn_scale * (pvars->x5C - 0.25f);
        angle = angle_add(-vec_angle_xz(pvars->x20), -1.5707964f);
        angle_approach(moby->xF4, angle, pvars->x40, 0,
                          rate * vidcomic_enemy_tilt_accel, rate * vidcomic_enemy_tilt_decel, rate * vidcomic_enemy_tilt_max_speed);
        angle_approach(moby->xF8, vidcomic_enemy_yaw_facing_plus_x, pvars->x44, 0,
                          rate * vidcomic_enemy_tilt_accel, rate * vidcomic_enemy_tilt_decel, rate * vidcomic_enemy_tilt_max_speed);
        if (moby->x43 != 0) {
            moby_anim_blend(moby, 0, 0, (vidcomic_enemy_wait_anim_blend_ticks * 5 + 2) / 6);
        }
    }
    if (pvars->x4C == 0) {
        angle_approach(moby->xF8, pvars->x0 < 0.0f ? vidcomic_enemy_yaw_facing_minus_x : vidcomic_enemy_yaw_facing_plus_x, pvars->x44, 0,
                          vidcomic_enemy_tilt_accel, vidcomic_enemy_tilt_decel, vidcomic_enemy_tilt_max_speed);
    } else if (pvars->x4C == 1) {
        angle_approach(moby->xF8, hero_position < pvars->x30.x ? vidcomic_enemy_yaw_facing_minus_x : vidcomic_enemy_yaw_facing_plus_x, pvars->x44, 0,
                          vidcomic_enemy_tilt_accel, vidcomic_enemy_tilt_decel, vidcomic_enemy_tilt_max_speed);
    }
    if (moby_is_triggered(moby)) {
        vidcomic_enemy_set_state(moby, 0x42);
    }
}
/* localdecomp:end func_L30_003A3070 */
