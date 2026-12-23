#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_17.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef struct CountdownSparkMoby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x75];
    u16 countdown;
} CountdownSparkMoby;

/* localdecomp:start func_L17_003BEB98 */
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_explode_and_drop_bolts(u8 *, s32, s32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

/* When the moby has queued damage, destroys it with its effects: piece mask 0x7F, wreck class
   0x1EAD and all three effects. */
void breakable_wreck_1ead_update(void *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_explode_and_drop_bolts(moby, 0x7F, 0x1EAD, -1.5f, 1.0f, 1, 1, 1, 0x50202020, 0x60CC20, 0xFF4020, 0x7F60A0FF, 0x280000FF, 1);
    }
}
/* localdecomp:end func_L17_003BEB98 */

/* localdecomp:start func_L17_003BEC30 */
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void particle_spawn_glare(void *, void *, s32, f32);

/* Sprays count glare particles from a point offset along the moby's up axis. They fly along that
   axis with a random sideways spread, at rise_speed plus up to rise_speed_range. */
void moby_spray_glares_along_up(CountdownSparkMoby *moby, s32 count, f32 offset, f32 unused, f32 spread, f32 rise_speed, f32 rise_speed_range, f32 gravity) {
    u8 *moby_bytes = (u8 *)moby;
    vu0_v4 velocity, pos, up_offset;
    s32 i;

    for (i = 0; i < count; i++) {
        pos = *(vu0_v4 *)(moby_bytes + 0x10);
        up_offset = *(vu0_v4 *)(moby_bytes + 0xE0);
        vec_set_length(&up_offset, &up_offset, *(f32 *)(moby_bytes + 0x2C) / *(f32 *)(*(u8 **)(moby_bytes + 0x24) + 0x24) * offset);
        vec_add_ab(&pos, &pos, &up_offset);
        velocity = *(vu0_v4 *)(moby_bytes + 0xE0);
        velocity.x += rand_range(-spread, spread);
        velocity.y += rand_range(-spread, spread);
        vec_scale(&velocity, &velocity, (rise_speed + rand_range(0.0f, rise_speed_range)) * 0.020000001f);
        particle_spawn_glare(&pos, &velocity, 0x32, gravity * 0.00040000002f);
    }
}
/* localdecomp:end func_L17_003BEC30 */

/* localdecomp:start func_L17_003BED98 */
extern void moby_spray_glares_along_up(CountdownSparkMoby *, s32, f32, f32, f32, f32, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void moby_set_state(u8 *, s32, s32);

/* In state 0, counts down and then sprays sparks; after each spray it usually waits a random 30
   to 250 frames for another, and one time in ten moves on to state 1. */
void spark_burst_countdown_update(CountdownSparkMoby *moby) {
    s32 frames_left;

    if (moby->state == 0) {
        frames_left = moby->countdown;
        if (frames_left == 0) {
            moby_spray_glares_along_up(moby, 3, -1.5f, 0.15f, 0.25f, -6.0f, -5.0f, 10.0f);
            if (rand_below(10) < 9) {
                moby->countdown = rand_int(30, 250);
            } else {
                moby_set_state((u8 *)moby, 1, -1);
            }
        } else {
            moby->countdown = frames_left - 1;
        }
    }
}
/* localdecomp:end func_L17_003BED98 */

/* localdecomp:start func_L17_003BEE50 */
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_explode_and_drop_bolts(u8 *, s32, s32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

/* When the moby has queued damage, destroys it with its effects: piece mask 0x3F, wreck class
   0x1EC1 and all three effects, with its own colors and a larger blast. */
void breakable_wreck_1ec1_update(void *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_explode_and_drop_bolts(moby, 0x3F, 0x1EC1, 1.5f, 3.0f, 1, 1, 1, 0x802060C0, 0x2060CC, 0x20CC80, 0x80608080, 0x280000FF, 0);
    }
}
/* localdecomp:end func_L17_003BEE50 */

/* localdecomp:start func_L17_003BEEE8 */
typedef struct { u8 p0[0x30]; vu0_v4 pos; u8 p40[0x40]; } CuboidPositionRecord;
extern u8 hero_position[];
extern u8 *cuboids_crash_site;
__asm__(".extern D_L17_001DF180, 16");
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);

/* Writes to the hero's vector at +0x310 (probably his up direction) the unit vector from his
   position toward the line through the two cuboids named in the moby's pvars, with w set to 1.
   Does nothing if either cuboid index is negative. */
void hero_set_up_toward_cuboid_line(u8 *moby) {
    s32 *cuboids = *(s32 **)(moby + 0x68);
    vu0_v4 line_start, axis, hero_offset, radial;
    vu0_q hero_position_q;
    f32 fraction;
    s32 first = cuboids[0];

    if (first < 0 || cuboids[1] < 0) return;
    __asm__("lqc2 %0, %1" : "=j"(hero_position_q) : "m"(*(vu0_v4 *)hero_position));
    line_start = ((CuboidPositionRecord *)cuboids_crash_site)[first].pos;
    vec_sub_ba(&axis, &((CuboidPositionRecord *)cuboids_crash_site)[cuboids[1]].pos, &line_start);
    {
        vu0_q qa, qr;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(line_start));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(hero_position_q), "j"(qa));
        __asm__("sqc2 %1, %0" : "=m"(hero_offset) : "j"(qr));
    }
    fraction = vec3_dot(&axis, &hero_offset);
    fraction = fraction / vec3_dot(&axis, &axis);
    vec_scale(&radial, &axis, fraction);
    vec_sub_ab(&radial, &hero_offset, &radial);
    vec_set_length(hero_position + 0x290, &radial, -1.0f);
    *(f32 *)(hero_position + 0x29C) = 1.0f;
}
/* localdecomp:end func_L17_003BEEE8 */

/* localdecomp:start func_L17_003BF000 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct NanopakPickupVars {
    u8 pad0[0x8];
    f32 home_z;
    u8 pad1[0x4];
    f32 home_yaw;
    s16 timer;
} NanopakPickupVars;

typedef struct NanopakPickupMoby {
    u8 pad0[0x18];
    f32 z;
    u8 pad1[0x4];
    u8 state;
    u8 pad2[0x3];
    struct { u8 pad[0x24]; f32 f24; } *f24;
    u8 pad3[0x4];
    f32 scale;
    u8 pad4[0x1];
    u8 f31;
    u8 pad5[0x2];
    u16 mode_flags;
    u8 pad6[0xC];
    u8 sequence;
    u8 target_sequence;
    u8 pad7[0x1C];
    u8 anim_flags;
    u8 pad8[0x7];
    NanopakPickupVars *pvars;
    u8 pad9[0x84];
    f32 fF0;
    f32 fF4;
    f32 yaw;
} NanopakPickupMoby;

extern u8 hero[];
extern u8 hero_position[];
extern u8 sound_stream_state[];
extern u8 hero_has_nanopak[];
extern u8 nanopak_is_new[];
typedef struct T_3BF000 { s16 f0; s16 f2; s32 f4; } T_3BF000;
extern T_3BF000 D_L17_001DEDB4;
extern f32 nanopak_pickup_scale;
extern f32 nanopak_pickup_hover_height;
extern f32 nanopak_pickup_spin_degrees;
extern s32 hero_scene_running;
__asm__(".extern D_L17_001DE66C, 4");
__asm__(".extern D_L17_001DE670, 4");
__asm__(".extern D_L17_001DE674, 4");
__asm__(".extern D_L17_001DE9DC, 4");
__asm__(".extern D_L17_001DEDB4, 16");

void moby_emit_smoke_puff(void *);
void moby_hero_scene_start(void *);
void hero_orbit_camera_update(void *);
void stream_voice_play_preloaded(void);
void hero_teleport(void *, void *, s32, s32);
void camera_end_current(s32, s32);
s32 autosave_request(s32, s32);
s32 objectives_refresh_all(void);
void moby_set_state(u8 *, s32, s32);
void moby_anim_blend(void *, s32, s32, s32);
void message_show(s32, s32, s32);
void moby_remove(void *);
void hero_anim_set(s32, s32, f32);
s32 moby_state_entered(void *);
s32 timer_tick_short(void *);
s32 help_show(s32, s32);
f32 angle_add(f32, f32);
f32 vec_distance_squared(void *, void *);

/* Update of a one-time pickup, removed at once if already collected. Touching it starts a scene
   in which it follows the hero while the camera circles him; then it shows a message, records
   the item as owned, refreshes objectives, autosaves, puts the hero back and finally asks for a
   help message before deleting itself. */
void nanopak_pickup_update(void *moby_ptr) {
    NanopakPickupMoby *moby = moby_ptr;
    NanopakPickupVars *pvars;
    u8 *voice_state;
    u8 *ratchet;

    pvars = moby->pvars;
    if (moby->state == 0) {
        if (hero_has_nanopak[0] != 0) {
            moby_remove(moby);
            return;
        } else {
            f32 height;
            *(u128_t *)pvars = *(u128_t *)((u8 *)moby + 0x10);
            pvars->home_yaw = moby->yaw;
            moby->scale = moby->f24->f24 * nanopak_pickup_scale;
            height = pvars->home_z + nanopak_pickup_hover_height;
            moby->fF4 = 1.5707964f;
            moby->z = height;
            moby_set_state((u8 *)moby, 1, -1);
        }
    }

    switch (moby->state) {
    case 1:
        moby_emit_smoke_puff(moby);
        moby->fF0 = angle_add(moby->fF0, nanopak_pickup_spin_degrees * 0.017453292f * 0.020000001f);
        if (vec_distance_squared((u8 *)moby + 0x10, hero_position) < 9.0f) {
            moby_hero_scene_start(moby);
        }
        break;
    case 2:
        voice_state = sound_stream_state;
        if (*(s16 *)(voice_state + 0x76) == 0) {
            if (*(s16 *)(voice_state + 0x9E) == 3 && *(s16 *)(voice_state + 0x98) < 0x1B58) {
                if (moby_state_entered(moby)) {
                    stream_voice_play_preloaded();
                }
            }
        }
        ratchet = hero;
        *(s16 *)(ratchet + 0x1DC) = 3;
        D_L17_001DEDB4.f4 = 1;
        hero_orbit_camera_update(moby);
        *(u128_t *)((u8 *)moby + 0x10) = *(u128_t *)(ratchet + 0x80);
        *(u128_t *)((u8 *)moby + 0xF0) = *(u128_t *)(ratchet + 0x90);
        if (*(u32 *)(ratchet + 0xC08) & 2) {
            hero_anim_set(0, 0, 25.0f);
        }
        if (moby->sequence == 1) {
            moby_emit_smoke_puff(moby);
            if (moby->anim_flags & 2) {
                if (moby->target_sequence != 0) {
                    moby_anim_blend(moby, 0, 0, 0);
                }
                moby->f31 = 0;
                moby->mode_flags = moby->mode_flags | 1;
                moby_set_state((u8 *)moby, 3, -1);
            }
        }
        break;
    case 3:
        if (timer_tick_short((u8 *)pvars + 0x14) != 0) {
            message_show(0xAF7, -1, 0);
            hero_has_nanopak[0] = 1;
            nanopak_is_new[0] = 1;
            objectives_refresh_all();
            moby->f31 = 0;
            moby->mode_flags = moby->mode_flags | 1;
            hero_scene_running = 0;
            hero_teleport(hero_position, hero_position + 0x10, 0, 0);
            camera_end_current(0, 0);
            autosave_request(0, -1);
            pvars->timer = 0x32;
            moby_set_state((u8 *)moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            message_show(0xAF7, 0x64, 0);
        }
        if (timer_tick_short((u8 *)pvars + 0x14)) {
            if (help_show(0x1627, 0x138)) {
                moby_remove(moby);
            }
        }
        break;
    }
}
/* localdecomp:end func_L17_003BF000 */
