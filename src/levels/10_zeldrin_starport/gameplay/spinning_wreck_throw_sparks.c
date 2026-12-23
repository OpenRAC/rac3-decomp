#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L10_003C7C28 */
__asm__(".extern D_L10_001DE91C, 4");
extern f32 spinning_breakable_forward_turn_step;
extern u8 sound_slots_base[];
extern u8 zero_vector_zeldrin[8];
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern f32 angle_wrap_front(f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void moby_remove(void *);

/* Update for a spinning breakable: keeps a looping sound and turns about its second axis with
   increasing angle. On damage it stops the sound, throws debris, leaves a class 0x1EC9 moby in
   its place and removes itself. */
void spinning_breakable_forward_update(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    s32 sound_slot;
    u8 *slot;

    {
        s32 k = pvars[0];
        if (k == -1 || *(u8 **)((slot = sound_slots_base + (k << 7)) + 0xDC) != moby || slot[0xD0] == 0) {
            pvars[0] = moby_play_sound(1, 4, moby);
        }
    }
    *(f32 *)(moby + 0xF4) = angle_wrap_front(*(f32 *)(moby + 0xF4) + spinning_breakable_forward_turn_step);
    if (damage_queue_get(moby, -1, 0) != 0) {
        sound_slot = pvars[0];
        if (sound_slot != -1) {
            slot = sound_slots_base + (sound_slot << 7);
            if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars[0] = -1;
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0x1F, zero_vector_zeldrin, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        *(s32 *)(moby + 0xF0) = 0;
        *(s32 *)(moby + 0xF8) = 0;
        moby_spawn_at_moby(moby, 0x1EC9, 0);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L10_003C7C28 */

/* localdecomp:start func_L10_003C7DA0 */
__asm__(".extern D_L10_001DE920, 4");
extern f32 spinning_breakable_reverse_turn_step;

/* Update for a spinning breakable: keeps a looping sound and turns about its second axis with
   decreasing angle. On damage it stops the sound, throws debris, leaves a class 0x1ECA moby in
   its place and removes itself. */
void spinning_breakable_reverse_update(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    s32 sound_slot;
    u8 *slot;

    {
        s32 k = pvars[0];
        if (k == -1 || *(u8 **)((slot = sound_slots_base + (k << 7)) + 0xDC) != moby || slot[0xD0] == 0) {
            pvars[0] = moby_play_sound(1, 4, moby);
        }
    }
    *(f32 *)(moby + 0xF4) = angle_wrap_front(*(f32 *)(moby + 0xF4) - spinning_breakable_reverse_turn_step);
    if (damage_queue_get(moby, -1, 0) != 0) {
        sound_slot = pvars[0];
        if (sound_slot != -1) {
            slot = sound_slots_base + (sound_slot << 7);
            if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars[0] = -1;
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0x1F, zero_vector_zeldrin, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        *(s32 *)(moby + 0xF0) = 0;
        *(s32 *)(moby + 0xF8) = 0;
        moby_spawn_at_moby(moby, 0x1ECA, 0);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L10_003C7DA0 */

/* localdecomp:start func_L10_003C7F18 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C7F18;
__asm__(".extern D_L10_001DE924, 4");
__asm__(".extern D_L10_001DE928, 4");
__asm__(".extern D_L10_001DE92C, 4");
extern f32 spinning_debris_spark_jitter;
extern f32 spinning_debris_spark_speed;
extern f32 spinning_debris_spark_gravity;
extern f32 rand_range(f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void rand_direction(void *, f32, f32);
extern void vec_scale(void *, void *, f32);
extern void particle_spawn_glare(void *, void *, s32, f32);

/* Throws two glare particles from the moby along the direction at pvars+0, turned by a random
   angle of up to 45 degrees about the moby's second axis and jittered. */
void spinning_wreck_throw_sparks(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3C7F18 direction;
    V4_3C7F18 origin;
    V4_3C7F18 velocity;
    s32 i;
    f32 angle;

    angle = rand_range(0.7853982f, -0.7853982f);
    vec_rotate_axis(&direction, pvars, moby + 0xD0, angle);
    origin = *(V4_3C7F18 *)(moby + 0x10);
    for (i = 0; i < 2; i++) {
        rand_direction(&velocity, spinning_debris_spark_jitter, spinning_debris_spark_jitter);
        vec_add_ab(&velocity, &velocity, &direction);
        vec_scale(&velocity, &velocity, rand_range(spinning_debris_spark_speed * 0.75f, spinning_debris_spark_speed * 1.25f) * 0.020000001f);
        particle_spawn_glare(&origin, &velocity, 0x32, spinning_debris_spark_gravity * 0.00040000002f);
    }
}
/* localdecomp:end func_L10_003C7F18 */

/* localdecomp:start func_L10_003C8048 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C8048;
__asm__(".extern D_L10_001DE930, 4");
__asm__(".extern D_L10_001DE934, 4");
__asm__(".extern D_L10_001DE938, 4");
extern f32 spinning_debris_forward_turn_step;
extern s32 spinning_debris_forward_spark_cooldown;
extern s32 spinning_debris_forward_spark_chance;
extern u8 hero_position[];
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick(void *);
extern void func_L01_00451E78(void *, s32, f32);
extern s32 rand_below(s32);
extern void spinning_wreck_throw_sparks(u8 *);
extern f32 angle_wrap_front(f32);

/* Update for a short-lived spinning object: picks a spark direction facing the hero's side, then
   tumbles about its second axis with increasing angle, slowing as its 200 to 400 frame life (at
   60 Hz) runs out and throwing sparks early on. Drops bolts when the time is up. */
void spinning_debris_forward_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3C8048 to_hero;
    s32 duration;
    f32 remaining;

    switch (moby[0x20]) {
    case 0:
        vec_sub_ba(&to_hero, hero_position, moby + 0x10);
        if (vec3_dot(&to_hero, moby + 0xE0) > 0.0f) {
            *(V4_3C8048 *)pvars = *(V4_3C8048 *)(moby + 0xE0);
        } else {
            vec_scale(pvars, moby + 0xE0, -1.0f);
        }
        duration = rand_int(200, 400);
        *(s32 *)(pvars + 0x14) = 0;
        *(s32 *)(pvars + 0x1C) = duration;
        *(s32 *)(pvars + 0x10) = (duration * 5 + 2) / 6;
        *(f32 *)(pvars + 0x18) = rand_range(0.68f, 0.72000003f);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (timer_tick(pvars + 0x10) != 0) {
            func_L01_00451E78(moby, 1, 0.0f);
            moby_set_state(moby, 2, -1);
        }
        if (timer_tick(pvars + 0x14) != 0) {
            remaining = (f32)*(s32 *)(pvars + 0x10) / (f32)((*(s32 *)(pvars + 0x1C) * 5 + 2) / 6);
            if (*(f32 *)(pvars + 0x18) < remaining && rand_below(spinning_debris_forward_spark_chance) == 0) {
                *(s32 *)(pvars + 0x14) = (spinning_debris_forward_spark_cooldown * 5 + 2) / 6;
                spinning_wreck_throw_sparks(moby);
            }
            *(f32 *)(moby + 0xF4) = angle_wrap_front(*(f32 *)(moby + 0xF4) + spinning_debris_forward_turn_step * remaining);
        }
        break;
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L10_003C8048 */

/* localdecomp:start func_L10_003C8238 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C8238;
__asm__(".extern D_L10_001DE93C, 4");
__asm__(".extern D_L10_001DE940, 4");
__asm__(".extern D_L10_001DE944, 4");
extern f32 spinning_debris_reverse_turn_step;
extern s32 spinning_debris_reverse_spark_cooldown;
extern s32 spinning_debris_reverse_spark_chance;

/* Update for a short-lived spinning object: picks a spark direction facing the hero's side, then
   tumbles about its second axis with decreasing angle, slowing as its 200 to 400 frame life (at
   60 Hz) runs out and throwing sparks early on. Drops bolts when the time is up. */
void spinning_debris_reverse_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3C8238 to_hero;
    s32 duration;
    f32 remaining;

    switch (moby[0x20]) {
    case 0:
        vec_sub_ba(&to_hero, hero_position, moby + 0x10);
        if (vec3_dot(&to_hero, moby + 0xE0) > 0.0f) {
            *(V4_3C8238 *)pvars = *(V4_3C8238 *)(moby + 0xE0);
        } else {
            vec_scale(pvars, moby + 0xE0, -1.0f);
        }
        duration = rand_int(200, 400);
        *(s32 *)(pvars + 0x14) = 0;
        *(s32 *)(pvars + 0x1C) = duration;
        *(s32 *)(pvars + 0x10) = (duration * 5 + 2) / 6;
        *(f32 *)(pvars + 0x18) = rand_range(0.68f, 0.72000003f);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (timer_tick(pvars + 0x10) != 0) {
            func_L01_00451E78(moby, 1, 0.0f);
            moby_set_state(moby, 2, -1);
        }
        if (timer_tick(pvars + 0x14) != 0) {
            remaining = (f32)*(s32 *)(pvars + 0x10) / (f32)((*(s32 *)(pvars + 0x1C) * 5 + 2) / 6);
            if (*(f32 *)(pvars + 0x18) < remaining && rand_below(spinning_debris_reverse_spark_chance) == 0) {
                *(s32 *)(pvars + 0x14) = (spinning_debris_reverse_spark_cooldown * 5 + 2) / 6;
                spinning_wreck_throw_sparks(moby);
            }
            *(f32 *)(moby + 0xF4) = angle_wrap_front(*(f32 *)(moby + 0xF4) - spinning_debris_reverse_turn_step * remaining);
        }
        break;
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L10_003C8238 */

/* localdecomp:start func_L10_003C8428 */
#include "vu0.h"
typedef int u128_t_3C8428 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C8428;
__asm__(".extern D_L10_001DE948, 4");
__asm__(".extern D_L10_001DE94C, 4");
__asm__(".extern D_L10_001DE950, 4");
__asm__(".extern D_L10_001DE954, 4");
extern f32 exploding_breakable_point_x_starport;
extern f32 exploding_breakable_point_y_starport;
extern f32 exploding_breakable_point_z_starport;
extern f32 exploding_breakable_explosion_scale_starport;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Update for a breakable prop: on damage it throws debris, sprays particles from a point on it,
   sets off a small explosion, drops bolts and removes itself. */
void exploding_breakable_starport_update(u8 *moby) {
    V4_3C8428 offset;
    V4_3C8428 temp;
    u128_t_3C8428 zero;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 7, zero_vector_zeldrin, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        zero = 0;
        *(u128_t_3C8428 *)&temp = zero;
        temp.x = exploding_breakable_point_x_starport;
        temp.y = exploding_breakable_point_y_starport;
        temp.z = exploding_breakable_point_z_starport;
        offset = temp;
        vec_scale(&offset, &offset, 6.016847f);
        *(u128_t_3C8428 *)&temp = zero;
        temp.z = -0.14000002f;
        moby_particle_spray(moby, &offset, 0.1f, &temp, 0x14, 0, 0, 0.18000001f, *(f32 *)(moby + 0x2C) * 9.02527f, 20.0f, 1.0f);
        vec_scale(&offset, &offset, *(f32 *)(moby + 0x2C));
        vec_rotate_by_matrix(&offset, &offset, moby + 0xC0);
        vec_add_ab(&offset, &offset, moby + 0x10);
        explosion_spawn(&offset, 0, 0, 0, 0, 2, 5, 0, exploding_breakable_explosion_scale_starport * 6.016847f * *(f32 *)(moby + 0x2C), 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L10_003C8428 */

/* localdecomp:start func_L10_003C8698 */
typedef struct { u8 pad[0x30]; s32 f30; s32 f34; } CutsceneSceneProgress;
extern s32 game_mode_starport;
extern CutsceneSceneProgress cutscene_scene;
extern f32 angle_add(f32, f32);

/* In game mode 2 (probably a cutscene), turns the moby during frames 276 to 300 of cutscene 2.
   In other modes it clears the moby's hidden bits and restores its mode bit and collision from
   its class. */
void cutscene_turning_moby_update(u8 *moby) {
    s32 mode = game_mode_starport;
    u8 *moby_class;

    if (mode == 2) {
        if (cutscene_scene.f30 == mode && (u32)(cutscene_scene.f34 - 0x114) < 0x19) {
            *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.12566371f);
        }
    } else {
        moby_class = *(u8 **)(moby + 0x24);
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
    }
}
/* localdecomp:end func_L10_003C8698 */
