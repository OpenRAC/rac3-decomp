#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
extern void ride_platform_fall(void *);
extern void moby_set_state(void *, s32, s32);
extern void ride_platform_travel(void *);

/* localdecomp:start func_L32_003B6C88 */
#include "vu0.h"
/* log: first draft (zero vector via a u128 store, both tuning values passed directly) 72 diff --as ps2as;
   qzero for retail's bare sq $0 + waiting divs row 2 -> 6/12/16 diff (only the scheduling of the
   two $gp loads for $f15/$f16 against li.s 0.5); 19 placements of amp/w locals and 10 statement orders
   all stayed at 6+; permuter (default as, so blind here) nothing. D_L32_001DEE7C/58 declared const
   (read-only tuning values: no alias dependence on the 0xF4 store) + amp/w locals -> MATCH.
   `ride_platform_move` also matches with the same const declarations. */
extern void sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
void ride_platform_effects_update(void *);
extern s32 vidcomic_point_in_view(void *, f32);
s32 moby_play_sound(s32, s32, void *);
void moby_remove(void *);
typedef struct {
    u8 pad[0x20];
    f32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
} S_003B6C88;
extern S_003B6C88 D_L32_001E2C40;
extern f32 ride_platform_fall_gravity;
__asm__(".extern D_L32_001DEE3C, 4");
extern f32 ride_platform_pitch_height_range;
__asm__(".extern D_L32_001DEE54, 4");
extern f32 ride_platform_max_pitch;
__asm__(".extern D_L32_001DEE50, 4");
extern const f32 D_L32_001DEE7C;
__asm__(".extern D_L32_001DEE7C, 4");
extern const f32 D_L32_001DEE58;
__asm__(".extern D_L32_001DEE58, 4");
extern s32 D_L32_001DEE14;
__asm__(".extern D_L32_001DEE14, 4");
extern s32 D_L32_001DEE18;
__asm__(".extern D_L32_001DEE18, 4");

typedef struct {
    f32 v[4];
    u128_t pos;
} RidePlatformFallVectors;

/* State 1 of the platform: it falls under its own gravity, pitching with the fall, while effects
   continue. Once out of the vid-comic camera's view it sets up D_L32_001E2C40 (probably a camera
   shake), plays a sound and removes itself. */
void ride_platform_fall(void *moby_ptr) {
    u8 *moby;
    u8 *pvars;
    RidePlatformFallVectors gravity;
    f32 t;
    f32 w;
    f32 amp;

    moby = moby_ptr;
    pvars = *(u8 **)(moby + 0x68);
    qzero(gravity.v);
    gravity.v[2] = ride_platform_fall_gravity;
    gravity.pos = *(u128_t *)(moby + 0x10);
    t = (*(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x138)) / ride_platform_pitch_height_range;
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < -1.0f) {
        t = -1.0f;
    }
    amp = D_L32_001DEE7C;
    w = D_L32_001DEE58;
    *(f32 *)(moby + 0xF4) = -t * ride_platform_max_pitch;
    sphere_move_collide(moby, moby + 0x10, pvars + 0x140, &gravity, 0.5f, 0.0f, 1.0f, amp, w, 0.0f, 1, 0, 0, 0);
    ride_platform_effects_update(moby);
    if (vidcomic_point_in_view(moby + 0x10, 2.0f) == 0) {
        D_L32_001E2C40.x20 = (f32)D_L32_001DEE14;
        D_L32_001E2C40.x28 = D_L32_001DEE18;
        D_L32_001E2C40.x2C = 0;
        moby_play_sound(4, 0, moby);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L32_003B6C88 */

/* localdecomp:start func_L32_003B6DD0 */
extern s32 moby_state_entered(void *);
extern s32 hero_is_on_moby(void *);
extern f32 lerp(f32, f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void moby_set_state(void *, s32, s32);
void ride_platform_move();
void ride_platform_spawn_enemies(void *);
void ride_platform_effects_update(void *);
extern f32 hero_position[];
extern f32 ride_platform_x_accel;
__asm__(".extern D_L32_001DEE08, 4");
extern f32 ride_platform_wobble_speeds;
__asm__(".extern D_L32_001DEE60, 4");
extern f32 ride_platform_roll_height_range;
__asm__(".extern D_L32_001DEE88, 4");
extern f32 ride_platform_height_error_roll;
__asm__(".extern D_L32_001DEE84, 4");
extern s32 ride_platform_hero_off_max_ticks;
__asm__(".extern D_L32_001DEE44, 4");
extern f32 ride_platform_return_hero_gap;
__asm__(".extern D_L32_001DEE10, 4");

/* States 2 to 4 of the platform. It accelerates forward (backward in state 4), tilts and wobbles
   more the further it gets, and spawns enemies in state 3. It goes on to state 3 past a mark, to
   4 if the hero has been off it for too long and is behind it, to 1 at the far end, and from 4
   to 5 once back at the start. */
void ride_platform_travel(void *moby_ptr) {
    u8 *moby;
    u8 *pvars;
    f32 t;
    f32 z_error;
    f32 wobble;

    moby = moby_ptr;
    pvars = *(u8 **)(moby + 0x68);
    if (moby_state_entered(moby) != 0) {
        *(s32 *)(pvars + 0x24C) = 0;
    }
    if (*(u8 *)(moby + 0x20) == 4) {
        *(f32 *)(pvars + 0x140) -= ride_platform_x_accel;
    } else {
        *(f32 *)(pvars + 0x140) += ride_platform_x_accel;
    }
    ride_platform_move(moby);
    if (*(f32 *)(moby + 0x10) > *(f32 *)(pvars + 0x228)) {
        t = (*(f32 *)(moby + 0x10) - *(f32 *)(pvars + 0x228)) / (*(f32 *)(pvars + 0x22C) - *(f32 *)(pvars + 0x228));
        if (t > 1.0f) {
            t = 1.0f;
        }
        *(f32 *)(pvars + 0x23C) = angle_add(*(f32 *)(pvars + 0x23C), lerp((&ride_platform_wobble_speeds)[1], (&ride_platform_wobble_speeds)[2], t));
        wobble = lerp(*(f32 *)(pvars + 0x244), *(f32 *)(pvars + 0x248), t);
    } else if (*(f32 *)(moby + 0x10) > *(f32 *)(pvars + 0x224)) {
        t = (*(f32 *)(moby + 0x10) - *(f32 *)(pvars + 0x224)) / (*(f32 *)(pvars + 0x228) - *(f32 *)(pvars + 0x224));
        *(f32 *)(pvars + 0x23C) = angle_add(*(f32 *)(pvars + 0x23C), lerp(ride_platform_wobble_speeds, (&ride_platform_wobble_speeds)[1], t));
        wobble = lerp(*(f32 *)(pvars + 0x240), *(f32 *)(pvars + 0x244), t);
    } else if (*(f32 *)(moby + 0x10) > *(f32 *)(pvars + 0x238)) {
        t = (*(f32 *)(moby + 0x10) - *(f32 *)(pvars + 0x238)) / (*(f32 *)(pvars + 0x224) - *(f32 *)(pvars + 0x238));
        *(f32 *)(pvars + 0x23C) = angle_add(*(f32 *)(pvars + 0x23C), lerp(0.0f, ride_platform_wobble_speeds, t));
        wobble = lerp(0.0f, *(f32 *)(pvars + 0x240), t);
    }
    z_error = (*(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x138)) / ride_platform_roll_height_range;
    if (z_error > 1.0f) {
        z_error = 1.0f;
    } else if (z_error < -1.0f) {
        z_error = -1.0f;
    }
    *(f32 *)(moby + 0xF0) = wobble * fast_sin(*(f32 *)(pvars + 0x23C)) + -z_error * ride_platform_height_error_roll;
    if (*(u8 *)(moby + 0x20) == 3) {
        ride_platform_spawn_enemies(moby);
    }
    ride_platform_effects_update(moby);
    if (*(f32 *)(moby + 0x10) > *(f32 *)(pvars + 0x238) && *(u8 *)(moby + 0x20) == 2) {
        moby_set_state(moby, 3, -1);
    }
    if (hero_is_on_moby(moby) == 0) {
        *(s32 *)(pvars + 0x24C) = *(s32 *)(pvars + 0x24C) + 1;
    } else {
        *(s32 *)(pvars + 0x24C) = 0;
    }
    if (*(s32 *)(pvars + 0x24C) > ride_platform_hero_off_max_ticks && *(f32 *)(moby + 0x10) - ride_platform_return_hero_gap > hero_position[0]) {
        moby_set_state(moby, 4, -1);
    }
    if (*(f32 *)(moby + 0x10) > *(f32 *)(pvars + 0x22C) && *(u8 *)(moby + 0x20) == 3) {
        moby_set_state(moby, 1, -1);
    }
    if (*(f32 *)(moby + 0x10) < *(f32 *)(pvars + 0x130) && *(u8 *)(moby + 0x20) == 4) {
        moby_set_state(moby, 5, -1);
    }
}
/* localdecomp:end func_L32_003B6DD0 */
