#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */
extern void ride_platform_fall(void *);
extern void moby_set_state(void *, s32, s32);
extern void ride_platform_travel(void *);

/* localdecomp:start func_L32_003B6C88 */
#include "vu0.h"
extern void sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
void ride_platform_effects_update(void *);
extern s32 vidcomic_point_in_view(void *, f32);
s32 moby_play_sound(s32, s32, void *);
void moby_remove(void *);
typedef struct {
    u8 pad[0x20];
    f32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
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
    vu0_q pos;
} RidePlatformFallVectors;

/* State 1 of the platform: it falls under its own gravity, pitching with the fall, while effects
   continue. Once out of the vid-comic camera's view it sets up D_L32_001E2C40 (probably a camera
   shake), plays a sound and removes itself. */
void ride_platform_fall(void *moby_ptr) {
    struct Moby *moby;
    struct RidePlatformVars *pvars;
    RidePlatformFallVectors gravity;
    f32 t;
    f32 w;
    f32 amp;

    moby = moby_ptr;
    pvars = moby->pvar;
    qzero(gravity.v);
    gravity.v[2] = ride_platform_fall_gravity;
    gravity.pos = *(vu0_q *)&moby->position;
    t = (moby->position.z - pvars->unk_138) / ride_platform_pitch_height_range;
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < -1.0f) {
        t = -1.0f;
    }
    amp = D_L32_001DEE7C;
    w = D_L32_001DEE58;
    moby->rotation.y = -t * ride_platform_max_pitch;
    sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, 0.5f, 0.0f, 1.0f, amp, w, 0.0f, 1, 0, 0, 0);
    ride_platform_effects_update(moby);
    if (vidcomic_point_in_view(&moby->position, 2.0f) == 0) {
        D_L32_001E2C40.unk_20 = (f32)D_L32_001DEE14;
        D_L32_001E2C40.unk_28 = D_L32_001DEE18;
        D_L32_001E2C40.unk_2C = 0;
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
    struct Moby *moby;
    struct RidePlatformVars *pvars;
    f32 t;
    f32 z_error;
    f32 wobble;

    moby = moby_ptr;
    pvars = moby->pvar;
    if (moby_state_entered(moby) != 0) {
        pvars->unk_24C = 0;
    }
    if (moby->state == 4) {
        pvars->velocity.x -= ride_platform_x_accel;
    } else {
        pvars->velocity.x += ride_platform_x_accel;
    }
    ride_platform_move(moby);
    if (moby->position.x > pvars->unk_228) {
        t = (moby->position.x - pvars->unk_228) / (pvars->unk_22C - pvars->unk_228);
        if (t > 1.0f) {
            t = 1.0f;
        }
        pvars->angle = angle_add(pvars->angle, lerp((&ride_platform_wobble_speeds)[1], (&ride_platform_wobble_speeds)[2], t));
        wobble = lerp(pvars->unk_244, pvars->unk_248, t);
    } else if (moby->position.x > pvars->unk_224) {
        t = (moby->position.x - pvars->unk_224) / (pvars->unk_228 - pvars->unk_224);
        pvars->angle = angle_add(pvars->angle, lerp(ride_platform_wobble_speeds, (&ride_platform_wobble_speeds)[1], t));
        wobble = lerp(pvars->unk_240, pvars->unk_244, t);
    } else if (moby->position.x > pvars->unk_238) {
        t = (moby->position.x - pvars->unk_238) / (pvars->unk_224 - pvars->unk_238);
        pvars->angle = angle_add(pvars->angle, lerp(0.0f, ride_platform_wobble_speeds, t));
        wobble = lerp(0.0f, pvars->unk_240, t);
    }
    z_error = (moby->position.z - pvars->unk_138) / ride_platform_roll_height_range;
    if (z_error > 1.0f) {
        z_error = 1.0f;
    } else if (z_error < -1.0f) {
        z_error = -1.0f;
    }
    moby->rotation.x = wobble * fast_sin(pvars->angle) + -z_error * ride_platform_height_error_roll;
    if (moby->state == 3) {
        ride_platform_spawn_enemies(moby);
    }
    ride_platform_effects_update(moby);
    if (moby->position.x > pvars->unk_238 && moby->state == 2) {
        moby_set_state(moby, 3, -1);
    }
    if (hero_is_on_moby(moby) == 0) {
        pvars->unk_24C = pvars->unk_24C + 1;
    } else {
        pvars->unk_24C = 0;
    }
    if (pvars->unk_24C > ride_platform_hero_off_max_ticks && moby->position.x - ride_platform_return_hero_gap > hero_position[0]) {
        moby_set_state(moby, 4, -1);
    }
    if (moby->position.x > pvars->unk_22C && moby->state == 3) {
        moby_set_state(moby, 1, -1);
    }
    if (moby->position.x < pvars->unk_130 && moby->state == 4) {
        moby_set_state(moby, 5, -1);
    }
}
/* localdecomp:end func_L32_003B6DD0 */
